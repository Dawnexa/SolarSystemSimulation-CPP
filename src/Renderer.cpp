#include "glad.h"
#include "Renderer.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

const float pi = 3.14159265358979323846f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);

void Renderer::init(int width, int height, const char* title){
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return;
    }

    glViewport(0, 0, width, height);
    
    // Simple orthographic projection for now
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float distance = 2.279e11 * 1.5; // Slightly larger than mars orbit
    glOrtho(-distance, distance, -distance, distance, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // register callback function (for resizing window)
    
    // force initial viewport setup
    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    framebuffer_size_callback(window, fbWidth, fbHeight);
};

void Renderer::drawCircle(float radius, float xPos, float yPos, float colorR=0.0f, float colorG=0.5f, float colorB=0.0f){
    float R = radius;
    float X = xPos;
    float Y = yPos;
    int numVertices = 100; // more for smoother circle
    float t = 0;
    glColor3f(colorR, colorG, colorB);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(X, Y, 0.0f); // Center
    for (int i = 0; i <= numVertices; i++){
        float x_pos = X + R * cos(t);
        float y_pos = Y + R * sin(t);
        glVertex3f(x_pos, y_pos, 0.0f);
        t += 2.0f * pi / numVertices;
    }
    glEnd(); // End of triangle fan
}

void Renderer::render(const std::vector<Body>& bodies){

    for (const auto& body : bodies){
        drawCircle(bodies[0].radius, bodies[0].x, bodies[0].y, bodies[0].colourR, bodies[0].colourG, bodies[0].colourB);
        drawCircle(bodies[1].radius, bodies[1].x, bodies[1].y, bodies[1].colourR, bodies[1].colourG, bodies[1].colourB);
        drawCircle(bodies[2].radius, bodies[2].x, bodies[2].y, bodies[2].colourR, bodies[2].colourG, bodies[2].colourB);
        drawCircle(bodies[3].radius, bodies[3].x, bodies[3].y, bodies[3].colourR, bodies[3].colourG, bodies[3].colourB);
        drawCircle(bodies[4].radius, bodies[4].x, bodies[4].y, bodies[4].colourR, bodies[4].colourG, bodies[4].colourB);
    }
    glFlush();
}

void Renderer::cleanup(){
    glfwTerminate();
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    glViewport(0, 0, width, height);
}