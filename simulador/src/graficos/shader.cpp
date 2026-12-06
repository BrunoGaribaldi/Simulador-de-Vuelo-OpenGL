#include <iostream>

#include "graficos/shader.h"
#include <glad/gl.h>



void Shader::clear()
{

    glDeleteProgram(id_); // glDeleteProgram (0) es legal: no hace nada. Borramos el programa de la placa.
    id_ = 0U;             // Ponemos la variable en 0 (no hay shader)

}

Shader::~Shader() //destructor.
{
    clear();
}

void Shader::use() const
{
    glUseProgram(id_);
}


// constructor que mueve.
// Antes                Despues
// a.id_=3              a.id_=0
// b.id_=no existe      b.id_=3

//: id_(other.id_) hace que el nuevo objeto empiece con el número del otro. 
// Shader b = std::move(a);  b se crea en esta línea    → constructor que mueve
Shader::Shader(Shader&& other) noexcept : id_(other.id_)
{
    other.id_ = 0U; //vaciamos el otro objeto
}


// es la funcion que c++ ejecuta cuando escribis = entre dos shader que ya existen.
// b ya existe aca, no es como la funcion anterior que se crea.
// Shader b; 
// b = std::move(a); le asignamos otro          → operator= que mueve
Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other) {
        // 1. liberar el programa propio
        clear();
        // 2. tomar el número de other
        id_ = other.id_; 
        // 3. dejar other en 0
        other.id_ = 0U;
    }
    return *this;
}


// funcion auxiliar para compilar un shader, la vamos a usar en compile_from_source y devuelve el numero del shader.
unsigned int compile_shader(GLenum type, const std::string& source){

    unsigned int shader = glCreateShader(type); //aca viene GL_VERTEX_SHADER o GL_FRAGMENT_SHADER

    // Esta transformación aca es por el tema de que opengl es de c, no c++ y no sabe que es un std::string (asi tenemos guardados los shaders en el resource_manager)
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr); // el 1 es para indicar que vamos a enviar 1 solo texto, &text es la dirección del texto.

    glCompileShader(shader); //compilamos

    //revisamos si compiló bien (lo sacamos de la slide.)
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint largo = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &largo); 
        std::string log(largo, '\0');
        glGetShaderInfoLog(shader, largo, nullptr, log.data());
        std::cerr << "Error al compilar Shader: " << log << std::endl;
        glDeleteShader(shader); // si no compilo lo borramos
        return 0; // devolvemos 0 si hay error (no hay shader)
    }

    return shader;
}

bool Shader::compile_from_source(const std::string& vs, const std::string& fs){

    unsigned int vertex = compile_shader(GL_VERTEX_SHADER, vs); 
    unsigned int fragment = compile_shader(GL_FRAGMENT_SHADER, fs); 

    // si cualquiera devuelve cero, eliminamos el shader, recorda que glDeleteShader(0) no hace nada asi que no importa cual de los dos haya fallado.
    if (vertex==0 || fragment == 0){
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return false;
    }

    // creamos el programa
    unsigned int program = glCreateProgram();

    // agregamos los shaders a ese programa
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);

    // enlazamos
    glLinkProgram(program);

    // Después de enlazar, el programa ya tiene el código compilado y los shaders solo ocupan memoria en la placa. Si no los borramos, quedan ahí hasta que se cierre el programa.
    // Por eso los podemos borrar a ambos.
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    // revisamos si se enlazó, igual que en compile_shader pero con las funciones de Program.
    GLint ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::string log(length, '\0');
        glGetProgramInfoLog(program, length, nullptr, log.data());
        std::cerr << "Error al enlazar el programa\n" << log;
        glDeleteProgram(program); // si no se enlazó lo borramos
        return false;
    }

    // salió todo bien. Liberamos el programa anterior, si había uno, y guardamos el nuevo.
    clear();
    id_ = program;
    return true;
}


void Shader::set_uniform(const std::string& name, const glm::mat4& m) const{
    const int loc = glGetUniformLocation(id_, name.c_str()); //preguntamos al shader identificado por id_ qué número tiene el uniform con ese nombre.
    glProgramUniformMatrix4fv(id_, loc, 1, GL_FALSE, &m[0][0]);   // Cargamos la matriz en la ubicación que nos devuelve el shader.
                                                                  // id_ es el shader. osea es el programa acordate que los shaders los terminamos borrando, nos quedamos con el compilado.
                                                                  // loc es la ubicación
                                                                  // 1 es la cantidad de matrices. Mandamos una sola.
                                                                  // &m[0][0] es la dirección del primer número de la matriz para que pueda recorrerla.
}


void Shader::set_uniform(const std::string& name, const glm::mat3& m) const{
    const int loc = glGetUniformLocation(id_, name.c_str()); 
    glProgramUniformMatrix3fv(id_, loc, 1, GL_FALSE, &m[0][0]);  
}

void Shader::set_uniform(const std::string& name, const glm::vec3& v) const{
    const int loc = glGetUniformLocation(id_, name.c_str()); 
    glProgramUniform3fv(id_, loc, 1, &v[0]);   
}

void Shader::set_uniform(const std::string& name, float value) const{
    const int loc = glGetUniformLocation(id_, name.c_str()); 
    glProgramUniform1f(id_, loc, value);   
}
