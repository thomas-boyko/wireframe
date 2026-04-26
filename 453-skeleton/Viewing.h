#pragma once
#include "Curve.h"
#include "Log.h"

class Viewing{
public:
    glm::mat4 getTransformationMatrix(Curve& curve, int type, glm::vec3 cameraPos);
    glm::mat4 getLookAt(glm::vec3 p, glm::vec3 t);
    void nextView(){ 
        viewType++;
        if (viewType == 2){
            viewType=0;
        }
    }
private:
    int viewType = 0;
    const int CURVE_EDITOR = 0;
    const int ROTATE = 1;
};
