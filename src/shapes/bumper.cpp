//
// Created by Seth Shienbrood on 12/14/26.
//

#include "bumper.h"
#include "rect.h"

Bumper::Bumper(Shader & shader, vec2 pos, vec2 size, struct color color)
    : Shape(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Bumper::Bumper(Rect const& other) : Shape(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Bumper::~Bumper() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Bumper::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Bumper::initVectors() {
    this->vertices.insert(vertices.end(), {
        -0.5f, 0.5f,   // Top left
        0.5f, -0.3f,   // Top right
        -0.5f, -0.5f,  // Bottom left
        0.5f, -0.5f   // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}
// Overridden Getters from Shape
float Bumper::getLeft() const        { return pos.x - (size.x / 2); }
float Bumper::getRight() const       { return pos.x + (size.x / 2); }
float Bumper::getTop() const         { return pos.y + (size.y / 2); }
float Bumper::getBottom() const      { return pos.y - (size.y / 2); }

bool Bumper::isOverlapping(const Shape &other) const {
    if (other.getRight() < this->getLeft() ||
        other.getBottom() > this->getTop() ||
        other.getLeft() > this->getRight() ||
        other.getTop() < this->getBottom()) {
        return false;
        }
    return true;
}



