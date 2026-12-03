//
// Created by Seth Shienbrood on 12/3/26.
//

#ifndef FINAL_PROJECT_FLIPPER_BODY_H
#define FINAL_PROJECT_FLIPPER_BODY_H


#include "shape.h"
#include "circle.h"
#include "../shader/shader.h"
#include <iostream>
using glm::vec2, glm::vec3;


class FlipperBody : public Shape {
private:
    /// @brief Initializes the vertices and indices of the square
    void initVectors() override;
public:
    /// @brief Construct a new Square object
    /// @details This constructor will call the InitRenderData function.
    /// @param shader The shader to use
    /// @param pos The position of the square
    /// @param size The size of the square
    /// @param color The color of the square
    FlipperBody(Shader & shader, vec2 pos, vec2 size, struct color color);

    FlipperBody(Rect const& other);

    /// @brief Destroy the Square object and delete it's VAO and VBO
    ~FlipperBody();

    /// @brief Binds the VAO and calls the virtual draw function
    void draw() const override;

    float getLeft() const override;
    float getRight() const override;
    float getTop() const override;
    float getBottom() const override;

    static bool isOverlapping(const FlipperBody& r1, const FlipperBody& r2);
    bool isOverlapping(const FlipperBody& other) const;
    bool isOverlapping(const FlipperBody& other) const override;
};


#endif //FINAL_PROJECT_FLIPPER_BODY_H
