// OpenGL namespace
#pragma once
#include <Basic.hpp> // also include iostream, string, vector and fstream
#include <SDL2/SDL.h>
#include <glad/glad.h>
namespace OGL
{
    // OpenGL related classes and functions can be defined here
    // For example, you can define a class for managing OpenGL textures, shaders, etc.
    // This is just a placeholder for the actual OpenGL code.
    /*inline*/ int setAttribute(SDL_GLattr attr, int value);
    /*inline*/ int getAttribute(SDL_GLattr attr, int* value);
    /*inline*/ SDL_GLContext crtContext(SDL_Window* window);
    /*inline*/ int initGlad();
    /*inline*/ void* loadFunc(const char* name);
    /*inline*/ void deleteContext(const SDL_GLContext& context);
    /*inline*/ const char* getInfo(GLenum info);
    /*inline*/ const char* getInfo();
    /*inline*/ const char* getVersion();
    /*inline*/ const char* getVendor();
    /*inline*/ const char* getRenderer();
    /*inline*/ const char* getShaderVersion();
    /*inline*/ void enable(GLenum setting);
    /*inline*/ void disable(GLenum setting);
    // Compile a shader and return its ID
    GLuint compileShader(GLenum type, const char* source);
    // Link vertex and fragment shaders into a program
    GLuint createShaderProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
    GLuint createShaderFromPath(const char* vertexPath, const char* fragmentPath);
    /*inline*/ void deleteShader(GLuint shaderRef);
    /*inline*/ void deleteProgram(GLuint programRef);
    // functions regarding vertex array objects (VAO)   
    /*inline*/ void crtVAO(GLuint& vao, int count = 1);
    /*inline*/ void bindVAO(GLuint vao);
    /*inline*/ void deleteVAO(GLuint& vao);
    // functions regarding vertex buffer objects (VBO)

    // creates a Vertex buffer object (VBO)
    /*inline*/ void crtVBO(GLuint& vbo, int count = 1);
    // binds a vertex buffer object (VBO) to the currently bound vertex array object (VAO)
    /*inline*/ void bindVBO(GLuint vbo, GLenum target = GL_ARRAY_BUFFER);
    // same as glBufferData but with a pointer to data
    /*inline*/ void inputVBO(const void* data, GLsizeiptr size, 
        GLenum usage, GLenum target = GL_ARRAY_BUFFER);
    // deletes the vertex buffer
    /*inline*/ void deleteVBO(GLuint& vbo);
    // functions regarding vertex attributes

    // gets the reference to the variable in a shader program
    GLuint getAttribLoc(GLuint program, const char* name);
    // associates the currently bound VBO to an attribute variable referenced by var_ref
    /*inline*/ void associateAttrib(GLuint var_ref, GLint size, 
        GLenum type, GLboolean normalized = GL_FALSE, GLsizei stride = 0, const void* pointer = NULL);
    /* specfies that the attribute variable referenced by var_ref is enabled 
    *  (data will be streamed from the VBO to it)
    */ 
    /*inline*/ void enableAttrib(GLuint var_ref);
    // size of primitives and such
    void setPointSize(GLfloat size);
    void setLineWidth(GLfloat width);
    // texture related functions:
    // create a texture buffer
    /*inline*/ void crtTex(GLuint& texref, int texcount = 1);
    // binds a texture buffer to some bind target
    /*inline*/ void bindTex(GLuint texref, GLenum bindTarget = GL_TEXTURE_2D);
    // loads data into the texture buffer
    /*inline*/ void inputTex(const void* pixelData, int width, int height, 
        GLenum format = GL_RGBA, GLint internalFormat = GL_RGBA, 
        GLenum target = GL_TEXTURE_2D, GLint border = 0,  GLint level = 0, GLenum type = GL_UNSIGNED_BYTE);
    // creates mipmap for the current bindtarget (the texture bound to the bindtarget)
    /*inline*/ void crtMipMap(GLenum target = GL_TEXTURE_2D);
    // sets the texture parameter values for various parameters
    // like GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER, etc.
    // to GL_NEAREST, GL_LINEAR, GL_NEAREST_MIPMAP_NEAREST, etc.
    /*inline*/ void texParams(GLenum pName, GLint pValue, GLenum target = GL_TEXTURE_2D);
    // framebuffer related functions:
    // create a framebuffer
    void crtFrameBuff(GLuint& ref, int buffcount = 1);
    // bind a framebuffer
    void bindFrameBuff(GLuint ref, GLenum target = GL_FRAMEBUFFER);
    // attach a texture to the framebuffer
    void attachTex(GLuint texref, GLenum attachment = GL_COLOR_ATTACHMENT0, GLenum target = GL_FRAMEBUFFER, GLuint level = 0);
    // checks correct configuration of renderbuffers
    int checkFrameBuff(GLenum target = GL_FRAMEBUFFER);
    //  renderbuffer related functions:
    // creates a renderbuffer
    void crtRenderBuff(GLuint& ref, int buffcount = 1);
    // binds a renderbuffer
    void bindRenderBuff(GLuint ref, GLenum target = GL_RENDERBUFFER);
    // stores data in a renderbuffer
    void inputRenderBuff(int width, int height, GLenum format = GL_DEPTH_COMPONENT, GLenum target = GL_RENDERBUFFER);
    // attaches a renderbuffer to the framebuffer
    void attachRen(GLuint renBuffRef, GLenum attachment = GL_DEPTH_ATTACHMENT, 
    GLenum frameBuffTarget = GL_FRAMEBUFFER, GLenum renBuffTarget = GL_RENDERBUFFER);
    
    /*
    *
    * 
    * 
    * 
    * 
    */
    class WINDOW
    {
        SDL_Window* window;
        std::string title;
        int x, y, w, h,
        majorversion, 
        minorversion,
        profile;
        Uint32 flag;
        float col[4];
        SDL_GLContext context;
        public:
        SDL_Window* getwin() const;
        ~WINDOW();
        void setVersion();
        void addversion(std::string& str);
        WINDOW();
        WINDOW(const char* title_);
        WINDOW(const char* title_, int major, int minor, int prof);
        WINDOW(const char* title_, Uint32 flag_);
        WINDOW(const char* title_, int w_, int h_);
        WINDOW(const char* title_, int x_, int y_, int w_, int h_, Uint32 flag_);
        int getx() const;
        int gety() const;
        int getw() const;
        int geth() const;
        const std::string& gettitle();
        void setRGB(const SDL_Color& col);
        void setRGB(Uint8 r = 0, Uint8 g = 0, Uint8 b = 0, Uint8 a = 0);
        void setCol(float r = 0.0, float g = 0.0, float b = 0.0, float a = 0.0);
        static int INIT();
        void setwin(const char* title_ = NULL, int x_ = SDL_WINDOWPOS_CENTERED, 
            int y_ = SDL_WINDOWPOS_CENTERED, int w_ = 640, int h_ = 480, Uint32 flag_ = SDL_WINDOW_SHOWN);
        int crt();
        SDL_Window* crtwin();
        void setdim(int w_ = 640, int h_ = 480);
        void setpos(int x_ = SDL_WINDOWPOS_CENTERED, int y_ = SDL_WINDOWPOS_CENTERED);
        void setflag(Uint32 flag_ = SDL_WINDOW_SHOWN);
        /*inline*/ void clrDepth();
        void clr(GLenum buffer = GL_COLOR_BUFFER_BIT);
    };
}