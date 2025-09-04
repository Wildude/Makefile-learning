#pragma once
#include <Texture3D.hpp>
#include <Effect.hpp>
class AdditiveBlendEffect : public Effect{
    public:
    AdditiveBlendEffect(const Texture& blendTexture, 
        float originalStrength, float blendStrength);    
        AdditiveBlendEffect(const Texture* blendTexture, float originalStrength, float blendStrength);
};