#pragma once
#include <Material.hpp>
#include <Texture3D.hpp>
class PhongMaterial : public Material{
    public:
    PhongMaterial(Texture* texture = NULL);
    void addBumpData(const Texture& bumpTexture, float bumpStrength);
    void addBumpData(const Texture* bumpTexture, float bumpStrength);
    void enableShadow();
};