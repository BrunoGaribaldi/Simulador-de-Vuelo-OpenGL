#pragma once
#include <map>
#include <string>
#include <glm/glm.hpp>
#include "common/mesh_data.h"   // trae ModelData, el modelo en RAM que recibe load
#include "graficos/mesh.h"      // trae Mesh, una malla ya cargada en la placa
#include "common/material.h"    // trae Material, el color y el brillo de cada malla

#include "common/world_pose.h"


// Aircraft es el avión de la escena. Guarda sus mallas, una por material, y su matriz de modelo.
// Las mallas son la forma del avión y la matriz dice dónde está y hacia dónde mira.
// No dibuja. Renderer lee las mallas y la matriz para dibujarlo.
class Aircraft{

public:

    // carga cada malla del modelo en la placa y arma la matriz de modelo.
    void load(const ModelData& data);

    // devuelve las mallas, que Renderer va a recorrer para dibujar cada una.
    const std::map<std::string, Mesh>& meshes(void) const {
        return meshes_;
    }

    // devuelve la matriz de modelo, que Renderer le va a mandar al shader como uModel.
    const glm::mat4& model(void) const {
        return model_;
    }

    //devuelve el material de cada malla.
    const std::map<std::string, Material>& materials(void) const {
        return materials_;
    }

    // devuelve la posición
    const glm::vec3& position(void) const{
        return position_;
    }


    void set_pose(const WorldPose& pose);

private:

    // las mallas del avión. La clave es el nombre del material y el valor es su malla.
    std::map<std::string, Mesh> meshes_;

    // matriz de modelo. Empieza como identidad, con el 1.0f, y la arma load.
    glm::mat4 model_ {1.0f};

    //La clave es la misma que la de las mallas, cuidado.
    std::map<std::string, Material> materials_;

    // posicion del avión. arranca en 5mil porque creo que asi viene el fdm apenas arranca.
    glm::vec3 position_ {0.0f, 5000.0f, 0.0f};
};
