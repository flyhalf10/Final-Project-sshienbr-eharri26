//
// Created by ethan on 12/8/2026.
//

#include "flipperBodyRight.h"
#include "rect.h"

flipperBodyRight::flipperBodyRight(Shader & shader, vec2 pos, vec2 size, struct color color)
    : Shape(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

flipperBodyRight::flipperBodyRight(Rect const& other) : Shape(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

flipperBodyRight::~flipperBodyRight() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void flipperBodyRight::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void flipperBodyRight::initVectors() {
    this->vertices.insert(vertices.end(), {
        -0.5f, 0.5f,   // Top left
        0.5f, 0.7f,   // Top right
        -0.5f, -0.5f,  // Bottom left
        0.5f, -0.7f   // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}
// Overridden Getters from Shape
float flipperBodyRight::getLeft() const        { return pos.x - (size.x / 2); }
float flipperBodyRight::getRight() const       { return pos.x + (size.x / 2); }
float flipperBodyRight::getTop() const         { return pos.y + (size.y / 2); }
float flipperBodyRight::getBottom() const      { return pos.y - (size.y / 2); }

bool flipperBodyRight::isOverlapping(const Shape &other) const {
    if (other.getRight() < this->getLeft() ||
        other.getBottom() > this->getTop() ||
        other.getLeft() > this->getRight() ||
        other.getTop() < this->getBottom()) {
        return false;
        }
    return true;
}
