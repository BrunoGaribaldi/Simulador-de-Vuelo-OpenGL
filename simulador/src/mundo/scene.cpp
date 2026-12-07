#include "mundo/scene.h"


void Scene::load(const ModelData& aircraft_model){

    // el avión carga sus mallas y arma su matriz de modelo.
    aircraft_.load(aircraft_model);
    terrain_.load();
}

//scene recibe WorldPose y se la pasa al avión. 
void Scene::update(const WorldPose& aircraft_pose){
    aircraft_.set_pose(aircraft_pose);
}