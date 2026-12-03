//
// Created by Seth Shienbrood on 12/3/26.
//

#include "rect.h"
#include "FlipperBody.h"

FlipperBody::FlipperBody(Shader & shader, vec2 pos, vec2 size, struct color color)
    : Shape(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

FlipperBody::FlipperBody(Rect const& other) : Shape(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

FlipperBody::~FlipperBody() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void FlipperBody::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void FlipperBody::initVectors() {
    this->vertices.insert(vertices.end(), {
        -0.5f, 0.7f,   // Top left
        0.5f, 0.5f,   // Top right
        -0.5f, -0.7f,  // Bottom left
        0.5f, -0.5f   // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}
// Overridden Getters from Shape
float FlipperBody::getLeft() const        { return pos.x - (size.x / 2); }
float FlipperBody::getRight() const       { return pos.x + (size.x / 2); }
float FlipperBody::getTop() const         { return pos.y + (size.y / 2); }
float FlipperBody::getBottom() const      { return pos.y - (size.y / 2); }

bool FlipperBody::isOverlapping(const Shape &other) const {
    if (other.getRight() < this->getLeft() ||
        other.getBottom() > this->getTop() ||
        other.getLeft() > this->getRight() ||
        other.getTop() < this->getBottom()) {
        return false;
    }
    return true;
}


