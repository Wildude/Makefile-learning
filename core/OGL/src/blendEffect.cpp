#include <blendEffect.hpp>
AdditiveBlendEffect::AdditiveBlendEffect(const Texture& blendTexture, 
    float originalStrength, float blendStrength): 
    Effect("../core/OGL/shaders/fragment/AdditiveBlendEffect.frag"){
    addUniform("sampler2D", "blendTexture", vflt({(float)blendTexture.getTexRef(), 2.0f}));
    addUniform("float", "originalStrength", originalStrength);
    addUniform("float", "blendStrength", blendStrength);
    locateUniforms();
}
AdditiveBlendEffect::AdditiveBlendEffect(const Texture* blendTexture, 
    float originalStrength, float blendStrength): 
    Effect("../core/OGL/shaders/fragment/AdditiveBlendEffect.frag"){    
    if(blendTexture)addUniform("sampler2D", "blendTexture", vflt({(float)blendTexture->getTexRef(), 2.0f}));
    addUniform("float", "originalStrength", originalStrength);
    addUniform("float", "blendStrength", blendStrength);
    locateUniforms();
}