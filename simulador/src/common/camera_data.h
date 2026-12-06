#pragma once
#include <glm/glm.hpp>

struct CameraData{
    glm::mat4 view; //matriz vista V
    glm::mat4 projection; //matriz proyección P
    glm::vec3 eye; //posición de la camara en el mundo
};


struct CameraCommand {    // deltas
    float yaw_delta   = 0.0f;
    float pitch_delta = 0.0f;
    float dist_delta  = 0.0f;
};