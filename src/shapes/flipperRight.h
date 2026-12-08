//
// Created by ethan on 12/8/2026.
//

#ifndef FINAL_PROJECT_FLIPPERRIGHT_H
#define FINAL_PROJECT_FLIPPERRIGHT_H

#include "circle.h"
#include "rect.h"
#include "shape.h"
#include "FlipperBodyRight.h"
#include "../shader/shader.h"
#include <memory>
using std::make_unique, std::unique_ptr;

class FlipperRight {
private:
    // Each flipper contains two circles and a quadrilateral "body"
    // Store the shapes in a vector and use polymorphism
    // to draw
    vector<unique_ptr<Shape>> shapes;

public:
    // Constructors
    FlipperRight();
    FlipperRight(Shader& shader, vec2 pos);

    // Draw the Flipper
    void setUniformsAndDraw() const;

    // This will allow us to rotate the flippers
    void rotateWithinBounds(int delta, const unsigned int width);

    // Return true if ball overlaps with the flipper
    // and false otherwise
    bool isOverlapping(const Shape& c) const;
};



#endif //FINAL_PROJECT_FLIPPERRIGHT_H
