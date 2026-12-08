#pragma once
#include <vector>
#include "common/resource_manager.h"

class Texture{

public:

    Texture() = default;                        
    ~Texture(); 

    Texture(const Texture&) = delete;               
    Texture& operator=(const Texture&) = delete;

    void load_cubemap(const std::vector<ImageData>& faces);

    // Textura del pasto.
    void load_2d(const ImageData& image);

    unsigned int id(void) const{
        return id_;
    }




private:

    unsigned int id_ {0U};  

};
    