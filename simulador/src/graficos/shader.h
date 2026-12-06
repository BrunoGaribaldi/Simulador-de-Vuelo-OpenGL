#pragma once
#include <string>
#include <glm/glm.hpp>



// interfaz de clase.
class Shader
{


public:

    // Crear y destruir
    Shader() = default;                           // crea shader vacio con id_ en 0
    ~Shader();                                    // destructor y libera el programa de la gpu.

    // Copiar y mover
    Shader(const Shader&) = delete;               // prohibe crear un shader copiando otro, como shader b = a
    Shader& operator=(const Shader&) = delete;    // prohibe copiar un shader en otro que ya existe.
    Shader(Shader&& other) noexcept;              // El objeto nuevo toma el programa de other, y other queda en 0.
    Shader& operator=(Shader&& other) noexcept;   // hace lo mismo con un shader que ya existe, liberando primero su programa.

    // Usar el programa
    bool compile_from_source(const std::string& vs, const std::string& fs); // recibe lo que lee el resourcemanager, los compila, los une en un programa y guarda su id_
    void use(void) const;                                                   // usa el programa glUseProgram
    void clear(void);                                                       // borra el programa glDeleteProgram y deja id_ = 0

    unsigned int id(void) const { return id_; }                             // devuelve el numero del programa.

    //función para mandar los datos uniform a los shaders.
    //name es el nombre del uniform, m es la matriz de transformación que vamos a usar (mvp)
    void set_uniform(const std::string& name, const glm::mat4& m) const;

    //para la matriz de normales.
    void set_uniform(const std::string& name, const glm::mat3& m) const;

    // mandamos colores, dirección del sol y posición de la camara.
    void set_uniform(const std::string& name, const glm::vec3& v) const;

    //para el brillo, el ns de la fórmula.
    void set_uniform(const std::string& name, float value) const;


private:
    unsigned int id_ {0U};                        // un entero, no cuatro
};