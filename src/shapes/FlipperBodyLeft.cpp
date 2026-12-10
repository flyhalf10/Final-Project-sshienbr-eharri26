//
// Created by Seth Shienbrood on 12/3/26.
//

#include "rect.h"
#include "FlipperBodyLeft.h"

FlipperBodyLeft::FlipperBodyLeft(Shader & shader, vec2 pos, vec2 size, struct color color)
    : Shape(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

FlipperBodyLeft::FlipperBodyLeft(Rect const& other) : Shape(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

FlipperBodyLeft::~FlipperBodyLeft() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void FlipperBodyLeft::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void FlipperBodyLeft::initVectors() {
    this->vertices.insert(vertices.end(), {
        -0.5f, 0.8f,   // Top left
        0.5f, 0.5f,   // Top right
        -0.5f, -0.5f,  // Bottom left
        0.5f, -0.8f   // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}
// Overridden Getters from Shape
float FlipperBodyLeft::getLeft() const        { return pos.x - (size.x / 2); }
float FlipperBodyLeft::getRight() const       { return pos.x + (size.x / 2); }
float FlipperBodyLeft::getTop() const         { return pos.y + (size.y / 2); }
float FlipperBodyLeft::getBottom() const      { return pos.y - (size.y / 2); }

bool FlipperBodyLeft::isOverlapping(const Shape &other) const {
    if (other.getRight() < this->getLeft() ||
        other.getBottom() > this->getTop() ||
        other.getLeft() > this->getRight() ||
        other.getTop() < this->getBottom()) {
        return false;
    }
    return true;
}


