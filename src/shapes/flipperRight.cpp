//
// Created by ethan on 12/8/2026.
//

#include "flipperRight.h"
#include "flipperBodyRight.h"

FlipperRight::FlipperRight() {};

FlipperRight::FlipperRight(Shader& shader, vec2 pos) {
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x - 10, pos.y + 5), vec2(100, 100), vec2(-1, 0), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<Circle>(shader, vec2(pos.x + 10, pos.y + 5), vec2(1, 1), vec2(-1, 0), color(1, 1, 1, 1)));
    shapes.push_back(make_unique<FlipperBodyRight>(shader, pos, vec2(15, 15), color(1, 1, 1, 1)));
}

void FlipperRight::setUniformsAndDraw() const {
    for (const unique_ptr<Shape>& s : shapes) {
        s->setUniforms();
        s->draw();
    }
}

void FlipperRight::rotateWithinBounds(int delta, const unsigned int width) {
    for (const unique_ptr<Shape> &s: shapes) {
        s->moveX(delta);
        if (s->getPosX() < -20) {
            s->setPosX(width + 20);
        }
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