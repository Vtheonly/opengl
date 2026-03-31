#include "Player.h"
#include <GL/glut.h>
#include <algorithm>

Player::Player() {
    y_pos = 0.0f;
    slices = 16;
    stacks = 16;
    prop_angle = 0.0f; // L'hélice commence à 0 degré
}

void Player::moveUp(float speed) { y_pos += speed; }
void Player::moveDown(float speed) { y_pos -= speed; }
void Player::increaseDetail() { slices += 4; stacks += 4; }
void Player::decreaseDetail() {
    slices = std::max(4, slices - 4);
    stacks = std::max(4, stacks - 4);
}

// NOUVEAU : On fait tourner l'hélice en fonction de la vitesse du jeu
void Player::update(float speed) {
    prop_angle += 25.0f * speed; // L'hélice tourne vite
    if (prop_angle > 360.0f) prop_angle -= 360.0f;
}

void Player::draw() {
    glPushMatrix();

    // Position globale de l'avion
    glTranslatef(0.0f, y_pos, 0.0f);
    GLUquadric* quad = gluNewQuadric();

    // 1. FUSELAGE (Rouge)
    glPushMatrix();
    glColor3f(0.8f, 0.1f, 0.1f); // Rouge un peu plus mat
    glTranslatef(0.0f, 0.0f, -1.5f);
    gluCylinder(quad, 0.4, 0.4, 3.0, slices, stacks);
    // Bouchon arrière
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 3.0f);
    gluDisk(quad, 0.0, 0.4, slices, 1);
    glPopMatrix();
    glPopMatrix();

    // 2. NEZ / NOSE (Orange)
    glPushMatrix();
    glColor3f(1.0f, 0.5f, 0.0f); 
    glTranslatef(0.0f, 0.0f, -1.5f); 
    glRotatef(180.0f, 0.0f, 1.0f, 0.0f); 
    glutSolidCone(0.4, 1.0, slices, stacks);
    glPopMatrix();

    // ==========================================
    // 7. NOUVEAU : HÉLICE ANIMÉE (Propeller)
    // ==========================================
    glPushMatrix();
    // On place l'hélice tout à l'avant (bout du nez = Z:-2.5)
    glTranslatef(0.0f, 0.0f, -2.55f); 
    
    // Animation de la rotation sur l'axe Z
    glRotatef(prop_angle, 0.0f, 0.0f, 1.0f); 

    // Centre de l'hélice (Gris foncé)
    glColor3f(0.2f, 0.2f, 0.2f);
    glutSolidSphere(0.12, slices, stacks);

    // Pales de l'hélice (Gris clair)
    glColor3f(0.7f, 0.7f, 0.7f);
    // Pale supérieure
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glScalef(0.1f, 1.0f, 0.02f);
    glutSolidCube(1.0);
    glPopMatrix();
    // Pale inférieure
    glPushMatrix();
    glTranslatef(0.0f, -0.5f, 0.0f);
    glScalef(0.1f, 1.0f, 0.02f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
    // ==========================================

    // 3. AILES PRINCIPALES (Vertes)
    glPushMatrix();
    glColor3f(0.1f, 0.6f, 0.1f); 
    glTranslatef(0.0f, 0.0f, -0.2f);
    glScalef(4.5f, 0.1f, 1.2f); 
    glutSolidCube(1.0);
    glPopMatrix();

    // 4. MOTEURS (Bleus)
    glColor3f(0.1f, 0.2f, 0.8f); 
    float engine_x[] = { -1.5f, -0.8f, 0.8f, 1.5f }; 
    for(int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(engine_x[i], -0.2f, -0.8f); 
        gluCylinder(quad, 0.15, 0.15, 1.0, slices, stacks);
        gluDisk(quad, 0.0, 0.15, slices, 1); 
        glTranslatef(0.0f, 0.0f, 1.0f);
        gluDisk(quad, 0.0, 0.15, slices, 1); 
        glPopMatrix();
    }

    // 5. DÉRIVE VERTICALE (Orange)
    glPushMatrix();
    glColor3f(1.0f, 0.5f, 0.0f); 
    glTranslatef(0.0f, 0.6f, 1.2f); 
    glRotatef(-30.0f, 1.0f, 0.0f, 0.0f); 
    glScalef(0.1f, 1.0f, 0.6f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 6. STABILISATEUR HORIZONTAL (Vert)
    glPushMatrix();
    glColor3f(0.1f, 0.6f, 0.1f); 
    glTranslatef(0.0f, 0.0f, 1.3f); 
    glScalef(1.8f, 0.1f, 0.6f);
    glutSolidCube(1.0);
    glPopMatrix();

    gluDeleteQuadric(quad);
    glPopMatrix();
}