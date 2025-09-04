#pragma once
#include <Renderer3D.hpp>
#include <rectangleGeometry.hpp>
//
class PostProcessor{
    std::vector<Mesh> rectMeshs;
    std::vector<Material> effects;
    public:
    Renderer* renderer;
    std::vector<Scene> sceneList;
    std::vector<Camera*> cameraList;
    std::vector<RenderTarget*> renderTargetList;
    RenderTarget* finalRenderTarget;
    // reusable elements for added effects
    Camera orthoCamera;
    GeoRect rectGeo;
    //
    //
    PostProcessor(Renderer& rend, const Scene& scene, 
        Camera& camera, RenderTarget* finalRender);
    void addEffect(const Material& effect);
    void render();
};