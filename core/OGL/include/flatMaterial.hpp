#pragma once
#include <Texture3D.hpp>
#include <Material.hpp>
class FlatMaterial : public Material{
    public:
    FlatMaterial(Texture* texture = NULL);
};