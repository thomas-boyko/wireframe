#pragma once

#include <vector>
#include "Curve.h"
#include "Geometry.h"

struct ControlGrid {
    std::vector<glm::vec3> pts;
    int uCount, vCount;
    glm::vec3& at(int u, int v) { 
        return pts[v * uCount + u]; 
    }
};
 
class Surface{
public:
    Surface(int rows, int cols){
        cg.uCount = cols;
        cg.vCount =rows;
        for (int i = 0; i < rows;i++){
            for (int j = 0; j < cols;j++){

                float x = i*2.f/rows-1.f;
                float y = j*2.f/cols-1.f;

                float r = 0.5f-(float)rand()/(2.f*RAND_MAX);

                cg.pts.push_back(glm::vec3(x,r,y));
            }
        }
    }

    void render();
    void subdivide(int d);
    void initialize(int rows, int cols);

    void generateTensorGeometry();
    void subdivideNoise(int subdivisions, float a, float b);

    void toggleColorful(){colorful = !colorful;}

private:
    std::vector<glm::vec3> points;

    CPU_Geometry cgeom;
    GPU_Geometry ggeom;

    //ControlGrid ;
    ControlGrid cg;
    //renderGrid
    ControlGrid rg;

    bool colorful = true;
};
