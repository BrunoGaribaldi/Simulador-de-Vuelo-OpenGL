#include "mundo/camera_system.h"
#include <glm/gtc/matrix_transform.hpp> // aca viene glm::perspective, lookAt y translate


CameraSystem::CameraSystem(int width, int height){
    //vamos a inicializar data_ osea view y projection. perspective(fovy, aspect, near, far)
    data_.projection = glm::perspective(glm::radians(45.0f), (float) width/height, 0.1f, 100.0f);
    //lookat(eye, center, up) por el momento hardcodeados
    data_.view = glm::lookAt(glm::vec3(5.0f, 3.0f, -8.0f), glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}