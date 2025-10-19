#pragma once
#include <GLFW/glfw3.h>
#include "Body.hpp"

class Renderer{
public:
    GLFWwindow* window = nullptr;

    void init(int width, int height, const char* title);
    void drawCircle(float radius, float xPos, float yPos,
                    float colorR, float colorG, float colorB);
    void render(const std::vector<Body>& bodies);
    void cleanup();
};