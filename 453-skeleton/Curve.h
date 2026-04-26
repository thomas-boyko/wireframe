#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include "Geometry.h"
#include "ShaderProgram.h"
#include "Log.h"

class Curve{
public:
    Curve(){
        controlSurface = std::vector<std::vector<glm::vec3>>(ROWS, std::vector<glm::vec3>(COLS));
        for(int i = 0; i< ROWS; i++){
            for(int j = 0; j< COLS; j++){
                float x =-1.f+(i* 2.f/ROWS);
                float y =-1.f+(j* 2.f/COLS);
                controlSurface[i][j] = glm::vec3(x,y,(float)std::rand()/RAND_MAX);
            }
        }
    }

    glm::vec3 casteljauPoint(int r, int i , float t);
    std::vector<glm::vec3> casteljau(float step);

    std::vector<glm::vec3> bspline2(std::vector<glm::vec3> in, int d);
    std::vector<glm::vec3> bspline3(std::vector<glm::vec3> in, int d);

    void rightClick(glm::vec3 click);
    void leftClick(glm::vec3 click);
    void initialize();

    void generateGeometry();
    void generateRevolutionGeometry();

    void render(ShaderProgram& shader, int type);

    std::vector<glm::vec3> getPoints();
    void setSubdivisions(int s);
    int getSubdivisions();
    glm::vec3 getCentroid();

    void swapType();
    void toggleControlLines();
    void toggleColorful(){colorful = !colorful;}

    std::vector<glm::vec3> noisySubdivide(std::vector<glm::vec3> in, int d, float a, float b);

    bool wire = true;
    bool shouldUpdate=true;
    std::vector<glm::vec3> points = {{0.f,0.f,0.f}}; 
private:

    const int ROWS = 9;
    const int COLS = 10;
    std::vector<std::vector<glm::vec3>> controlSurface;

    bool showControl= true;
    
    CPU_Geometry line_cpu;
    CPU_Geometry point_cpu;
    CPU_Geometry surface_cpu;

    GPU_Geometry line_gpu;
    GPU_Geometry point_gpu;
    GPU_Geometry surface_gpu;
    bool colorful = true;

    int subdivisions = 2;

    const glm::vec3 bg_colour{0x28/255.f, 0x28/255.f, 0x28/255.f};       // #282828
    const glm::vec3 line_colour{0xEB/255.f, 0xDB/255.f, 0xB2/255.f};  // #EBDBB2
    const glm::vec3 point_colour{0xD7/255.f, 0x99/255.f, 0x21/255.f}; // #D79921
    const glm::vec3 control_colour{0x98/255.f, 0x97/255.f, 0x1a/255.f}; // #98971a

    const int BEZIER = 0;
    const int BSPLINE = 1;

    int curveType=BEZIER;

};
