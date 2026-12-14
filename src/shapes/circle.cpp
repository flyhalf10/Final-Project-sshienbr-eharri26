#include "circle.h"
#include "rect.h"


Circle::~Circle() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Circle::setUniforms() const {
    Shape::setUniforms(); // Sets model and shapeColor uniforms
    shader.setFloat("radius", radius);
    shader.setVector2f("center", pos.x, pos.y);
}

void Circle::draw() const {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, segments + 2); // +2 for center and last vertex
    glBindVertexArray(0);
}

void Circle::initVectors() {
    // Center of circle
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    for (int i = 0; i <= segments; ++i) {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        vertices.push_back(radius * cosf(theta)); // x = r*cos(theta)
        vertices.push_back(radius * sinf(theta)); // y = r*sin(theta)
    }
}

void Circle::setRadius(float radius) {
    this->radius = radius;
    size = vec2(radius * 2, radius * 2);
}

float Circle::getRadius() const { return radius; }

float Circle::getLeft() const   { return pos.x - radius; }
float Circle::getRight() const  { return pos.x + radius; }
float Circle::getTop() const    { return pos.y + radius; }
float Circle::getBottom() const { return pos.y - radius; }

bool Circle::isOverlapping(const Circle &c) const {
    // Check if the distance between the centers of the circles is less than the sum of their radii
    // distance = sqrt((x2 - x1)^2 + (y2 - y1)^2)
    float dist = distance(pos, c.getPos());
    float radiusSum = radius + c.getRadius();
    return dist < radiusSum;
}

bool Circle::isOverlapping(const Shape& other) const {
    if (other.getRight() < this->getLeft() ||
        other.getLeft() > this->getRight() ||
        other.getBottom() < this->getTop() ||
        other.getTop() > this->getBottom()) {
        return false;
    }
    return true;
}


void Circle::bounce(Circle &other) {
    glm::vec2 delta = other.getPos() - this->getPos();
    float distance = glm::length(delta);
    float overlap = this->getRadius() + other.getRadius() - distance;

    if (overlap <= 0.0f || distance == 0.0f) return;

    glm::vec2 n = delta / distance;  // from this toward other

    // Area as mass (pi cancels out)
    float thisMass = this->getRadius() * this->getRadius();
    float otherMass = other.getRadius() * other.getRadius();
    float totalMass = thisMass + otherMass;

    this->setPos(this->getPos() - n * overlap * (otherMass / totalMass));
    other.setPos(other.getPos() + n * overlap * (thisMass / totalMass));

    float approach = glm::dot(this->getVelocity() - other.getVelocity(), n);
    if (approach <= 0.0f) return;  // already separating

    float e = 0.9f;  // bounciness
    glm::vec2 impulse = (1.0f + e) * approach * n;

    this->setVelocity(this->getVelocity() - impulse * (otherMass / totalMass));
    other.setVelocity(other.getVelocity() + impulse * (thisMass / totalMass));
}
