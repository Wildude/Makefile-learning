#pragma once
#include <inputManager.hpp>
#include <unordered_map>
#include <Object3D.hpp>
class MovementRig : public Object3D{
    Object3D lookAttachment;
    float deltaUnits;
    float deltaDegrees;
    std::unordered_map<std::string, SDL_Scancode> keyMap;
    public:
    //
    float getDeltaUnits() const;
    float getDeltaDegrees() const;
    Object3D& getLookAttachment();
    const Object3D& getLookAttachment() const;
    SDL_Scancode& getKeyMap(const std::string& key);
    SDL_Scancode getKeyMap(const std::string& key) const;
    std::unordered_map<std::string, SDL_Scancode>& getKeyMap();
    //
    MovementRig(float units = 1, float degrees = 60);
    void attach(Object3D* obj);
    void attach(Object3D& obj);
    // takes input 
    void update(InputManager& input, float deltaTime);
};