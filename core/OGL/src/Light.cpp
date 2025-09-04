#include <Light.hpp>
Light::Light(LightType type , 
    const vflt& col ,
    const vflt& attn 
): Object3D(OBJ_LIGHT), lightType(type), color(col), attenuation(attn){}
//
AmbientLight::AmbientLight(const vflt& col): Light(AMBIENT, col){}
//
DirectionalLight::DirectionalLight(const vflt& col, const vflt& direction): Light(DIRECTIONAL, col) {
    setDirection(direction);
}
PointLight::PointLight(const vflt& col, 
    const vflt& position, 
    const vflt& atten): Light(POINT, col, atten){
    setLocalPosition(position);
}