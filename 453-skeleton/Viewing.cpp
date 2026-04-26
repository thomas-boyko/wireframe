#include "Viewing.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 Viewing::getLookAt(glm::vec3 p, glm::vec3 t){
    glm::mat4 view = glm::lookAt(p,t,glm::vec3(0.f,1.f,0.f));
    glm::mat4 proj = glm::perspective(glm::radians(45.f), 800.f/600.f, 0.1f, 100.f);
    return proj * view;
}

glm::mat4 Viewing::getTransformationMatrix(Curve& curve, int type, glm::vec3 cameraPos){
    if (type==2){
        return getLookAt(cameraPos,curve.getCentroid());
    } 
    if (type>=3){
        return getLookAt(cameraPos,glm::vec3(0.f,0.f,0.f));
    }
    return glm::mat4(1.f);
}
