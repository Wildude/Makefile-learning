#pragma once
#include <OGL_namespace.hpp>
// for texture processing
// #include <glad/stb_image.h>
class Texture{
    GLuint textureRef,
    magFilter, minFilter, wrap;
    int width, height;
    unsigned char* pixelData;
    void refresh();
    public:
    //
    const Texture& operator=(const Texture& other);
    /*inline*/ GLuint getTexRef() const;
    void setDims(int wid, int hei);
    //
    Texture(const char* filename);
    // generate an empty texture - used by RenderTarget class
    Texture(int w, int h, 
        int magFil, 
        int minFil,
        int wrp
    );
    // upload pixel data to GPU
    void uploadData();
};