#include "ofApp.h"

void ofApp::setup() {
    ofSetFrameRate(60);
    ofBackground(10);
    ofEnableDepthTest();

    sphereCenter = ofVec3f(512, 400, 0);
    sphereRadius = 100;

    // 1. Woda – z góry na kulę
    {
        Emitter water;
        water.position      = sphereCenter + ofVec3f(0, 300, 0);   // nad kulą
        water.startColor    = ofColor(80, 150, 255);
        water.endColor      = ofColor(80, 150, 255, 0);
        water.minSpeed      = 200;
        water.maxSpeed      = 350;
        water.maxParticles  = 1200;
        water.particleLife  = 7.0f;
        water.emitRate      = 200;
        water.setSpread(10.0f);    // wąski stożek

        ofVec3f toSphere = sphereCenter - water.position;
        water.setDirection(toSphere);

        emitters.push_back(water);
    }

    // 2. Dym – będzie tworzony przez ogień
    {
        Emitter smoke;
        smoke.position      = sphereCenter + ofVec3f(0, -100, 0);
        smoke.startColor    = ofColor(200, 200, 200, 160);
        smoke.endColor      = ofColor(80, 80, 80, 0);
        smoke.minSpeed      = 30;
        smoke.maxSpeed      = 80;
        smoke.particleLife  = 5.0f;
        smoke.maxParticles  = 600;
        smoke.emitRate      = 0;               // nie emituje sam z siebie
        smoke.setSpread(20.0f);                // szeroki dym
        smoke.setDirection(ofVec3f(0, 1, 0));  // w górę

        emitters.push_back(smoke);
    }

    // 3. Ogień – pod kulą
    {
        Emitter fire;
        fire.position      = sphereCenter + ofVec3f(0, -250, 0);
        fire.startColor    = ofColor(255, 120, 0);
        fire.endColor      = ofColor(255, 200, 0, 0);
        fire.minSpeed      = 120;
        fire.maxSpeed      = 250;
        fire.particleLife  = 2.0f;
        fire.maxParticles  = 900;
        fire.emitRate      = 150;
        fire.setSpread(15.0f);
        fire.setDirection(ofVec3f(0, 1, 0)); // płomień w górę

        emitters.push_back(fire);
    }

    // konfiguracja ogień -> dym
    // indeksy: 0 - woda, 1 - dym, 2 - ogień
    emitters[2].isFire       = true;
    emitters[2].smokeEmitter = &emitters[1];

    windForce   = ofVec3f(0, 0, 0);
    showSphere  = true;
    showTrails  = false;
    drawMode    = 0;

    cameraCenter = sphereCenter;
    rotationX = 30;
    rotationY = 45;
    distance  = 1200;
}

void ofApp::update() {
    float dt = ofGetLastFrameTime();

    for (auto& emitter : emitters) {
        emitter.externalForce.x = windForce.x;
        emitter.externalForce.y = windForce.y;
        emitter.externalForce.z = windForce.z;

        emitter.update(dt);

        for (auto& particle : emitter.particles) {
            if (particle.collidesWithSphere(sphereCenter, sphereRadius)) {
                particle.bounceFromSphere(sphereCenter, sphereRadius, 0.85f);
            }
        }
    }
}

void ofApp::draw() {
    ofEnableDepthTest();
    ofBackground(15, 15, 20);

    float radX = ofDegToRad(rotationX);
    float radY = ofDegToRad(rotationY);

    float x = cameraCenter.x + distance * cos(radY) * cos(radX);
    float y = cameraCenter.y + distance * sin(radX);
    float z = cameraCenter.z + distance * sin(radY) * cos(radX);

    ofCamera cam;
    cam.setPosition(x, y, z);
    cam.lookAt(cameraCenter);
    cam.setFov(45);
    cam.begin();

    if (showSphere) {
        ofPushStyle();
        ofSetColor(100, 150, 200, 80);
        ofDrawSphere(sphereCenter, sphereRadius);
        ofSetColor(150, 200, 255);
        ofNoFill();
        ofSetLineWidth(2);
        ofDrawSphere(sphereCenter, sphereRadius);
        ofPopStyle();
    }

    for (const auto& emitter : emitters) {
        if (drawMode == 0) {
            emitter.draw();
        } else {
            ofPushStyle();
            for (const auto& p : emitter.particles) {
                ofSetColor(p.color);
                ofDrawSphere(p.position, p.size);
            }
            ofPopStyle();
        }

        if (showTrails) {
            emitter.drawTrails();
        }
    }

    cam.end();
    ofDisableDepthTest();

    ofSetColor(255);
    std::size_t totalParticles = 0;
    for (const auto& e : emitters) {
        totalParticles += e.particles.size();
    }

    ofDrawBitmapString("Particles: " + ofToString(totalParticles), 20, 20);
    ofDrawBitmapString("FPS: " + ofToString((int)ofGetFrameRate()), 20, 40);
    ofDrawBitmapString("=== STEROWANIE ===", 20, 70);
    ofDrawBitmapString("DRAG: Obracaj 3D view", 20, 90);
    ofDrawBitmapString("W/S: Wiatr X | A/D: Wiatr Z | Q/E: Wiatr Y", 20, 110);
    ofDrawBitmapString("SPACE: Toggle Sphere | T: Trails | M: Mode", 20, 130);
    ofDrawBitmapString("1/2/3: Kierunek emiterów", 20, 150);
    ofDrawBitmapString("Rotation: X=" + ofToString((int)rotationX) +
                       " Y=" + ofToString((int)rotationY) +
                       " Dist=" + ofToString((int)distance), 20, 170);
}

void ofApp::keyPressed(int key) {
    if (key == 'w') windForce.x += 800;
    if (key == 's') windForce.x -= 800;
    if (key == 'a') windForce.z -= 800;
    if (key == 'd') windForce.z += 800;
    if (key == 'q') windForce.y += 800;
    if (key == 'e') windForce.y -= 800;

    if (key == ' ') showSphere = !showSphere;
    if (key == 't') showTrails = !showTrails;
    if (key == 'm') drawMode = (drawMode + 1) % 2;

    if (key == 'r') {
        for (auto& e : emitters) {
            e.particles.clear();
        }
    }

    if (key == '1') {
        for (auto& e : emitters) e.setDirection(ofVec3f(0, -1, 0));
    }
    if (key == '2') {
        for (auto& e : emitters) e.setDirection(ofVec3f(0, 1, 0));
    }
    if (key == '3') {
        for (auto& e : emitters) {
            ofVec3f toSphere = sphereCenter - e.position;
            e.setDirection(toSphere);
        }
    }
}

void ofApp::mouseMoved(int x, int y) {
    lastMouseX = x;
    lastMouseY = y;
}

void ofApp::mousePressed(int x, int y, int button) {
    isDragging = true;
    lastMouseX = x;
    lastMouseY = y;
}

void ofApp::mouseDragged(int x, int y, int button) {
    if (!isDragging) return;

    int deltaX = x - lastMouseX;
    int deltaY = y - lastMouseY;

    rotationY += deltaX * mouseSensitivity;
    rotationX -= deltaY * mouseSensitivity;

    rotationX = ofClamp(rotationX, -89, 89);

    if (rotationY > 360) rotationY -= 360;
    if (rotationY < 0)   rotationY += 360;

    lastMouseX = x;
    lastMouseY = y;
}

void ofApp::mouseReleased(int x, int y, int button) {
    isDragging = false;
}

void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY) {
    distance -= scrollY * 50;
    distance = ofClamp(distance, 300, 3000);
}
