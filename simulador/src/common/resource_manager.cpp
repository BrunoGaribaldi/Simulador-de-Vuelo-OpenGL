#include "common/resource_manager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

//para cargar imágenes.
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>


std::string read_text_file(const std::string& path){
    std::ifstream file(path);

    if (!file){
        std::cerr<< "No se pudo abrir el archivo "<< path << "\n";
        return "";
    } 

    std::string line; // para recorrer cada línea del archivo.
    std::string text;

    while(std::getline(file, line)){
        text += line + "\n"; // fijate que es la misma funcion que usamos en load_model. getline te da la linea completa pero elimina el \n, por eso se lo agregamos.
    }

    return text;

}

// constructor.
ResourceManager::ResourceManager(const std::string& assets_root) : assets_root_(assets_root) {}

//funcion para cargar un modelo desde un archivo. Por ejemplo el modelo obj del avion.
const ModelData& ResourceManager::load_model(const std::string& name, const std::string& path){

    //revisamos que el modelo ya no este cargado y si lo está lo devolvemos.
    if ((models_.count(name)) > 0) {
        return models_[name];
    }

    ModelData& model = models_[name];

    std::string full_path = assets_root_ + "/" + path;
    std::ifstream file(full_path);

    if (!file){
        std::cerr<< "No se pudo abrir el archivo "<< full_path << "\n";
        return model;
    }

    std::string line; // para recorrer cada línea del archivo.

    //lo que vamos a leer del archivo obj del avión.
    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::string material;
    std::vector<glm::vec2> tex_coords;


    // recordá que cada linea tiene un significado y empieza con una palabra que dice qué datos tiene
    // v 0.338956 -0.193309 -0.971664     posición, con x, y, z
    // vt 0.146653 0.352025               coordenadas de textura, con dos números
    // vn 0.166847 0.985777 -0.020145     normal, con x, y, z
    // usemtl acmat_0                     material de las caras que siguen

    while(std::getline(file, line)){

        std::istringstream input (line); //es un istringstream llamado input a partir de line.

        std::string type;
        input >> type;

        //según la primera palabra, guardamos los datos en la lista que corresponde.
        if (type == "v") {
            glm::vec3 position;
            input >> position.x >> position.y >> position.z; // esto es por ejemplo: std::istringstream input("Ana 22 1.65"); --> input >> name >> age >> height;   // name = "Ana", age = 22, height = 1.65
            positions.push_back(position); // pushback agrega un elemento al final de un vector.
        } else if (type == "vt") {
            glm::vec2 tex_coord;
            input >> tex_coord.x >> tex_coord.y;
            tex_coords.push_back(tex_coord);
        } else if (type == "vn") {
            glm::vec3 normal;
            input >> normal.x >> normal.y >> normal.z;
            normals.push_back(normal);
        } else if (type == "usemtl") {
            //el material vale para todas las caras que siguen, hasta el próximo usemtl.
            input >> material;

        } else if (type == "f") {

            // hasta aca tenemos las posiciones, las normales y las coordenadas de textura en listas separadas.
            // Veamos una cara: f 2/1/1 5/2/2 6/3/3 4/4/4 --> cada grupo es una esquina de la cara por ejemplo 5/2/2 usa la posición
            // 5, la coordenada de textura 2 y la normal 2. Como los vectores empiezan en 0, buscamos esos datos en positions[4], tex_coords[1] y normals[1].
            // vamos a dibujar triangulos, pero casi todas las caras tienen 4 esquinas o mas, para dividirlas, vamos a fijar la primer esquina y la
            // vamos a unir con cada par de esquinas seguidas.
            // Con i = 1 usamos las esquinas 0, 1 y 2. Con i = 2 usamos las esquinas 0, 2 y 3.
            // Una cara de 3 esquinas da 1 triangulo, una de cuatro da 2 y una de cinco da 3.

            char slash; // este representa la / de las f osea de 2/1/1 x ej. Nos sirve para leer.
            std::vector<Vertex> corners;
            int p; //punto
            int t; //textura
            int n; //normal

            while(input >> p >> slash >> t >> slash >> n){
                //los índices del obj empiezan en 1 y los de los vectores en 0, por eso restamos 1.
                Vertex vertex;
                vertex.position = positions[p - 1];
                vertex.normal = normals[n - 1];
                vertex.tex_coords = tex_coords[t - 1];
                corners.push_back(vertex);
            }

            //buscamos la malla del material, si no existe se crea vacía. Va con & para no modificar una copia.
            MeshData& mesh = model[material];
            
            //dividimos la cara en triángulos con las esquinas 0, i e i + 1.
            for (unsigned int i = 1; i + 1 < corners.size(); i++) {
                unsigned int first = mesh.vertices.size(); //índice del primer vértice de este triángulo.

                mesh.vertices.push_back(corners[0]);
                mesh.vertices.push_back(corners[i]);
                mesh.vertices.push_back(corners[i + 1]);

                mesh.indices.push_back(first);
                mesh.indices.push_back(first + 1);
                mesh.indices.push_back(first + 2);
            }
        }
    }

    return model;
}


// funcion para leer los shaders.
const ShaderSource& ResourceManager::load_shader_source (const std::string& name, const std::string& vs_path, const std::string& fs_path){

    //revisamos que el shader ya no este cargado y si lo está lo devolvemos.
    if ((shaders_.count(name)) > 0) {
        return shaders_[name];
    }

    ShaderSource& source = shaders_[name]; // en el caso de que no lo tengamos creamos la entrada en el map, con un shadersource vacio que vamosa crear ahora.

    source.vs = read_text_file(assets_root_ + "/" + vs_path);

    source.fs = read_text_file(assets_root_ + "/" + fs_path);

    return source;

}


ImageData ResourceManager::load_image(const std::string& path, bool flip){
    ImageData image;
    std::string full_path = assets_root_ + "/" + path;

    //configuración de la bilbioteca. Si flip es true 1, sino 0
    stbi_set_flip_vertically_on_load(flip ? 1 : 0);

    int channels;
    unsigned char* data = stbi_load(full_path.c_str(), &image.width, &image.height, &channels, 4);

    if (data == nullptr){
        std::cerr<<"No se pudo abrir el archivo de Imágen "<<full_path<<std::endl;
        return image;
    }

    // se copian los pixeles al vector.
    image.pixels.assign(data, data + image.width * image.height * 4);

    //se libera la copia de la biblioteca
    stbi_image_free(data);

    return image;
}