#pragma once
#include "WorldObject.h"
class MetalObject : public WorldObject {
public:
    MetalObject(const glm::vec3& pos);
    void draw() override;
    void update(float dt) override;
private:
    glm::vec3 position;
};
