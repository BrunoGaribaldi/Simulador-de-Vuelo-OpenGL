#include "mundo/scene.h"


void Scene::load(const ModelData& aircraft_model){

    // el avión carga sus mallas y arma su matriz de modelo.
    aircraft_.load(aircraft_model);
    terrain_.load();
}
