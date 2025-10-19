#pragma once
#include "Body.hpp"
#include <vector>

class PhysicsEngine{
    public:
        static std::vector<std::vector<std::vector<double>>> computeGravitationalForce(std::vector<Body>& bodies);
        static void updateBodies(std::vector<Body>& bodies, float dt);
};