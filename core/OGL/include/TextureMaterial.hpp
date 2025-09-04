#pragma once
#include <Material.hpp>
#include <Texture3D.hpp>
class TextureMaterial : public Material{
    public:
    TextureMaterial(const Texture& texture);
};