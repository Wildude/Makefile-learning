#pragma once
#include <Material.hpp>
#include <Texture3D.hpp>
class LambertMaterial : public Material{
    public:
    LambertMaterial(Texture* texture = NULL);
    void addBumpData(const Texture& bumpTexture, float bumpStrength);
    void addBumpData(const Texture* bumpTexture, float bumpStrength);
    void enableShadow();
};
