#include <LambertMaterial.hpp>
LambertMaterial::LambertMaterial(Texture* texture): Material(
    "../core/OGL/shaders/vertex/LambertMaterial.vert",
    "../core/OGL/shaders/fragment/LambertMaterial.frag"
){
    if(!texture) addUniform("bool", "useTexture", vflt({0, 1}));
    else{
        addUniform("bool", "useTexture", 1);
        addUniform("sampler2D", "tex", vflt({(float)texture->getTexRef(), 1}));
    }
    addUniform( "vec3", "baseColor", vflt({1,1,1}) );
    
    addUniform("Light", "light0", vflt({1,1,1}));
    addUniform("Light", "light1", vflt({1,1,1}));
    addUniform("Light", "light2", vflt({1,1,1}));
    addUniform("Light", "light3", vflt({1,1,1}));
    //addUniform("bool", "useBumpTexture", vflt({0, 1}));
    //
    addUniform("bool", "useShadow", 0);
    //cout << " Locating uniforms\n";
    locateUniforms();
    addRenderSetting( "cullFace", true);
    addRenderSetting( "wireframe", false );
    addRenderSetting( "lineWidth", 1 );
}
void LambertMaterial::addBumpData(const Texture& bumpTexture, float bumpStrength){
    uniforms.at("useBumpTexture").getData() = vflt({1, 0});
    addUniform("sampler2D", "bumpTexture", vflt({(float)bumpTexture.getTexRef(), 2}));
    addUniform("float", "bumpStrength", bumpStrength);
    locateUniforms();
}
void LambertMaterial::addBumpData(const Texture* bumpTexture, float bumpStrength){
    if(!bumpTexture) return;
    uniforms.at("useBumpTexture").getData() = vflt({1, 0});
    addUniform("sampler2D", "bumpTexture", vflt({(float)bumpTexture->getTexRef(), 2}));
    addUniform("float", "bumpStrength", bumpStrength);
    locateUniforms();
}
void LambertMaterial::enableShadow()
{
    uniforms.at("useShadow").getData() = vflt{1, 0};
    addUniform("Shadow", "shadow0", vflt{0, 0});
    locateUniforms();
}
