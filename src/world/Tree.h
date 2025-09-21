#pragma once
#include <glm/vec3.hpp>

class Tree {
public:
    Tree(const glm::vec3& pos);
    void draw();
    void update(float dt);
private:
    glm::vec3 position;
};
