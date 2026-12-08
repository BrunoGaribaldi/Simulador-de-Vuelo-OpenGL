#pragma once
#include <glm/glm.hpp>
#include <vector>

struct CircuitState{

    std::vector<glm::vec3> checkpoints; // lista con el centro de cada checkpoint

    unsigned int next = 0; //es la posición en la lista del próximo checkpoint. arranca en cero que es el primero.

    bool completed = false;

};