#include <TextureMaterial.hpp>
TextureMaterial::TextureMaterial(const Texture& texture): 
Material("../core/OGL/shaders/vertex/TextureMaterial.vert",
"../core/OGL/shaders/fragment/TextureMaterial.frag"){
    addUniform("vec3", "baseColor", vflt({1.0f, 1.0f, 1.0f}));
    addUniform("sampler2D", "tex", vflt({(float)texture.getTexRef(), 1.0f}));
    addUniform("vec2", "repeatUV", vflt({1.0f, 1.0f}));
    addUniform("vec2", "offsetUV", vflt({0.0f, 0.0f}));
    locateUniforms();
    addRenderSetting("cullFace", true);
    addRenderSetting("wireframe", false);
    addRenderSetting("lineWidth", 1);
}