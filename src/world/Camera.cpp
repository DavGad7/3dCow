#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
Camera::Camera() : position(0,2,5), pitch(0), yaw(-90) {}
void Camera::setPosition(const glm::vec3& pos) { position = pos; }
void Camera::setOrientation(float p, float y) { pitch = p; yaw = y; }
void Camera::move(float dx, float dy, float dz) { position += glm::vec3(dx, dy, dz); }
void Camera::update(float dt) {  }
glm::mat4 Camera::getViewMatrix() const {
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    return glm::lookAt(position, position + glm::normalize(front), glm::vec3(0,1,0));
}
