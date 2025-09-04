#include <flatMaterial.hpp>
FlatMaterial::FlatMaterial(Texture* texture): Material(
    "../core/OGL/shaders/vertex/FlatMaterial.vert",
    "../core/OGL/shaders/fragment/FlatMaterial.frag"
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
    //cout << " Locating uniforms\n";
    locateUniforms();
    addRenderSetting( "cullFace", true );
    addRenderSetting( "wireframe", false );
    addRenderSetting( "lineWidth", 1 );
}