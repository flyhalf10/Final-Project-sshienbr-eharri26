//
// Created by ethan on 12/8/2026.
//

#include "flipperRight.h"
#include "flipperBodyRight.h"

FlipperRight::FlipperRight() {};

FlipperRight::FlipperRight(Shader& shader, vec2 pos) {
    shapes.push_back(make_unique<FlipperBodyRight>(shader, pos, vec2(100, 20), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x - 50, pos.y - 3), vec2(5, 5), vec2(-1, 0), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x + 45, pos.y + 4), vec2(6, 6), vec2(-1, 0), color(1, 1, 1, 1)));
}

void FlipperRight::setUniformsAndDraw() const {
    for (const unique_ptr<Shape>& s : shapes) {
        s->setUniforms();
        s->draw();
    }
}

void FlipperRight::rotate(int delta) {
    vec2 pivotPoint(shapes[2]->getPosX(), shapes[2]->getPosY());

    for (auto& s : shapes) {
        s->setPivot(pivotPoint);
        s->setRotation(delta);
        s->setUniforms();
        s->draw();
    }
}

bool FlipperRight::isOverlapping(const Shape& c) const {
    bool overlap = false;
    for (const unique_ptr<Shape>& s : shapes) {
        if (s->isOverlapping(c)) {
            overlap = true;
        }
    }
    return overlap;
}