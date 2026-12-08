#pragma once
#include "common/mesh_data.h"   // trae ModelData, el modelo del avión en RAM
#include "mundo/aircraft.h"     // trae Aircraft, el avión de la escena
#include "mundo/terrain.h"
#include "graficos/mesh.h"
#include "graficos/texture.h"

// Scene sabe qué objetos hay en el mundo y es su dueña.
// Por ahora solo tiene el avión. Más adelante se suman el terreno, el cielo y los checkpoints.
// No dibuja. Renderer lee la escena para dibujarla.
class Scene{

public:

    // carga en la placa todo lo que tiene la escena. Avión y skyfaces y la textura del terreno.
    void load(const ModelData& aircraft_model, const std::vector<ImageData>& sky_faces, const ImageData& grass);

    // devuelve el avión, que Renderer va a leer para dibujarlo.
    const Aircraft& aircraft(void) const {
        return aircraft_;
    }

    const Terrain& terrain(void) const {
        return terrain_;
    }

    void update(const WorldPose& aircraft_pose); // con eso actualizamos la posición del avion en el mundo con el fdm

    const Mesh& checkpoint_mesh(void) const{
        return checkpoint_mesh_; 
    }

    const Texture& sky_texture(void) const{
        return sky_texture_;
    }


private:

    Aircraft aircraft_;   // el avión. Cuando se destruye la escena, se destruyen él y sus mallas.
    Terrain terrain_;
    Mesh checkpoint_mesh_;
    Texture sky_texture_; //la textura del cielo
};
