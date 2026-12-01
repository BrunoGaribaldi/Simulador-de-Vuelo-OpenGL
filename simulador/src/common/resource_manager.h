#pragma once
#include <map>
#include <string>
#include "common/mesh_data.h"


class ResourceManager{

public:

    ResourceManager(const std::string& assets_root); //constructor, el & me permite recibir el texto sin copiarlo.
    const ModelData& load_model(const std::string& name, const std::string& path); //cargar modelo desde archivo

private:

    std::string assets_root_; //copia de la ruta a la carpeta de assets, va sin & porque se usa después del constructor.
    std::map<std::string, ModelData> models_; //los modelos cargados.

};

