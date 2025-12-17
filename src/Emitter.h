#pragma once

#include "ofMain.h"
#include "Particle.h"
#include <vector>
#include <algorithm>

class Emitter {
public:
    std::vector<Particle> particles;

    ofVec3f position;
    ofVec3f emitDirection;   // oś stożka
    float   spreadAngle;     // kat

    bool    isFire = false;          // czy ten emiter to ogień
    Emitter* smokeEmitter = nullptr; // child-emitter na dym

    float emitRate;
    float particleLife;
    ofColor startColor, endColor;
    float minSpeed, maxSpeed;
    int   maxParticles;
    ofVec3f externalForce;
    float emitRateTimer;
    bool  active;

    Emitter()
    : position(0,0,0)
    , emitDirection(0, -1, 0)
    , spreadAngle(20.0f)
    , emitRate(100)
    , particleLife(7.0f)
    , minSpeed(50)
    , maxSpeed(950)
    , maxParticles(2000)
    , externalForce(0, -2000, 0)
    , emitRateTimer(0.0f)
    , active(true)
    {}

    // === API ===
    void setDirection(const ofVec3f& dir) {
        if (dir.lengthSquared() > 0) {
            emitDirection = dir.getNormalized();
        }
    }

    void setSpread(float degrees) {
        spreadAngle = degrees;
    }

    ofVec3f randomConeDir() const {
        ofVec3f axis = emitDirection.length() > 0
                       ? emitDirection.getNormalized()
                       : ofVec3f(0, -1, 0);

        // wybierz dowolny wektor nie-równoległy do axis
        ofVec3f tmp = fabs(axis.x) < 0.9f ? ofVec3f(1,0,0) : ofVec3f(0,1,0);

        // u,v – ortonormalna baza prostopadła do axis
        ofVec3f u = axis.getCrossed(tmp).getNormalized();
        ofVec3f v = axis.getCrossed(u).getNormalized();

        float angleDeg = ofRandom(0, spreadAngle);
        float angleRad = ofDegToRad(angleDeg);
        float phi      = ofRandom(0, TWO_PI);

        return axis * cos(angleRad)
             + u    * sin(angleRad) * cos(phi)
             + v    * sin(angleRad) * sin(phi);
    }

    void emit(int count) {
        for (int i = 0; i < count; ++i) {
            if ((int)particles.size() >= maxParticles) return;

            Particle p;
            p.position = position;

            float speed = ofRandom(minSpeed, maxSpeed);
            ofVec3f dir = randomConeDir();

            p.velocity = dir * speed;

            p.maxLifespan = p.lifespan = particleLife + ofRandom(-0.5f, 0.5f);
            p.color  = startColor.getLerped(endColor, ofRandom(1.0f));
            p.size   = ofRandom(0.5f, 7.5f);
            p.damping = ofRandom(0.99f, 0.99f);

            particles.push_back(p);
        }
    }

    // Emituj 1 cząsteczkę w zadanej pozycji (ogień -> dym)
    void emitOneAt(const ofVec3f& pos) {
        if ((int)particles.size() >= maxParticles) return;

        Particle p;
        p.position = pos;

        float speed = ofRandom(minSpeed, maxSpeed);
        ofVec3f dir = randomConeDir();

        p.velocity = dir * speed;

        p.maxLifespan = p.lifespan = particleLife + ofRandom(-0.5f, 0.5f);
        p.color  = startColor.getLerped(endColor, ofRandom(1.0f));
        p.size   = ofRandom(0.5f, 7.5f);
        p.damping = ofRandom(0.99f, 0.99f);

        particles.push_back(p);
    }

    void update(float dt) {
        if (!active) return;

        // emisja
        emitRateTimer += dt;
        float interval = 1.0f / emitRate;
        while (emitRateTimer >= interval) {

            int emitCount = ofClamp((int)(maxParticles * 0.01f), 1, 15);
            emit(emitCount);
            emitRateTimer -= interval;
        }

        // update cząstek
        for (auto& p : particles) {
            bool wasAlive = !p.isDead;

            p.applyForce(externalForce, dt);
            p.applySphereGravity(ofVec3f(512, 400, 0), 200.0f, 800.0f, dt);

            p.update(dt);

            if (p.position.y > 750) {
                p.bounceFromFloor(750);
            }

            if (p.position.x < 0)      p.velocity.x = -p.velocity.x * 0.8f;
            if (p.position.x > 1024)   p.velocity.x = -p.velocity.x * 0.8f;
            if (p.position.z < -1025)  p.velocity.z = -p.velocity.z * 0.8f;
            if (p.position.z > 1024)   p.velocity.z = -p.velocity.z * 0.8f;

            if (isFire && wasAlive && p.isDead && smokeEmitter) {
                smokeEmitter->emitOneAt(p.position);
            }
        }

        particles.erase(
            std::remove_if(particles.begin(), particles.end(),
                           [](const Particle& p) { return p.isDead; }),
            particles.end()
        );
    }

    void draw() const {
        ofPushStyle();
        for (const auto& p : particles) {
            ofSetColor(p.color);
            ofDrawSphere(p.position, p.size);
        }
        ofPopStyle();
    }

    void drawTrails() const {
        ofPushStyle();
        ofSetLineWidth(1);
        for (const auto& p : particles) {
            ofSetColor(p.color.r, p.color.g, p.color.b, 50);
            ofVec3f prevPos = p.position - p.velocity * 0.05f;
            ofDrawLine(prevPos, p.position);
        }
        ofPopStyle();
    }
};
