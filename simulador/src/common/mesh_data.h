#pragma once
#include <vector>
#include <glm/glm.hpp>
#include <map>
#include <string>

// Datos de un vértice.
struct Vertex{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 tex_coords;
};

// Datos de una malla en RAM.
struct MeshData{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
};

// Modelo completo, con una malla por cada material. La clave es el nombre del material.
using ModelData = std::map<std::string, MeshData>;
