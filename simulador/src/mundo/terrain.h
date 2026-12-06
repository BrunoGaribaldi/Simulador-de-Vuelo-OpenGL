#pragma once
#include <glm/glm.hpp>
#include "graficos/mesh.h"      // trae Mesh, la malla del terreno en la placa
#include "common/material.h"    // trae Material, el color del terreno


// Terrain es el piso del mundo. Arma su malla con código, una grilla de N x N celdas,
// y guarda su material y su matriz de modelo. No dibuja. Renderer lo lee para dibujarlo.
class Terrain{

public:

    // arma la grilla, la sube a la placa, elige el material y arma la matriz de modelo.
    void load(void);

    // devuelve la malla, que Renderer va a dibujar.
    const Mesh& mesh(void) const {
        return mesh_;
    }

    // devuelve el material, que Renderer le va a mandar al shader.
    const Material& material(void) const {
        return material_;
    }

    // devuelve la matriz de modelo, que Renderer le va a mandar al shader como uModel.
    const glm::mat4& model(void) const {
        return model_;
    }

private:

    Mesh mesh_;              // una sola malla, porque el terreno es una pieza.
    Material material_;      // su color.
    glm::mat4 model_ {1.0f}; // su matriz de modelo. La arma load para centrar el terreno debajo del avión.
};
