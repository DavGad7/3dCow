#pragma once
#include <glm/glm.hpp>
class Cow {
public:
    Cow();
    void draw();
    void update(float dt);
    void move(float dx, float dz);
    void rotateHead(float pitch, float yaw);
    void wagTail(float amount);
private:
    glm::vec3 position;
    float headPitch, headYaw;
    float tailWag;

};
