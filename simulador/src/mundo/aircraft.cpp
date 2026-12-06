#include "mundo/aircraft.h"
#include <glm/gtc/matrix_transform.hpp>   // trae glm::rotate


void Aircraft::load(const ModelData& data){

    // recorremos el modelo. En cada vuelta name es el nombre del material y mesh_data son sus datos en RAM.
    for (const auto& [name, mesh_data] : data) {
        // meshes_[name] crea una Mesh vacía con ese nombre y devuelve una referencia a ella.
        // load sube los datos a la placa en esa misma malla, sin copiarla ni moverla.
        meshes_[name].load(mesh_data);
    }

    // un material por malla, con la misma clave que meshes_. Los valores son los del archivo .mtl del avión,
    // en el orden kd, ks y shininess. Lo leemos el .mtl hardcodeamos los valores y chau
    materials_["acmat_0"] = Material{glm::vec3(1.0f), glm::vec3(0.2f), 16.0f};                        // casi todo el avión
    materials_["acmat_1"] = Material{glm::vec3(1.0f), glm::vec3(0.5f), 64.0f};                        // marco de la cabina y parte de la deriva
    materials_["acmat_2"] = Material{glm::vec3(0.547f, 0.566f, 0.596f), glm::vec3(1.0f), 64.0f};      // vidrio de la cabina
    materials_["acmat_3"] = Material{glm::vec3(0.8f), glm::vec3(0.2f), 16.0f};                        // pieza chica junto a la toma de aire
    materials_["acmat_4"] = Material{glm::vec3(0.0f), glm::vec3(0.2f), 16.0f};                        // pieza chica atrás

    // En el OBJ la nariz apunta hacia -X y queremos que apunte hacia -Z, el norte de la escena.
    // Para eso giramos -90° alrededor del eje Y. Es negativo porque, mirando desde arriba,
    // ir de -X a -Z es sentido horario.
    // Matriz modelo. Partimos de la identidad y escribimos trasladar, girar y escalar. Al vértice se le aplica al revés,
    // primero se escala por 2,4 para pasar a metros, después se gira y al final se lleva a la posición del avión.
    model_ = glm::mat4(1.0f);
    model_ = glm::translate(model_, position_);
    model_ = glm::rotate(model_, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    model_ = glm::scale(model_, glm::vec3(2.4f));
}
