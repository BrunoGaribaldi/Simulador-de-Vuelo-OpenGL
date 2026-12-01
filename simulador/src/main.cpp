#include <iostream>

// GLAD se incluye antes que GLFW
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "common/resource_manager.h"


int main()
{

    // Se carga el modelo del avión.
    ResourceManager resources("assets");
    //cargamos el modelo del avión desde ese archivo.
    const ModelData& aircraft_model = resources.load_model("s211", "modelos/s211-v3.obj");
    if (aircraft_model.empty()) {
        return 1;
    }

    // Iniciar GLFW
    if (!glfwInit()) {
        std::cerr << "No se pudo iniciar GLFW\n";
        return 1;
    }

    // Pedir OpenGL 4.6 en core profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear la ventana con su contexto de OpenGL
    GLFWwindow* window = glfwCreateWindow(800, 600, "Simulador de vuelo", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "No se pudo crear la ventana\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);

    // Cargar las funciones de OpenGL
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "No se pudieron cargar las funciones de OpenGL\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // Sincronizar con el monitor
    glfwSwapInterval(1);

    // Bucle principal, se repite hasta que se cierra la ventana
    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Liberar los recursos
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
