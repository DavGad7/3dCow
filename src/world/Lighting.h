#pragma once
#include <glm/glm.hpp>
class Lighting {
public:
    Lighting();
    void setAmbient(float intensity);
    void setPointLight(const glm::vec3& pos, float intensity);
    void update(float dt);
    float getAmbient() const;
    glm::vec3 getPointLightPos() const;
    float getPointLightIntensity() const;
private:
    float ambientIntensity;
    glm::vec3 pointLightPos;
    float pointLightIntensity;
};
