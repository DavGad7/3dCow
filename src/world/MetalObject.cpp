#include "MetalObject.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
// ...existing code...
MetalObject::MetalObject(const glm::vec3& pos) : position(pos) {}
void MetalObject::draw() {
    // Cartoonish metallic object: shiny, exaggerated shapes, bright highlights
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    // Draw base (large cylinder, shiny silver)
    // Add oversized bolts, glowing parts
    // Exaggerate proportions for fun effect
    glPopMatrix();
}
void MetalObject::update(float dt) {
    // Optional: animate object
}
