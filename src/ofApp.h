// ofApp.h
#pragma once

#include "ofMain.h"
#include "Emitter.h"
#include <vector>

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void update() override;
    void draw() override;
    void keyPressed(int key) override;
    void mouseMoved(int x, int y) override;
    void mousePressed(int x, int y, int button) override;
    void mouseDragged(int x, int y, int button) override;
    void mouseReleased(int x, int y, int button) override;
    void mouseScrolled(int x, int y, float scrollX, float scrollY) override;  // ← DODAJ

    std::vector<Emitter> emitters;

    ofVec3f windForce;
    ofVec3f sphereCenter;
    float sphereRadius;
    bool showSphere;
    bool showTrails;
    int drawMode;

    // Kamera 3D
    float rotationX = 0;
    float rotationY = 0;
    float distance = 1200;
    ofVec3f cameraCenter;

    // Sterowanie myszą
    int lastMouseX = 0;
    int lastMouseY = 0;
    bool isDragging = false;
    float mouseSensitivity = 0.5f;
};
