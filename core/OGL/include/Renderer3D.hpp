#pragma once
#include <RenderTarget.hpp>
#include <Shadow.hpp>
#include <Light.hpp>
#include <Camera.hpp>
#include <Mesh.hpp>
class Renderer{
    bool clrCol, clrDep, shadowsEnabled;
    int windowWidth, windowHeight;
    RenderTarget* target;
    Shadow* shadowObject;
    vflt clearColor;
    public: 
    //
    Shadow* getShadowObject();
    void setShadow(Shadow* shadow);
    void setShadow(Shadow& shadow);
    void enableShadows(DirectionalLight& shadowLight, 
        float strength = 0.5f, 
        const vflt& resolution = {512.0f, 512.0f}, 
        float bias = 0.01f
    );
    /*inline*/ void setTarget(RenderTarget* ntarget = NULL);
    /*inline*/ void setTarget(RenderTarget& ntarget);
    /*inline*/ void setClrCol(bool val);
    /*inline*/ void setClrDep(bool val);
    /*inline*/ void toogleCol();
    /*inline*/ void toogleDep();
    //
    Renderer(int width = 800, int height = 600);
    void setClearColor(float r, float g, float b, float a);
    void render(Scene& scene, Camera& camera);
};