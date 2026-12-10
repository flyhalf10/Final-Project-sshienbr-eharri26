//
// Created by ethan on 12/8/2026.
//

#ifndef FINAL_PROJECT_FLIPPERBODYRIGHT_H
#define FINAL_PROJECT_FLIPPERBODYRIGHT_H

#include "shape.h"
#include "circle.h"
#include "../shader/shader.h"
#include <iostream>

#include "rect.h"
using glm::vec2, glm::vec3;

class FlipperBodyRight : public Shape {
private:
    /// @brief Initializes the vertices and indices of the flipperBody
    void initVectors() override;
public:
    /// @brief Construct a flipperBody object for leftFlipper
    /// @details This constructor will call the InitRenderData function.
    /// @param shader The shader to use
    /// @param pos The position of the flipperBody
    /// @param size The size of the flipperBody
    /// @param color The color of the flipperBody
    FlipperBodyRight(Shader & shader, vec2 pos, vec2 size, struct color color);

    FlipperBodyRight(Rect const& other);

    /// @brief Destroy the FlipperBody object and delete it's VAO and VBO
    ~FlipperBodyRight();

    /// @brief Binds the VAO and calls the virtual draw function
    void draw() const override;

    float getLeft() const override;
    float getRight() const override;
    float getTop() const override;
    float getBottom() const override;

    bool isOverlapping(const Shape& other) const override;
};


#endif //FINAL_PROJECT_FLIPPERBODYRIGHT_H
