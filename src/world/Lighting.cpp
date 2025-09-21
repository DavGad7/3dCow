#include "Lighting.h"
Lighting::Lighting() : ambientIntensity(0.2f), pointLightPos(0,5,0), pointLightIntensity(1.0f) {}
void Lighting::setAmbient(float intensity) { ambientIntensity = intensity; }
void Lighting::setPointLight(const glm::vec3& pos, float intensity) {
    pointLightPos = pos;
    pointLightIntensity = intensity;
}
void Lighting::update(float dt) {  }
float Lighting::getAmbient() const { return ambientIntensity; }
glm::vec3 Lighting::getPointLightPos() const { return pointLightPos; }
float Lighting::getPointLightIntensity() const { return pointLightIntensity; }
