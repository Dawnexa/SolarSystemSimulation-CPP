#include "Body.hpp"
#include "PhysicsEngine.hpp"
#include "Renderer.hpp"
#include <cmath>
#include <vector>

using namespace std;

const double G = 6.6743e-11; // Gravitational constant

int main(){
    Renderer renderer;
    renderer.init(800, 600, "Solar System Simulation");

    Body sun = {  0.0,           0.0,      0.0,      0.0,      1.989e30, 696340000.0f * 50.0f, 1.0f, 1.0f, 0.0f }; // Sun
    Body mercury = {  5.79e10,       0.0,      0.0,      0.0,   3.301e23, 2439700.0f * 2000.0f, 0.5f, 0.5f, 0.5f }; // Mercury
    Body venus = {  1.082e11,      0.0,      0.0,      0.0,   4.867e24, 6051800.0f * 1500.0f, 1.0f, 0.5f, 0.0f}; // Venus
    Body earth = {  1.496e11,      0.0,      0.0,      0.0,   5.972e24, 6371000.0f * 1500.0f, 0.0f, 0.0f, 1.0f }; // Earth
    Body mars = {  2.279e11,      0.0,      0.0,      0.0,   6.39e23, 3389500.0f * 1500.0f, 1.0f, 0.0f, 0.0f }; // Mars

    float mercury_velocity = sqrt(G * sun.mass / mercury.x);
    float venus_velocity = sqrt(G * sun.mass / venus.x);
    float earth_velocity = sqrt(G * sun.mass / earth.x);
    float mars_velocity = sqrt(G * sun.mass / mars.x);

    mercury.vy = mercury_velocity;
    venus.vy = venus_velocity;
    earth.vy = earth_velocity;
    mars.vy = mars_velocity;

    std::vector<Body> bodies = { sun, mercury, venus, earth, mars };

    while (!glfwWindowShouldClose(renderer.window)) {
        glClearColor(0.02f, 0.02f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        float dt = 3600.0f;
        PhysicsEngine::updateBodies(bodies, dt);

        renderer.render(bodies);

        glfwSwapBuffers(renderer.window);
        glfwPollEvents();
    }

    renderer.cleanup();
    return 0;
}