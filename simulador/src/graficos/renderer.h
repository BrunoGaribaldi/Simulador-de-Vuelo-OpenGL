#pragma once
#include "common/resource_manager.h"   // trae ShaderSource, los textos de los shaders
#include "common/camera_data.h"        // trae CameraData, la vista y la proyección
#include "graficos/shader.h"           // trae Shader, el programa que dibuja
#include "mundo/scene.h"               // trae Scene, lo que hay que dibujar
#include "common/circuit_state.h"
#include "graficos/line_buffer.h"
#include "mundo/hud.h"

// Renderer es el único que da la orden de dibujar.
// Es dueño de los shaders y maneja el estado de OpenGL, como el test de profundidad.
// Lee la escena y la cámara, pero no las modifica.
class Renderer{

public:

    // compila el shader y prende el test de profundidad (osea el z-buffer). Se llama una vez, antes del bucle.
    // Devuelve false si el shader no compiló.
    bool init(const ShaderSource& solid_source, const ShaderSource& sky_source, const ShaderSource& hud_source);

    // dibuja la escena vista desde la cámara. Se llama una vez por cuadro.
    //void draw(const Scene& scene, const CameraData& camera, const CircuitState& circuit) const;
    //agregamos el hud y el const de al final lo sacamos. ese const promete que draw no cambia nada de Renderer, 
    //y ahora sí lo va a cambiar, porque hud_lines_.update sube datos nuevos y cambia count_ adentro de hud_lines_, que es un miembro de Renderer.
    //con el const puesto no nos dejaría llamar a update
    void draw(const Scene& scene, const CameraData& camera, const CircuitState& circuit, const Hud& hud, bool hud_is_on, bool night, bool wing_lights_on);
private:

    Shader solid_shader_;   // el shader de los objetos sólidos. Se borra cuando se destruye el Renderer.

    Shader sky_shader_;// los shaders de cielo.

    Shader hud_shader_;

    LineBuffer hud_lines_;
};
