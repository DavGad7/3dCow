#include "Tree.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
Tree::Tree(const glm::vec3& pos) : position(pos) {}
void Tree::draw() {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);

    glPopMatrix();
}
void Tree::update(float dt) {
}
