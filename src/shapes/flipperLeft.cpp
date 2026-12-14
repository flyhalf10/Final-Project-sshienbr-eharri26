//
// Created by ethan on 12/2/2026.
//

#include "flipperLeft.h"

FlipperLeft::FlipperLeft() {};

FlipperLeft::FlipperLeft(Shader& shader, vec2 pos) {
    shapes.push_back(make_unique<FlipperBodyLeft>(shader, pos, vec2(100, 20), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x - 45, pos.y + 4), vec2(6, 6), vec2(-1, 0), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x + 50, pos.y - 3), vec2(5, 5), vec2(-1, 0), color(1, 1, 1, 1)));
}

void FlipperLeft::setUniformsAndDraw() const {
    for (const unique_ptr<Shape>& s : shapes) {
        s->setUniforms();
        s->draw();
    }
}

void FlipperLeft::rotate(float delta) {
    vec2 pivotPoint(shapes[1]->getPosX(), shapes[1]->getPosY());

    for (auto& s : shapes) {
        s->setPivot(pivotPoint);
        s->setRotation(delta);
        s->setUniforms();
        s->draw();
    }
}

bool FlipperLeft::isOverlapping(const Circle& c) const {
    bool overlap = false;
    for (const unique_ptr<Shape>& s : shapes) {
        if (s->isOverlapping(c)) {
            overlap = true;
        }
    }
    return overlap;
}

vec2 FlipperLeft::getPivot() const {
    return vec2(shapes[1]->getPosX(), shapes[1]->getPosY());
}

vec2 FlipperLeft::getTip() const {
    vec2 rest = vec2(shapes[2]->getPosX(), shapes[2]->getPosY()) - getPivot();
    float a = glm::radians(angle);
    return getPivot() + vec2(rest.x * cos(a) - rest.y * sin(a),
                             rest.x * sin(a) + rest.y * cos(a));
}

float FlipperLeft::getAngularVelocity() const {
    return angularVelocity;
}

void FlipperLeft::update(float target, float dt) {
    if (dt <= 0.0f) return;
    float maxStep = 600.0f * dt;  // flip speed, degrees per second
    float change = glm::clamp(target - angle, -maxStep, maxStep);
    angle += change;
    angularVelocity = glm::radians(change / dt);
    rotate(angle);
}