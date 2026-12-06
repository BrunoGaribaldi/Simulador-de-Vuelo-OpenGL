#pragma once
#include <glm/glm.hpp>

// Material de una malla. Son los datos del objeto que usa la fórmula de Phong (10 p. 6 y 7).
// Lo llena Aircraft y lo lee Renderer, que lo manda al shader antes de dibujar cada malla.
struct Material
{
    glm::vec3 kd;        // color del material. Se usa en la difusa y también en el ambiente, ka = kd
    glm::vec3 ks;        // color del brillo, la especular
    float shininess;     // el exponente ns. Cuanto más alto, más chico y nítido es el brillo
};
