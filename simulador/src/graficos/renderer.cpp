#include "graficos/renderer.h"
#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp> // me traen glm::translate y glm::scale


bool Renderer::init(const ShaderSource& solid_source, const ShaderSource& sky_source, const ShaderSource& hud_source){

    // si el shader no compila no podemos dibujar nada, así que avisamos con false.
    if (!solid_shader_.compile_from_source(solid_source.vs, solid_source.fs) || 
        !sky_shader_.compile_from_source(sky_source.vs, sky_source.fs)       ||
        !hud_shader_.compile_from_source(hud_source.vs, hud_source.fs)) 
    {
        return false;
    }

    // el test de profundidad viene apagado. Se prende una sola vez, al iniciar.
    glEnable(GL_DEPTH_TEST);

    hud_lines_.create();

    return true;
}


void Renderer::draw(const Scene& scene, const CameraData& camera, const CircuitState& circuit, const Hud& hud, bool hud_is_on, bool night, bool wing_lights_on){

    //este es el promedio de la fila del horizonte de las 4 caras laterales.
    //se recomienda calcularlo en cpu, pero da (0,76, 0,81, 0,89). Es más simple escribir ese número que programar el promedio, 
    //y como las imágenes no cambian, da lo mismo
    // el tinte del cielo. De día vale 1 y no cambia nada. De noche es un azul oscuro que oscurece el cielo,
    // la niebla y el reflejo de la cabina. Se calcula una sola vez y se usa en los tres lugares.
    glm::vec3 sky_tint(1.0f);
    if (night){
        sky_tint = glm::vec3(0.10f, 0.12f, 0.22f);
    }

    // la niebla es el color del horizonte con el mismo tinte del cielo, así de noche tampoco queda una franja.
    const glm::vec3 fog_color = glm::vec3(0.76f, 0.81f, 0.89f) * sky_tint;


    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    //dibujamos el cielo
    //activamos el shader.
    sky_shader_.use();

    //la vista sin traslación
    sky_shader_.set_uniform("uView", glm::mat4(glm::mat3(camera.view)));

    //proyección
    sky_shader_.set_uniform("uProjection", camera.projection);

    //
    sky_shader_.set_uniform("uFogColor", fog_color);
    sky_shader_.set_uniform("uSkyTint", sky_tint); // cada programa tiene sus uniforms. Si no se manda, vale 0 y el cielo sale negro.

    //textura en unidad 0
    glBindTextureUnit(0, scene.sky_texture().id());


    // la malla de los cubos. Reutilizamos la de los checkpoints total ya la tenemos cargada.
    glBindVertexArray(scene.checkpoint_mesh().vao());


    //apagamos el culling face porque el cubo lo vemos desde adentro. 
    //sus caras van en sentido antihorario vistas desde afuera asi que desde adentro son caras de atras.
    glDisable(GL_CULL_FACE);

    //test de profundidad.
    glDepthFunc(GL_LEQUAL);

    //dibujamos
    glDrawElements(GL_TRIANGLES, scene.checkpoint_mesh().count(), GL_UNSIGNED_INT, nullptr);

    //volvemos al test de antes.
    glDepthFunc(GL_LESS);

    // activamos el programa. glDrawElements dibuja con el programa que esté activo.
    solid_shader_.use();

    const glm::mat4 shift = glm::translate(glm::mat4(1.0f), -scene.aircraft().position());


    // la vista y la proyección son las mismas para todo lo que se dibuja en este cuadro.
    solid_shader_.set_uniform("uView", camera.view);
    solid_shader_.set_uniform("uProjection", camera.projection);

    //phong
    //la dirección del sol la cambiamos respecto a la etapa 3 para que coincida con el cielo y el sombreado quede coherente con el mismo.
    solid_shader_.set_uniform("uLightDir", glm::normalize(glm::vec3(-0.71, 0.56, 0.42)));
    solid_shader_.set_uniform("uEyePos", camera.eye);
    //neblina
    solid_shader_.set_uniform("uFogColor", fog_color);
    solid_shader_.set_uniform("uFogVisibility", (float)18000.0f);
    solid_shader_.set_uniform("uSkyTint", sky_tint); // para el reflejo de la cabina.
    if (night){
        solid_shader_.set_uniform("uLightColor", glm::vec3(0.22f, 0.25f, 0.35f)); //Luz de luna.
        solid_shader_.set_uniform("uAmbient", glm::vec3(0.04f, 0.05f, 0.08f));
    }else{
        solid_shader_.set_uniform("uLightColor", glm::vec3(0.8f));
        solid_shader_.set_uniform("uAmbient", glm::vec3(0.2f));
    }

    // luces de las alas.
    // las puntas de las alas en coordenadas del modelo. La nariz apunta a -X, así que la izquierda es +Z y la derecha -Z.
    const glm::vec3 left_tip(0.46f, -0.19f, 1.75f);
    const glm::vec3 right_tip(0.46f, -0.19f, -1.75f);

    // las pasamos al mundo con la misma matriz que el avión, así las luces se mueven y giran con él.
    const glm::mat4 lights_model = shift * scene.aircraft().model();
    solid_shader_.set_uniform("uLeftLightPos", glm::vec3(lights_model * glm::vec4(left_tip, 1.0f)));
    solid_shader_.set_uniform("uRightLightPos", glm::vec3(lights_model * glm::vec4(right_tip, 1.0f)));

    // rojo a la izquierda y verde a la derecha, como en un avión de verdad. Apagadas valen 0.
    glm::vec3 left_color(0.0f);
    glm::vec3 right_color(0.0f);
    if (wing_lights_on){
        left_color = glm::vec3(3.0f, 0.0f, 0.0f);
        right_color = glm::vec3(0.0f, 3.0f, 0.0f);
    }
    solid_shader_.set_uniform("uLeftLightColor", left_color);
    solid_shader_.set_uniform("uRightLightColor", right_color);


    // las cinco mallas son del mismo avión, así que comparten la matriz de modelo.
    const Aircraft& aircraft = scene.aircraft();
    const Terrain& terrain = scene.terrain();
    glBindTextureUnit(1, terrain.texture().id()); // lo uso para el pasto en la cabina.
    //solid_shader_.set_uniform("uModel", aircraft.model());

    solid_shader_.set_uniform("uModel", shift * aircraft.model());
    solid_shader_.set_uniform("uUseTexture", 0.0f); // para el avión no usamos textura de pasto.

    //matriz de normales
    glm::mat3 normal_matrix = glm::transpose(glm::inverse(glm::mat3(aircraft.model())));
    solid_shader_.set_uniform("uNormalMatrix", normal_matrix);


    // dibujamos cada malla. name no se usa, pero hace falta para desarmar el par del mapa.
    for (const auto& [name, mesh] : aircraft.meshes()) {

        // si la camara es la de cabina, no dibujamos el vidrio, acmat_2
        if (name == "acmat_2" && !camera.draw_canopy){
            continue;
        }

        //traemos los materiales de las mallas del avión.
        const Material& material = aircraft.materials().at(name);

        //cargamos la data de los materiales a los shaders.
        solid_shader_.set_uniform("uKd", material.kd);
        solid_shader_.set_uniform("uKs", material.ks);
        solid_shader_.set_uniform("uShininess", material.shininess);
        solid_shader_.set_uniform("uReflect", material.reflectivity); // reflectividad de la cabina

        // activamos el VAO de esta malla, que sabe dónde están sus vértices y sus índices.
        glBindVertexArray(mesh.vao());
        // cada 3 índices forman un triángulo. count es la cantidad de índices, el tipo es unsigned int
        // y nullptr es el byte del EBO desde donde se empieza a leer, o sea el principio.
        glDisable(GL_CULL_FACE); // apagamos el culling para el avión. No es un objeto cerrado y se ve el pasto a traves de las tomas de aire.
        glDrawElements(GL_TRIANGLES, mesh.count(), GL_UNSIGNED_INT, nullptr);
    }


    //dibujamos el terreno.
    //const Terrain& terrain = scene.terrain();

    // el terreno tiene su propia matriz de modelo, la que lo centra debajo del avión,
    // así que hay que mandar la suya y su matriz de normales. Pisan las del avión, que ya se dibujó.`
    //solid_shader_.set_uniform("uModel", terrain.model());
    //solid_shader_.set_uniform("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(terrain.model()))));

    // su material, un solo verde para todo el terreno.
    solid_shader_.set_uniform("uKd", terrain.material().kd);
    solid_shader_.set_uniform("uKs", terrain.material().ks);
    solid_shader_.set_uniform("uShininess", terrain.material().shininess);
    solid_shader_.set_uniform("uReflect", 0.0f);

    //glBindTextureUnit(1, terrain.texture().id());
    solid_shader_.set_uniform("uUseTexture", 1.0f); // para el terreno si

    // igual que con cada malla del avión, activamos su VAO y dibujamos todos sus índices.
    glBindVertexArray(terrain.mesh().vao());
    glEnable(GL_CULL_FACE); // para el terreno si prendemos el culling.

    //recorremos las matrices modelo del terreno.
    for (const glm::mat4& model : terrain.models()) {
        //solid_shader_.set_uniform("uModel", model);
        solid_shader_.set_uniform("uModel", shift * model);
        solid_shader_.set_uniform("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
        glDrawElements(GL_TRIANGLES, terrain.mesh().count(), GL_UNSIGNED_INT, nullptr);
    }

    solid_shader_.set_uniform("uUseTexture", 0.0f);


    //dibujamos el cubo
    //activo la malla
    glBindVertexArray(scene.checkpoint_mesh().vao());
    solid_shader_.set_uniform("uAmbient", glm::vec3(0.8f)); // le subo un poco la luz ambiente para los cubos para que se vean bien.
    for (unsigned int i = 0; i < circuit.checkpoints.size(); i++){

        glm::vec3 color(0.6f); //color de los que faltan

        if (i < circuit.next){//el checkpoint ya se alcanzó y pasa a verde
            color = glm::vec3(0.2f, 0.8f, 0.2f);
        }else if (i == circuit.next){ //es el próximo y pasa a amarillo
            color = glm::vec3(1.0f, 0.85f, 0.1f); 
        }

        glm::mat4 model = glm::translate(glm::mat4(1.0f), circuit.checkpoints[i]); // la traslación lo pone en el centro del checkpoint.
        model = glm::scale(model, glm::vec3(80.0f)); //escalamos a 80
        //solid_shader_.set_uniform("uModel", model);
        solid_shader_.set_uniform("uModel", shift * model);
        solid_shader_.set_uniform("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
        solid_shader_.set_uniform("uKd", color); 
        solid_shader_.set_uniform("uKs", glm::vec3(0.0f));
        solid_shader_.set_uniform("uShininess",1.0f);// 1 xq no queremos brillo
        glDrawElements(GL_TRIANGLES, scene.checkpoint_mesh().count(), GL_UNSIGNED_INT, nullptr);
    }

    // TODAVÍA TENEMOS ACTIVA LA MALLA DEL CUBO, APROVECHAMOS PARA LAS LUCES DE LAS ALAS.
    // luces de las alas.
    // una luz puntual ilumina lo que tiene cerca, pero ella no se ve. Para ver el foquito dibujamos un cubo chico en cada punta.
    // usamos la misma malla de los checkpoints, que ya quedó activada arriba.
    if (wing_lights_on){
        solid_shader_.set_uniform("uAmbient", glm::vec3(1.0f)); // con ambiente en 1 el cubo se ve de su color puro, como si brillara.

        glm::mat4 model = glm::translate(lights_model, left_tip);
        model = glm::scale(model, glm::vec3(0.04f)); // 0.06 del modelo por 2.4 son unos 14 cm.
        solid_shader_.set_uniform("uModel", model);
        solid_shader_.set_uniform("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
        solid_shader_.set_uniform("uKd", glm::vec3(1.0f, 0.0f, 0.0f));
        glDrawElements(GL_TRIANGLES, scene.checkpoint_mesh().count(), GL_UNSIGNED_INT, nullptr);

        model = glm::translate(lights_model, right_tip);
        model = glm::scale(model, glm::vec3(0.04f));
        solid_shader_.set_uniform("uModel", model);
        solid_shader_.set_uniform("uNormalMatrix", glm::transpose(glm::inverse(glm::mat3(model))));
        solid_shader_.set_uniform("uKd", glm::vec3(0.0f, 1.0f, 0.0f));
        glDrawElements(GL_TRIANGLES, scene.checkpoint_mesh().count(), GL_UNSIGNED_INT, nullptr);
    }

    //dibujamos el hud.
    // va ultimo porque se dibuja sobre toda la escena
    if (hud_is_on){
        // estas dos lineas preguntan si algo estaba prendido. Guardamos el estado anterior.
    const GLboolean depth_was_on = glIsEnabled(GL_DEPTH_TEST);
    const GLboolean cull_was_on = glIsEnabled(GL_CULL_FACE);

    

    //  en la anterior preguntamos si estaba prendido o apagado porque ahora lo vamos a apagar.
    // sin la profundidad las lineas del hud se dibujan siempre.
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    //glEnable(GL_BLEND); // ESTO LO HACE LAS SLIDES para hacer bordes suaves. Nosotros tenemos lineas nomas.

    // la ortográfica
    hud_shader_.use();
    float visible = 600.0f * camera.aspect;
    float margin = 0.5f * (visible - 800.0f);
    hud_shader_.set_uniform("uProjection", glm::ortho(-margin, 800.0f + margin, 0.0f, 600.0f));
    //hud_shader_.set_uniform("uProjection", glm::ortho(0.0f, 800.0f, 0.0f, 600.0f));

    //el color
    hud_shader_.set_uniform("uColor", glm::vec3(0.2f, 1.0f, 0.3f)); // le mandamos un verde brillante

    //subir y dibujar
    hud_lines_.update(hud.lines());
    glBindVertexArray(hud_lines_.vao());
    glLineWidth(2.0f);
    glDrawArrays(GL_LINES, 0, hud_lines_.count());// GL_LINES Toma de a dos puntos. cada par es una linea.
    glLineWidth(1.0f);


    //restauramos
    if (depth_was_on) glEnable(GL_DEPTH_TEST);
    if (cull_was_on) glEnable(GL_CULL_FACE);
    }

}
