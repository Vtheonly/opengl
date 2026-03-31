#include <GL/glut.h>
#include <vector>
#include <string>
#include <iostream>
#include "Entities/Player.h"
#include "Entities/Obstacle.h"

Player avion;
std::vector<Obstacle> listeCercles;
float mouseX = 0, mouseY = 0;
bool useCamera1 = true;

// Utility to draw text on screen
void drawHUD(std::string text, int x, int y) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 0.0f);
    glRasterPos2i(x, y);
    for (char c : text) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    glEnable(GL_LIGHTING);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    GLfloat pos[] = {10, 10, 10, 1};
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Camera setup with Mouse interaction
    if (useCamera1)
        gluLookAt(mouseX/50.0f, 3.0f - (mouseY/50.0f), 10.0f, 0, 0, -5, 0, 1, 0);
    else
        gluLookAt(12, 5, 5, 0, 0, -5, 0, 1, 0);

    avion.draw();
    for (auto &o : listeCercles) o.draw();

    // Draw Stats
    drawHUD("SPEED: " + std::to_string((int)(avion.getSpeed()*100)), 20, 560);
    drawHUD("PITCH: " + std::to_string((int)avion.getPitch()), 20, 530);
    drawHUD("ROLL:  " + std::to_string((int)avion.getRoll()), 20, 500);
    drawHUD("PRESS 'X' FOR NITRO!", 600, 20);

    glutSwapBuffers();
}

void timer(int v) {
    avion.update(1.0f);
    for (auto &o : listeCercles) o.update(0.2f);
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'x' || key == 'X') avion.hitNitro();
    if (key == 'c' || key == 'C') useCamera1 = !useCamera1;
    if (key == 27) exit(0);
}

void specialKeys(int key, int x, int y) {
    float step = 1.5f;
    if (key == GLUT_KEY_UP)    avion.moveUp(step);
    if (key == GLUT_KEY_DOWN)  avion.moveDown(step);
    if (key == GLUT_KEY_LEFT)  avion.turnLeft(step);
    if (key == GLUT_KEY_RIGHT) avion.turnRight(step);
}

void passiveMouse(int x, int y) {
    mouseX = x - 400; // Center offset
    mouseY = y - 300;
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w/h, 0.1, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    listeCercles.push_back(Obstacle(-30));
    listeCercles.push_back(Obstacle(-60));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Advanced Flight Sim");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutPassiveMotionFunc(passiveMouse); // Mouse control
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}