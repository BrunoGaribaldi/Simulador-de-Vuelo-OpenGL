#include "mundo/aircraft.h"
#include <glm/gtc/matrix_transform.hpp>   // trae glm::rotate


void Aircraft::load(const ModelData& data){

    // recorremos el modelo. En cada vuelta name es el nombre del material y mesh_data son sus datos en RAM.
    for (const auto& [name, mesh_data] : data) {
        // meshes_[name] crea una Mesh vacía con ese nombre y devuelve una referencia a ella.
        // load sube los datos a la placa en esa misma malla, sin copiarla ni moverla.
        meshes_[name].load(mesh_data);
    }

    // En el OBJ la nariz apunta hacia -X y queremos que apunte hacia -Z, el norte de la escena.
    // Para eso giramos -90° alrededor del eje Y. Es negativo porque, mirando desde arriba,
    // ir de -X a -Z es sentido horario. Partimos de la identidad, así queda solo el giro.
    model_ = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}
