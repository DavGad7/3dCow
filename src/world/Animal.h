#pragma once
#include "WorldObject.h"
class Animal : public WorldObject {
public:
    Animal(const glm::vec3& pos);
    void draw() override;
    void update(float dt) override;
private:
    glm::vec3 position;
};
