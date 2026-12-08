#pragma once
#include <map>
#include <string>
#include "common/mesh_data.h"
#include <vector>

//Estructura para guardar los shaders.
struct ShaderSource{
    std::string vs;
    std::string fs;
};

struct ImageData{

    int width = 0;
    int height = 0; 
    std::vector<unsigned char> pixels; // los pixeles van uno atrás del otro
                                       // con 4 números de 8 bits para cada canal y 1 para la opacidad.

};

class ResourceManager{

public:

    ResourceManager(const std::string& assets_root); //constructor, el & me permite recibir el texto sin copiarlo.
    const ModelData& load_model(const std::string& name, const std::string& path); //cargar modelo desde archivo

    //Funcion para leer los archivos vs y fs. recibe el nombre y los path (ej solid, shaders/solid.vs, shaders/solid.fs)
    const ShaderSource& load_shader_source (const std::string& name, const std::string& vs_path, const std::string& fs_path); 

    // Devolvemos la imágen por valor, no por referencia. Una vez que se sube a la placa directamente se tira de la RAM.
    // EL flip es para invertir la imágen.
    ImageData load_image(const std::string& path, bool flip);


private:

    std::string assets_root_; //copia de la ruta a la carpeta de assets, va sin & porque se usa después del constructor.
    std::map<std::string, ModelData> models_; //los modelos cargados.
    
    // Mapa con el nombre de cada programa y su ShaderSource
    std::map<std::string, ShaderSource> shaders_;

};

