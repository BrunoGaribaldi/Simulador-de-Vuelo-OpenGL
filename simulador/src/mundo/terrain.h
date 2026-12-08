#pragma once
#include <glm/glm.hpp>
#include "graficos/mesh.h"      // trae Mesh, la malla del terreno en la placa
#include "common/material.h"    // trae Material, el color del terreno
#include <vector>
#include "graficos/texture.h"

// Terrain es el piso del mundo. Arma su malla con código, una grilla de N x N celdas,
// y guarda su material y su matriz de modelo. No dibuja. Renderer lo lee para dibujarlo.
class Terrain{

public:

    // arma la grilla, la sube a la placa, elige el material y arma la matriz de modelo.
    //void load(void);
    //necesitamos que reciba la imágen
    void load(const ImageData& grass);

    // devuelve la malla, que Renderer va a dibujar.
    const Mesh& mesh(void) const {
        return mesh_;
    }

    // devuelve el material, que Renderer le va a mandar al shader.
    const Material& material(void) const {
        return material_;
    }

    // devuelve la matriz de modelo, que Renderer le va a mandar al shader como uModel.
    /* const glm::mat4& model(void) const {
        return model_;
    } */

    void update(const glm::vec3& center); 

    //devuelve la lista con las matrices modelo, ahora tenemos 3x3 mallas, a partir de una sola cargada en memoria.
    const std::vector<glm::mat4>& models(void) const{
        return models_;
    };

    const Texture& texture(void) const{
        return texture_;
    }


private:

    Mesh mesh_;              // una sola malla, porque el terreno es una pieza.
    Material material_;      // su color.
    //glm::mat4 model_ {1.0f}; // su matriz de modelo. La arma load para centrar el terreno debajo del avión.

    std::vector<glm::mat4> models_; //lista de matrices modelo
    float tile_size_ {0.0f}; // es el lado de una baldosa en metros. "Tile" es baldosa en inglés. 
                            //Vale N * spacing, o sea 400 celdas por 50 m, que dan 20.000 m. Es el mismo número que hasta ahora llamábamos "el lado del terreno", porque cada baldosa es una copia entera de la malla.
                            //load lo calcula una vez, con tile_size_ = N * spacing;
                            
    Texture texture_;

};
