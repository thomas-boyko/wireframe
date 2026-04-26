#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "Log.h"
#include "Window.h"
#include "Log.h"
class CurveEditorCallBack : public CallbackInterface { public: CurveEditorCallBack() {}

	virtual void keyCallback(int key, int scancode, int action, int mods) override {
		//Log::info("KeyCallback: key={}, action={}", key, action);
		if (key == 265 && action == GLFW_PRESS) { //UP KEY
            subdivisions+=1;
		} 	
		if (key == 264 && action == GLFW_PRESS) { //UP KEY
            subdivisions= std::max(0, subdivisions-1);
		} 	
        if (key == GLFW_KEY_C && action==GLFW_PRESS){
            cPress=true;
        } if (key == GLFW_KEY_C && action==GLFW_RELEASE){
            cPress=false;
        }

        if (key == GLFW_KEY_B && action==GLFW_PRESS){
            bPress=true;
        }
        if (key == GLFW_KEY_B && action==GLFW_RELEASE){
            bPress=false;
        }

        if (key == GLFW_KEY_W && action==GLFW_PRESS){
            wPress=true;
        }
        if (key == GLFW_KEY_W && action==GLFW_RELEASE){
            wPress=false;
        }
        if (key == GLFW_KEY_S && action==GLFW_PRESS){
            sPress=true;
        }
        if (key == GLFW_KEY_S && action==GLFW_RELEASE){
            sPress=false;
        }

        if (key == GLFW_KEY_U && action==GLFW_PRESS){
            amplitude -=0.05f;
        }
        if (key == GLFW_KEY_I && action==GLFW_PRESS){
            amplitude+=0.05f;
        }

        if (key == GLFW_KEY_O && action==GLFW_PRESS){
            base-=0.05f;
        }
        if (key == GLFW_KEY_P && action==GLFW_PRESS){
            base+=0.05f;
        }

        if (key == GLFW_KEY_R && action==GLFW_PRESS){
            rPress=true;
        }
        if (key == GLFW_KEY_R && action==GLFW_RELEASE){
            rPress=false;
        }

        if (key == GLFW_KEY_TAB && action==GLFW_PRESS){
            tabPress=true;
        }
        if (key == GLFW_KEY_TAB && action==GLFW_RELEASE){
            tabPress=false;
        }

        if (key==GLFW_KEY_1){ scene = 1; }
        if (key==GLFW_KEY_2){ scene = 2; }
        if (key==GLFW_KEY_3){ scene = 3; }
        if (key==GLFW_KEY_4){ scene = 4; }
        if (key==GLFW_KEY_5){ scene = 5; }
        //Log::debug("base={}, height={}",base,amplitude);
    }
    int scene=1;

	virtual void mouseButtonCallback(int button, int action, int mods) override {
		//Log::info("MouseButtonCallback: button={}, action={}", button, action);
        if (button==0){
            if (action==1){
                leftClick=true;
            }else{
                leftClick=false;
            }
        } 
        if (button==1){
            if (action==1){
                rightClick=true;
            }else{
                rightClick=false;
            }
        }
        
	}

	virtual void cursorPosCallback(double xpos, double ypos) override {

        mousePos=glm::vec3((float)xpos, (float)ypos, 0.f);

        if(leftClick){
            dx= float(xpos - lastX);
            dy= float(ypos - lastY);
            lastX = xpos;
            lastY = ypos;
            float sens = 0.005f;
            theta += dy * sens;
            phi   -= dx * sens;
            phi = glm::clamp(phi,(float) -M_PI/2.f + 0.01f,
                      (float) M_PI/2.f - 0.01f);

        }else{
            dx = 0.f;
            dy = 0.f;
        }
		//Log::info("CursorPosCallback: xpos={}, ypos={}", xpos, ypos);
	}

	virtual void scrollCallback(double xoffset, double yoffset) override {
		//Log::info("ScrollCallback: xoffset={}, yoffset={}", xoffset, yoffset);
        scrollDist = std::max((float)yoffset+ scrollDist, 0.5f);
	}

	virtual void windowSizeCallback(int width, int height) override {
		//Log::info("WindowSizeCallback: width={}, height={}", width, height);
		CallbackInterface::windowSizeCallback(width, height); // Important, calls glViewport(0, 0, width, height);
        windowWidth=width;
        windowHeight=height;
	}
    glm::vec3 getMousePos(){
        float x = 2.f*mousePos.x / windowWidth -1.f;
        float y = 1.f-2.f*mousePos.y / windowHeight ;
        return glm::vec3(x,y,0.f);
    }
    int getSubdivisions(){
        return subdivisions;
    }
    glm::vec3 getCameraPos(){
        return scrollDist * glm::vec3(
                std::cos(phi) * std::cos(theta),
                std::cos(phi) * std::sin(theta),
                std::sin(phi));
    }

    bool leftClick=false;
    bool rightClick=false;
    bool bPress=false;
    bool cPress=false;
    bool rPress=false;
    bool sPress=false;
    bool wPress=false;
    bool tabPress=false;

    glm::vec3 mousePos;
    float windowHeight;
    float windowWidth;

    int subdivisions=2;
    float amplitude=0.6f;
    float base=-0.1f;
    float theta=0.f;
    float phi=0.f;
    float lastX;
    float lastY;
    float dx ;
    float dy ;
    float scrollDist = 3.f;
};

