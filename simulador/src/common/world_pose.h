#pragma once
#include <glm/glm.hpp>


// Guarda donde está el avión y hacia adonde apunta en los ejes de la escena.
struct WorldPose {
    glm::vec3 position;   // en metros, ejes de OpenGL
    float phi;            // alabeo
    float theta;          // cabeceo
    float psi;            // guiñada
};