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

void FlipperLeft::rotateWithinBounds(int delta, const unsigned int width) {
    for (const unique_ptr<Shape> &s: shapes) {
        s->moveX(delta);
        if (s->getPosX() < -20) {
            s->setPosX(width + 20);
        }
    }
}

bool FlipperLeft::isOverlapping(const Shape& c) const {
    bool overlap = false;
    for (const unique_ptr<Shape>& s : shapes) {
        if (s->isOverlapping(c)) {
            overlap = true;
        }
    }
    return overlap;
}

