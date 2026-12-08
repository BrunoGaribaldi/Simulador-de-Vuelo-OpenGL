#include "mundo/game_logic.h"

GameLogic::GameLogic(){

    //posición de los checkpoints.
    state_.checkpoints = {{0, 5000, -3000}, {800, 5100, -7000}, {3000, 5200, -10500}, {6500, 5100, -12500}, {10500, 5000, -12500}};
}

void GameLogic::update(const glm::vec3& aircraft_position){

    // si el circuito se completo nos vimos.
    if (state_.completed){
        return;
    }

    // medimos la distancia del avion al siguiente punto.
    // glm::distance resta los dos puntos y mide el largo del vector que queda. 
    float distance = glm::distance(aircraft_position, state_.checkpoints[state_.next]);

    //si estamos mas cerca que el radio pasamos al siguiente.
    if (distance < radius_){

        state_.next++;
        //llegamos al ultimo checkpoint
        if (state_.next == state_.checkpoints.size()){
            state_.completed = true;
        } 
    }
}