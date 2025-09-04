#include <Effect.hpp>
Effect::Effect(const char* effectpath ): Material(
    "../core/OGL/shaders/vertex/Effect.vert",
    effectpath
) {
    // the actual texture reference is not 0;
    // set from rendertarget by postprocessor class
    addUniform("sampler2D", "tex", vflt{0, 1});
    //uniforms.erase("modelMatrix");
    //uniforms.erase("viewMatrix");
    //uniforms.erase("projectionMatrix")
    locateUniforms();
}
TintEffect::TintEffect(const vflt& tintColor): Effect("../core/OGL/shaders/fragment/TintEffect.frag"){
    addUniform("vec3", "tintColor", tintColor);
    locateUniforms();
}
InvertEffect::InvertEffect(): Effect("../core/OGL/shaders/fragment/InvertEffect.frag"){}
BrightFilterEffect::BrightFilterEffect(float threshold): Effect("../core/OGL/shaders/fragment/BrightFilterEffect.frag") {
    addUniform("float", "threshold", vflt{threshold, 0});
    locateUniforms();
}
HorizontalBlurEffect::HorizontalBlurEffect(const vflt& texSize, int blurRadius): Effect("../core/OGL/shaders/fragment/HorizontalBlurEffect.frag"){
    addUniform("vec2", "textureSize", texSize);
    addUniform("int", "blurRadius", blurRadius);
    locateUniforms();
}
VerticalBlurEffect::VerticalBlurEffect(const vflt& texSize, int blurRadius): Effect("../core/OGL/shaders/fragment/VerticalBlurEffect.frag"){
    addUniform("vec2", "textureSize", texSize);
    addUniform("int", "blurRadius", blurRadius);
    locateUniforms();
}