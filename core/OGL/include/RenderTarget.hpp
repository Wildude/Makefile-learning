#pragma once
#include <Texture3D.hpp>
class RenderTarget{
    int width = 0, height = 0;
    GLuint frameBufferRef;
    Texture texture;
    void refresh();
    public:
    //
    const RenderTarget& operator=(const RenderTarget& other);
    //
    void setResolution(const std::vector<float>& resolution);
    const GLuint& getFrameBufferRef() const;
    const int& getWidth() const;
    const int& getHeight() const;
    const Texture& getTexture() const;
    GLuint& getFrameBufferRef();
    int& getWidth();
    int& getHeight();
    Texture& getTexture();
    Texture* getTextureP();
    //
    RenderTarget(const std::vector<float>& resolution, 
        int magFilter = GL_NEAREST, 
        int minFilter = GL_NEAREST, 
        int wrap = GL_CLAMP_TO_EDGE
    );
};