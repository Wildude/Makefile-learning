#pragma once
#include <Light.hpp>
#include <Camera.hpp>
#include <RenderTarget.hpp>
#include <Material.hpp> // (for depth material)
class Shadow{
    public:
    DirectionalLight* lightSource;
    // camera used to render scene from perspective of light
    Camera camera;
    // target used during the shadow pass,
    //   contains depth texture
    RenderTarget renderTarget;
    // render only depth data to target texture
    DepthMaterial material;
    // controls darkness of shadow
    float strength;
    // used to avoid visual artifacts
    //   due to rounding/sampling precision issues
    float bias;
    // constructor
    Shadow(
        DirectionalLight& lightSrc, 
        float strgth = 0.5f, 
        const vflt& resolution = vflt{512.0f, 512.0f}, 
        float bias_ = 0.01f
    );
    void setCameraBounds(double left, double right,
    double bottom, double top, double near, double far);
    void updateInternal();
};