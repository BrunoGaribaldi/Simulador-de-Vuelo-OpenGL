#include "mundo/scene.h"
#include "common/primitives.h"


void Scene::load(const ModelData& aircraft_model, const std::vector<ImageData>& sky_faces, const ImageData& grass){

    // el avión carga sus mallas y arma su matriz de modelo.
    aircraft_.load(aircraft_model);
    terrain_.load(grass);
    checkpoint_mesh_.load(primitives::cube());
    sky_texture_.load_cubemap(sky_faces);
}

//scene recibe WorldPose y se la pasa al avión. 
void Scene::update(const WorldPose& aircraft_pose){
    aircraft_.set_pose(aircraft_pose);
    // despues de mover al avión, en cada cuadro el terreno se acomoda alrededor del avion.
    terrain_.update(aircraft_pose.position); 
}