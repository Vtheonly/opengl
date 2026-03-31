#include "Obstacle.h"
#include <cstdlib> // DOIT ÊTRE AVANT glut.h
#include <GL/glut.h>

Obstacle::Obstacle(float start_z) {
    z_pos = start_z;
    // Génère une position aléatoire au démarrage
    // X entre -2.0 et 2.0 (gauche/droite)
    x_pos = (rand() % 400 / 100.0f) - 2.0f;
    // Y entre -3.0 et 3.0 (haut/bas)
    y_pos = (rand() % 600 / 100.0f) - 3.0f;
}

void Obstacle::update(float speed) {
    z_pos += speed;

    // Si le cercle dépasse la caméra, on le remet au fond avec une NOUVELLE position
    if (z_pos > 5.0f) {
        z_pos = -50.0f;
        x_pos = (rand() % 400 / 100.0f) - 2.0f;
        y_pos = (rand() % 600 / 100.0f) - 3.0f;
    }
}

void Obstacle::draw() {
    glPushMatrix();

    // On place le cercle à ses coordonnées X, Y et Z
    glTranslatef(x_pos, y_pos, z_pos);

    glColor3f(0.0f, 0.0f, 1.0f);
    glutWireTorus(0.2, 2.0, 15, 30);

    glPopMatrix();
}