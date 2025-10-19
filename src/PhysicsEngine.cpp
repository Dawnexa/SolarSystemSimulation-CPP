#include "PhysicsEngine.hpp"
#include "Body.hpp"
#include <cmath>
#include <iostream>
#include <vector>
using namespace std;

const double G = 6.6743e-11; // Gravitational constant


vector<vector<vector<double>>> PhysicsEngine::computeGravitationalForce(vector<Body>& bodies){

    vector<vector<vector<double>>> forces(bodies.size(), vector<vector<double>>(bodies.size(), vector<double>(2, 0.0))); // Create a 2D vector to store forces

    for (size_t i = 0; i < bodies.size(); i++){
        for (size_t j = i + 1; j < bodies.size(); j++){
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            if (distance == 0) continue; // Avoid naN

            double forceMagnitude = G * (bodies[i].mass * bodies[j].mass) / (distance * distance);
            double fx = forceMagnitude * (dx / distance); // get the vector components
            double fy = forceMagnitude * (dy / distance);
            forces[i][j][0] = fx;
            forces[j][i][0] = -fx; // Equal and opposite force
            forces[i][j][1] = fy;
            forces[j][i][1] = -fy;
        }
    }

    return forces;
}


void PhysicsEngine::updateBodies(vector<Body>& bodies, float dt){
    cout << "dt: " << dt << endl;
    vector<vector<vector<double>>> forces = PhysicsEngine::computeGravitationalForce(bodies);

    for (size_t i = 0; i < bodies.size(); i++){
        double totalFx = 0.0;
        double totalFy = 0.0;
        for (size_t j = 0; j < bodies.size(); j++){
            if (i != j){
                totalFx += forces[i][j][0];
                totalFy += forces[i][j][1];
            }
        }
        bodies[i].vx += totalFx / bodies[i].mass * dt;
        bodies[i].vy += totalFy / bodies[i].mass * dt;
    }

    for (size_t i = 0; i < bodies.size(); i++){
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        cout << "Body " << i << " - x: " << bodies[i].x << " y: " << bodies[i].y << " vx: " << bodies[i].vx << " vy: " << bodies[i].vy << endl;
    }
}