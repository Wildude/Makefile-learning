#pragma once
#include <Material.hpp>
class Effect : public Material{
    public:
    Effect(const char* effectpath = "../shaders/fragment/Effect.frag");
};
class TintEffect : public Effect{
    public:
    TintEffect(const vflt& tintColor);
};
class InvertEffect : public Effect {
    public:
    InvertEffect();
};
class BrightFilterEffect : public Effect{
    public:
    BrightFilterEffect(float threshold);
};
class HorizontalBlurEffect : public Effect{
    public:
    HorizontalBlurEffect(const vflt& texSize, int blurRadius);
};
class VerticalBlurEffect : public Effect{
    public:
    VerticalBlurEffect(const vflt& texSize, int blurRadius);
};