#pragma once
#include <glm/glm.hpp>
class Camera {
public:
    Camera();
    void setPosition(const glm::vec3& pos);
    void setOrientation(float pitch, float yaw);
    void move(float dx, float dy, float dz);
    void update(float dt);
    glm::mat4 getViewMatrix() const;
private:
    glm::vec3 position;
    float pitch, yaw;
};
