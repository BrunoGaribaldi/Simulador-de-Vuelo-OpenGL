#pragma once
#include <map>
#include <string>
#include "common/mesh_data.h"

//Estructura para guardar los shaders.
struct ShaderSource{
    std::string vs;
    std::string fs;
};

class ResourceManager{

public:

    ResourceManager(const std::string& assets_root); //constructor, el & me permite recibir el texto sin copiarlo.
    const ModelData& load_model(const std::string& name, const std::string& path); //cargar modelo desde archivo

    //Funcion para leer los archivos vs y fs. recibe el nombre y los path (ej solid, shaders/solid.vs, shaders/solid.fs)
    const ShaderSource& load_shader_source (const std::string& name, const std::string& vs_path, const std::string& fs_path); 

private:

    std::string assets_root_; //copia de la ruta a la carpeta de assets, va sin & porque se usa después del constructor.
    std::map<std::string, ModelData> models_; //los modelos cargados.
    
    // Mapa con el nombre de cada programa y su ShaderSource
    std::map<std::string, ShaderSource> shaders_;

};

