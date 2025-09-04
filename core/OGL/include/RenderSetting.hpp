#pragma once
#include <OGL_namespace.hpp>
#include <iostream>
#include <string>
class RenderSetting{
    std::string settingName;
    int settingValue;
    public:
    //
    std::string& getSettingName();
    const std::string& getSettingName() const;
    int getSettingValue() const;
    int& getSettingValue();
    //
    RenderSetting();
    RenderSetting(const std::string& name, int value);

    void applySetting();
};