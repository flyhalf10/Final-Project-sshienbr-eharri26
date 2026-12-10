//
// Created by ethan on 12/2/2026.
//

#ifndef FINAL_PROJECT_FLIPPER_H
#define FINAL_PROJECT_FLIPPER_H

#include "circle.h"
#include "rect.h"
#include "shape.h"
#include "FlipperBodyLeft.h"
#include "../shader/shader.h"
#include <memory>
using std::make_unique, std::unique_ptr;

class FlipperLeft {
private:
    // Each flipper contains two circles and a quadrilateral "body"
    // Store the shapes in a vector and use polymorphism
    // to draw
    vector<unique_ptr<Shape>> shapes;

public:
    // Constructors
    FlipperLeft();
    FlipperLeft(Shader& shader, vec2 pos);

    // Draw the Flipper
    void setUniformsAndDraw() const;

    // This will allow us to rotate the flippers
    void rotate(float delta);

    // Return true if ball overlaps with the flipper
    // and false otherwise
    bool isOverlapping(const Shape& c) const;

    const std::vector<std::unique_ptr<Shape>>& getShapes() const {
        return shapes;
    }

};

#endif FINAL_PROJECT_FLIPPER_H
