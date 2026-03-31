#include "Player.h"
#include <GL/glut.h>
#include <algorithm>
#include <cmath>

Player::Player() {
    x_pos = 0.0f; y_pos = 0.0f; z_pos = 0.0f;
    pitch = 0.0f; yaw = 0.0f; roll = 0.0f;
    speed = 0.1f; nitro = 0.0f;
    slices = 16; stacks = 16; prop_angle = 0.0f;
}

void Player::moveUp(float val)   { pitch -= val * 2.0f; }
void Player::moveDown(float val) { pitch += val * 2.0f; }
void Player::turnLeft(float val) { yaw += val * 2.0f;  roll += val * 3.0f; }
void Player::turnRight(float val){ yaw -= val * 2.0f;  roll -= val * 3.0f; }

void Player::hitNitro() { 
    nitro += 0.15f;  // Increased boost amount
    speed += 0.02f;  // Actually increase base speed
    if(nitro > 3.0f) nitro = 3.0f;  // Higher max nitro
    if(speed > 0.5f) speed = 0.5f;  // Cap max speed
}

void Player::update(float globalTimeStep) {
    prop_angle += 30.0f * globalTimeStep * (1.0f + nitro);
    roll *= 0.95f;
    pitch *= 0.98f;
    nitro *= 0.99f;
}

void Player::draw() {
    glPushMatrix();

    // 1. Position and Rotation
    glTranslatef(x_pos, y_pos, 0.0f); 
    glRotatef(yaw, 0, 1, 0);
    glRotatef(pitch, 1, 0, 0);
    glRotatef(roll, 0, 0, 1);

    GLUquadric* quad = gluNewQuadric();

    // 2. FUSELAGE (Red Body)
    glColor3f(0.8f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0, 0, -1.5f);
    gluCylinder(quad, 0.4, 0.4, 3.0, slices, stacks);
    // Caps to make it solid
    gluDisk(quad, 0, 0.4, slices, 1); 
    glTranslatef(0, 0, 3.0f);
    gluDisk(quad, 0, 0.4, slices, 1);
    glPopMatrix();

    // 3. NOSE (Orange Cone)
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 0, -1.5f);
    glRotatef(180, 0, 1, 0);
    glutSolidCone(0.4, 1.0, slices, stacks);
    glPopMatrix();

    // 4. PROPELLER (Spinning)
    glPushMatrix();
    glTranslatef(0, 0, -2.55f);
    glRotatef(prop_angle, 0, 0, 1);
    glColor3f(0.1f, 0.1f, 0.1f);
    glutSolidSphere(0.15, 10, 10);
    glColor3f(0.9f, 0.9f, 0.9f);
    glScalef(0.1f, 1.4f, 0.02f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 5. MAIN WINGS (Green)
    glColor3f(0.1f, 0.6f, 0.1f);
    glPushMatrix();
    glTranslatef(0, 0, -0.2f);
    glScalef(5.0f, 0.08f, 1.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 6. ENGINES (Blue Under-Wing)
    glColor3f(0.1f, 0.2f, 0.8f);
    float ex[] = {-1.6f, -0.8f, 0.8f, 1.6f};
    for(int i=0; i<4; i++){
        glPushMatrix();
        glTranslatef(ex[i], -0.25f, -0.8f);
        gluCylinder(quad, 0.18, 0.18, 1.0, 10, 10);
        gluDisk(quad, 0, 0.18, 10, 1); // Cap front
        glTranslatef(0, 0, 1.0f);
        gluDisk(quad, 0, 0.18, 10, 1); // Cap back
        glPopMatrix();
    }

    // ==========================================
    // 8. FIRE EFFECT (When Nitro is Active)
    // ==========================================
    if(nitro > 0.1f) {
        float fireIntensity = nitro / 3.0f;  // Normalize to 0-1
        for(int i=0; i<4; i++){
            glPushMatrix();
            glTranslatef(ex[i], -0.25f, 0.2f);  // Behind each engine
            
            // Outer flame (orange-red)
            glColor3f(1.0f, 0.3f + fireIntensity*0.4f, 0.0f);
            glScalef(0.15f + fireIntensity*0.1f, 0.15f + fireIntensity*0.1f, 0.5f + fireIntensity*0.8f);
            glutSolidSphere(1.0, 8, 8);
            
            // Inner flame (yellow-white core)
            glColor3f(1.0f, 0.9f, 0.3f);
            glScalef(0.5f, 0.5f, 0.6f);
            glutSolidSphere(1.0, 6, 6);
            
            glPopMatrix();
        }
    }

    // ==========================================
    // 7. IMPROVED TAIL ASSEMBLY (The "Back Things")
    // ==========================================
    
    // VERTICAL FIN (The Tail Shark Fin - Orange)
    glPushMatrix();
    glColor3f(1.0f, 0.5f, 0.0f);
    glTranslatef(0.0f, 0.6f, 1.2f);     // Position at back-top
    glRotatef(-25.0f, 1.0f, 0.0f, 0.0f); // Swep-back angle
    glScalef(0.1f, 1.0f, 0.7f);          // Tall and thin
    glutSolidCube(1.0);
    glPopMatrix();

    // HORIZONTAL STABILIZERS (Green Small Wings at back)
    glColor3f(0.1f, 0.6f, 0.1f);
    // Left Stabilizer
    glPushMatrix();
    glTranslatef(-0.8f, 0.0f, 1.3f);     // Position at back-left
    glRotatef(20.0f, 0.0f, 1.0f, 0.0f);  // Swept-back angle
    glScalef(1.2f, 0.06f, 0.6f);
    glutSolidCube(1.0);
    glPopMatrix();
    // Right Stabilizer
    glPushMatrix();
    glTranslatef(0.8f, 0.0f, 1.3f);      // Position at back-right
    glRotatef(-20.0f, 0.0f, 1.0f, 0.0f); // Swept-back angle
    glScalef(1.2f, 0.06f, 0.6f);
    glutSolidCube(1.0);
    glPopMatrix();

    gluDeleteQuadric(quad);
    glPopMatrix();
}