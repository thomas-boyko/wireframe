#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

#include <vector>

#include "Viewing.h"
#include "GLDebug.h"
#include "Log.h"
#include "ShaderProgram.h"
#include "Shader.h"
#include "Window.h"
#include "Panel.h"
#include "AssetPath.h"
#include "Curve.h"
#include "Surface.h"
#include "CurveEditorCallback.h"
#include "CurveEditorPanelRenderer.h"

int main() {
	Log::debug("Starting main");

	glfwInit();//MUST call this first to set up environment (There is a terminate pair after the loop)
	{ // Extra scope to ensure all GL releated destructors are called (for example in Window class) before glfwTerminate
		
		constexpr int multisampleAmountHint = 32;
		Window window(800, 800, "CPSC 453 Assignment 3", multisampleAmountHint);
		GLDebug::enable(); // Enable OpenGL debug/error printouts to console.

		// Currently, this boilerplate may generate many OpenGL messages with
		// the ID 131185. we'll ignore it
		GLDebug::configureIgnoreIds({131185});
		
		// CALLBACKS
		auto curve_editor_callback = std::make_shared<CurveEditorCallBack>();
		//auto turn_table_3D_viewer_callback = std::make_shared<TurnTable3DViewerCallBack>();
		
		auto curve_editor_panel_renderer = std::make_shared<CurveEditorPanelRenderer>();
		
		// You can change which PanelRendererInterface is assigned to this
		// "curr_panel" pointer as one possible way of switching between ImGui
		// panels during your program.
		std::shared_ptr<PanelRendererInterface> curr_panel = curve_editor_panel_renderer;

		//Set callback to window
		window.setCallbacks(curve_editor_callback);
		// Can swap the callback instead of maintaining a state machine
		//window.setCallbacks(turn_table_3D_viewer_callback);
		
		std::shared_ptr<AssetPath> assetPath = AssetPath::Instance();

		// SHADERS
		ShaderProgram shader_program_default(
			assetPath->Get("shaders/basic.vert"), 
			assetPath->Get("shaders/basic.frag")
		); // Render pipeline we will use (You can use more than one!)

        //gruvbox colors
        glm::vec3 bg_colour(0x28/255.f, 0x28/255.f, 0x28/255.f);       // #282828

        Curve curve;
        curve.initialize();
        Viewing view;
        int scene;
        const int SURFACE_ROWS=9;
        const int SURFACE_COLS=10;
        Surface surface(SURFACE_ROWS,SURFACE_COLS);
        surface.initialize(SURFACE_ROWS,SURFACE_COLS);
        bool cameraSpin=true;

        glm::vec3 cameraPos;

		while (!window.shouldClose()) {
			// Three functions that must be called each new frame and before
        	// other ImGui calls!
			ImGui_ImplOpenGL3_NewFrame();
			ImGui_ImplGlfw_NewFrame();
			ImGui::NewFrame();

			glfwPollEvents();
			//glm::vec3 background_colour = curve_editor_panel_renderer->getColor();
            scene = curve_editor_callback->scene;
            int subdivisions = curve_editor_callback->getSubdivisions();

            curve.setSubdivisions(subdivisions);
            curve.generateGeometry();

            if (scene==1){ // curve editor - check clicks for points
                if (curve_editor_callback->leftClick){
                    curve.leftClick(curve_editor_callback->getMousePos());
                } if (curve_editor_callback->rightClick){
                    curve.rightClick(curve_editor_callback->getMousePos());
                }
            }
            if (scene==3){ // 3d surface viewer 
                if (/**curve.shouldUpdate**/ true){
                    curve.generateRevolutionGeometry();
                }
            }
            if (scene==4){ // tensor product surface
                surface.subdivide(subdivisions);
                surface.generateTensorGeometry();
            } 
            if (scene ==5){
                surface.subdivideNoise(subdivisions,curve_editor_callback->amplitude,curve_editor_callback->base);
                surface.generateTensorGeometry();
            }

            // key callbacks
            if (curve_editor_callback->cPress){
                curve.toggleControlLines();
                curve_editor_callback->cPress = false;
            } 
            if (curve_editor_callback->bPress){
                curve.swapType();
                curve_editor_callback->bPress = false;
            }
            if (curve_editor_callback->wPress){
                curve.toggleColorful();
                surface.toggleColorful();
                curve_editor_callback -> wPress = false;
            }
            if (curve_editor_callback->sPress){
                cameraSpin = !cameraSpin;
                curve_editor_callback->sPress = false;
            }
            if(curve_editor_callback->rPress){
                curve.initialize();
                surface.initialize(SURFACE_ROWS,SURFACE_COLS);
            }

            if (cameraSpin){
                float theta = glfwGetTime()/4.f;
                cameraPos = glm::vec3(3.f*sin(theta),1.f,3.f*cos(theta));
            }else{
                cameraPos = curve_editor_callback -> getCameraPos();
            }
            glm::mat4 transf = view.getTransformationMatrix(curve, scene, cameraPos);

			//------------------------------------------
			glEnable(GL_LINE_SMOOTH);
			glEnable(GL_DEPTH_TEST);
            // disabled cause i like my custom colors
			//glEnable(GL_FRAMEBUFFER_SRGB);
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
			glClearColor(bg_colour.x, bg_colour.y, bg_colour.z, 0.f);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
			glDisable(GL_CULL_FACE);
			//------------------------------------------

            // set subdivision level and generate geometry
            shader_program_default.use();
            GLint loc = glGetUniformLocation((GLuint)shader_program_default, "tmat");

            // pass to shader
            glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(transf));

            if (scene>=4){
                surface.render();
            } else{
                curve.render(shader_program_default, scene);
            }

			//------------------------------------------
			//glDisable(GL_FRAMEBUFFER_SRGB); // disable sRGB for things like imgui
			curr_panel->render(); // Render the current ImGui widget(s).

			// Our ImGui::Render() call does not actually display ImGui items to
			// the screen yet. It just prepares and sets ImGui's draw data.
			ImGui::Render();
			// Now we actually render the set ImGui data to screen. 
			//ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
			//------------------------------------------
			window.swapBuffers(); //Swap the buffers while displaying the previous
		}
		
	}

	glfwTerminate(); // Clean up GLFW
	return 0;
}
