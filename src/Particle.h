// Particle.h
#pragma once

#include "ofMain.h"

class Particle {
public:
    ofVec3f position;
    ofVec3f velocity;
    ofVec3f acceleration;
    float lifespan;
    float maxLifespan;
    float size;
    ofColor color;
    bool isDead;
    float damping;  // Tłumienie (opór)

    Particle() {
        size = 2.0f;
        isDead = false;
        lifespan = 0.0f;
        maxLifespan = 0.0f;
        damping = 1.0f;  // Naturalny opór powietrza
        acceleration.set(10, 10, 10);
        velocity.set(0, 0, 0);
        color = ofColor::white;
    }

    void update(float dt) {
        if (isDead) return;

        // Zastosuj prędkość z przyspieszeniem
        velocity += acceleration * dt;
        
        // Tłumienie (opór powietrza)
        velocity *= damping;
        
        position += velocity * dt;
        acceleration.set(0, 0, 0);  // Reset przyspieszenia każdą klatkę

        lifespan -= dt;
        if (lifespan <= 0) {
            isDead = true;
            lifespan = 0;
        }

        // Zanikanie koloru i przejrzystości
        float alpha = ofMap(lifespan, 0, maxLifespan, 0, 255, true);
        color.a = (unsigned char)alpha;
    }

    void applyForce(const ofVec3f& force, float dt) {
        acceleration += force * dt;
    }

    bool collidesWithSphere(const ofVec3f& center, float radius) const {
        float dist = (position - center).length();
        return dist <= radius + size;
    }

    void bounceFromSphere(const ofVec3f& center, float radius, float bounce = 1.0f) {
        ofVec3f normal = (position - center).getNormalized(); // wektor normalny 
        position = center + normal * (radius + size); // ustawienie pozycji na powierzchni kuli
                float dot = velocity.dot(normal); // iloczyn skalarny V·N
        ofVec3f reflected = velocity - 2.0f * dot * normal; // odbicie V_odb=V - 2(V·N)N
        velocity = reflected * bounce;  // zastosowanie wspolczynnika odbicia
    }

    // Kolizja z płaszczyzną podłogi
    void bounceFromFloor(float floorY, float bounce = 1.0f) {
        if (position.y >= floorY) {
            position.y = floorY;
            velocity.y *= -bounce;
            velocity.x *= 0.95f;  // Tarcie boczne
            velocity.z *= 0.95f;
        }
    }

void applySphereGravity(const ofVec3f& center, float radius, float strength, float dt) {
    // wektor od cząstki do środka kuli
    ofVec3f dir = center - position;
    float dist = dir.length();
    if (dist <= 0.0001f) return;

    // opcjonalnie ogranicz zasięg działania
    if (dist > radius) return;  // grawitacja działa tylko blisko kuli

    dir /= dist; // normalizacja

    // siła rosnąca przy kuli (1 - dist/radius)
    float pct = 1.0f - (dist / radius);
    ofVec3f force = dir * strength * pct;

    applyForce(force, dt);
}

};
