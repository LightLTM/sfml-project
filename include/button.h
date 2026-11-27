#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    Button(float width,  float height) : width_(width), height_(height) {}
private:
    float width_;
    float height_;
};