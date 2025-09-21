#include "Animal.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
// ...existing code...
Animal::Animal(const glm::vec3& pos) : position(pos) {}
void Animal::draw() {
    // Cartoonish animal: round body, big eyes, playful colors
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    // Draw body (large sphere, pastel color)
    // Head: big sphere, smiling face
    // Legs: short cylinders
    // Ears/tail: exaggerated shapes
    glPopMatrix();
}
void Animal::update(float dt) {
    // Optional: animate animal
}
