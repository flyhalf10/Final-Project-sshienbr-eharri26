//
// Created by ethan on 12/2/2026.
//

#ifndef INC_3D_GRAPHICS_FLIPPER_H
#define INC_3D_GRAPHICS_FLIPPER_H


#include "circle.h"
#include "rect.h"
#include "shape.h"
#include "flipperBody.h"
#include "../shader/shader.h"
#include "flipper_body.h"
#include <memory>
using std::make_unique, std::unique_ptr;

class Flipper {
private:
    // Each flipper contains two circles and a quadrilateral "body"
    // Store the shapes in a vector and use polymorphism
    // to draw
    vector<unique_ptr<Shape>> shapes;

public:
    // Constructors
    Flipper();
    Flipper(Shader& shader, vec2 pos);

    // Draw the cloud
    void setUniformsAndDraw() const;

    // This will allow us to move the clouds left and right
    void moveXWithinBounds(int delta, const unsigned int width);

    // Return true if r overlaps with the flipper
    // and false otherwise
    bool isOverlapping(const Shape& r) const;
};

#endif //RUNNER_CLOUD_H
