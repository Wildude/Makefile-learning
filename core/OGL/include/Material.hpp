#pragma once
#include <Uniforms.hpp>
#include <RenderSetting.hpp>
#include <MatrixFunctions.hpp>
#include <unordered_map>
namespace Matf = MatrixFunctions;
class Material{
    protected:
    // stores program reference
    GLuint programRef;
    // drawstyle of the renderer
    int drawStyle;
    // stores uniform objects
    std::unordered_map<std::string, UniformMat> uniforms;
    // store OpenGL render settings
    std::unordered_map<std::string, RenderSetting> renderSettings;
    public:
    //
    bool checkUniforms(const std::string& key);
    UniformMat& getUniforms(const std::string& key);
    const UniformMat& getUniforms(const std::string& key) const;
    std::unordered_map<std::string, UniformMat>& getUniforms();
    std::unordered_map<std::string, RenderSetting>& getRenderSettings();
    const RenderSetting& getRenderSettings(const std::string& key) const;
    RenderSetting& getRenderSettings(const std::string& key);
    //
    GLuint getProgramRef() const;
    int getDrawStyle() const;
    Material();
    //
    Material(const Material&);
    Material(const char* vertexShaderFile, const char* fragmentShaderFile);
    void addUniform(const std::string& type, const std::string& variableName, const MatrixfND& mat);
    void addRenderSetting(const std::string& name, int value);
    void locateUniforms();
};
class DepthMaterial : public Material{
    public:
    DepthMaterial();
};