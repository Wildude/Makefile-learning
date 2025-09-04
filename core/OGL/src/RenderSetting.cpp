#include <RenderSetting.hpp>
std::string& RenderSetting::getSettingName(){
    return settingName;
}
const std::string& RenderSetting::getSettingName() const{
    return settingName;
}
int RenderSetting::getSettingValue() const {
    return settingValue;
}
int& RenderSetting::getSettingValue(){
    return settingValue;
}
//
RenderSetting::RenderSetting(): settingName(""), settingValue(-1) {}
RenderSetting::RenderSetting(const std::string& name, int value): settingName(name), settingValue(value) {}

void RenderSetting::applySetting(){
    if(settingName == "depthTest"){
        if(settingValue) OGL::enable(GL_DEPTH_TEST);
        else OGL::disable(GL_DEPTH_TEST);
    } else if(settingName == "cullFace"){
        if(settingValue) OGL::enable(GL_CULL_FACE);
        else OGL::disable(GL_CULL_FACE);
    } else if(settingName == "blend"){
        if(settingValue) OGL::enable(GL_BLEND);
        else OGL::disable(GL_BLEND);
    } else if(settingName == "lineSmooth"){
        if(settingValue) OGL::enable(GL_LINE_SMOOTH);
        else OGL::disable(GL_LINE_SMOOTH);
    } else if(settingName == "pointSmooth"){
        if(settingValue) OGL::enable(GL_POINT_SMOOTH);
        else OGL::disable(GL_POINT_SMOOTH);
    }
    else if(settingName == "polygonOffsetFill"){
        if(settingValue) OGL::enable(GL_POLYGON_OFFSET_FILL);
        else OGL::disable(GL_POLYGON_OFFSET_FILL);
    } else if(settingName == "scissorTest"){
        if(settingValue) OGL::enable(GL_SCISSOR_TEST);
        else OGL::disable(GL_SCISSOR_TEST);
    } else if(settingName == "sampleAlphaToCoverage"){
        if(settingValue) OGL::enable(GL_SAMPLE_ALPHA_TO_COVERAGE);
        else OGL::disable(GL_SAMPLE_ALPHA_TO_COVERAGE);
    }
    else if(settingName == "sampleCoverage"){
        if(settingValue) OGL::enable(GL_SAMPLE_COVERAGE);
        else OGL::disable(GL_SAMPLE_COVERAGE);
    } else if(settingName == "lineWidth"){
        glLineWidth(static_cast<float>(settingValue));
    } else if(settingName == "pointSize"){
        glPointSize(static_cast<float>(settingValue));
    }
    else if(settingName == "blendFunc"){
        if(settingValue == 1) {
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        } else if(settingValue == 2) {
            glBlendFunc(GL_ONE, GL_ONE);
        } else if(settingValue == 3) {
            glBlendFunc(GL_ZERO, GL_ONE_MINUS_SRC_COLOR);
        } else {
            std::cerr << "ERROR: Unsupported blend function value: " << settingValue << std::endl;
        }
    }
    else if(settingName == "cullFaceMode"){
        if(settingValue == 1) {
            glCullFace(GL_FRONT);
        } else if(settingValue == 2) {
            glCullFace(GL_BACK);
        } else if(settingValue == 3) {
            glCullFace(GL_FRONT_AND_BACK);
        } else {
            std::cerr << "ERROR: Unsupported cull face mode value: " << settingValue << std::endl;
        }
    }
    else if(settingName == "polygonOffsetFactor"){
        glPolygonOffset(static_cast<float>(settingValue), 0.0f);
    } else if(settingName == "polygonOffsetUnits"){
        glPolygonOffset(0.0f, static_cast<float>(settingValue));
    } else if(settingName == "scissorBox"){
        // Assuming settingValue is a packed value for x, y, width, height
        int x = (settingValue >> 24) & 0xFF;
        int y = (settingValue >> 16) & 0xFF;
        int width = (settingValue >> 8) & 0xFF;
        int height = settingValue & 0xFF;
        glScissor(x, y, width, height);
    } else if(settingName == "wireframe"){
        if(settingValue)glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
    else {
        std::cerr << "ERROR: Unsupported render setting: " << settingName << std::endl;
    }
}