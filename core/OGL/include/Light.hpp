#pragma once
#include <Object3D.hpp>
enum LightType{
    BASE, 
    AMBIENT,
    DIRECTIONAL, POINT
};
class Light : public Object3D{
    public:
    LightType lightType;
    vflt color, attenuation;
    Light(LightType type = BASE, 
        const vflt& col = vflt({1, 1, 1}),
        const vflt& attn = vflt({1, 0, 0})
    );
};
class AmbientLight : public Light{
    public:
    AmbientLight(const vflt& col);
};
class DirectionalLight : public Light{
    public:
    DirectionalLight(const vflt& col, const vflt& direction);
};
class PointLight : public Light{
    public: 
    PointLight(const vflt& col, 
        const vflt& position, 
        const vflt& atten = vflt({1, 0, 0.1}));
};