#ifdef _WIN32
#include <windows.h>
#endif
#include <cstdlib>
#include <vector>
#include <ctime>
#include <GL/glut.h>
#include "Entities/Player.h"
#include "Entities/Obstacle.h"

Player avion;
std::vector<Obstacle> listeCercles;

bool useCamera1 = true;
bool isWireframe = false;
bool isLightingEnabled = true;
bool isLight0Enabled = true;

// NOUVEAU : Vitesse globale d'animation (Hélice + Anneaux)
float animSpeed = 1.0f; 

void init() {
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    // --- CORRECTION DES LUMIÈRES ---
    GLfloat ambientLight[]  = { 0.4f, 0.4f, 0.4f, 1.0f }; // Ambiance plus claire
    GLfloat diffuseLight[]  = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat specularLight[] = { 0.3f, 0.3f, 0.3f, 1.0f }; // Reflet MOINS fort (fini les bandes blanches)
    GLfloat lightPos[]      = { 5.0f, 10.0f, 5.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularLight);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    
    // --- CORRECTION DES MATÉRIAUX ---
    glEnable(GL_COLOR_MATERIAL); 
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    
    GLfloat mat_specular[] = { 0.4f, 0.4f, 0.4f, 1.0f }; // Reflets discrets
    GLfloat mat_shininess[] = { 30.0f };                 // Moins brillant
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    if (useCamera1) {
        // Vue derrière
        gluLookAt(0.0f, 3.0f, 8.0f, 0.0f, 0.0f, -5.0f, 0.0f, 1.0f, 0.0f);
    } else {
        // Vue de face pour bien admirer l'hélice !
        gluLookAt(8.0f, 2.0f, -8.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    }

    avion.draw();

    for (size_t i = 0; i < listeCercles.size(); i++) {
        listeCercles[i].draw();
    }

    glutSwapBuffers();
}

void timer(int value) {
    // On met à jour l'avion (Hélice) ET les cercles en appliquant le multiplicateur de vitesse
    avion.update(animSpeed); 
    
    for (size_t i = 0; i < listeCercles.size(); i++) {
        listeCercles[i].update(0.2f * animSpeed);
    }
    
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // 60 FPS
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'c': case 'C': useCamera1 = !useCamera1; break;
        case 'f': case 'F': avion.increaseDetail(); break;
        case 'g': case 'G': avion.decreaseDetail(); break;
        case 'w': case 'W': 
            isWireframe = !isWireframe;
            glPolygonMode(GL_FRONT_AND_BACK, isWireframe ? GL_LINE : GL_FILL);
            break;
        case 'i': case 'I':
            isLightingEnabled = !isLightingEnabled;
            if (isLightingEnabled) glEnable(GL_LIGHTING);
            else glDisable(GL_LIGHTING);
            break;
        case 'l': case 'L':
            isLight0Enabled = !isLight0Enabled;
            if (isLight0Enabled) glEnable(GL_LIGHT0);
            else glDisable(GL_LIGHT0);
            break;
            
        // NOUVEAU : CONTRÔLE DE LA VITESSE (Exigence projet)
        case '+': 
            animSpeed += 0.2f; 
            break;
        case '-': 
            animSpeed -= 0.2f; 
            if (animSpeed < 0.0f) animSpeed = 0.0f; // Ne pas reculer le temps
            break;

        case 27: exit(0); break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP: avion.moveUp(0.5f); break;
    case GLUT_KEY_DOWN: avion.moveDown(0.5f); break;
    }
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float ratio = w * 1.0f / h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glViewport(0, 0, w, h);
    gluPerspective(45.0f, ratio, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    srand(static_cast<unsigned int>(time(0)));

    listeCercles.push_back(Obstacle(-20.0f));
    listeCercles.push_back(Obstacle(-40.0f));
    listeCercles.push_back(Obstacle(-60.0f));

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Projet IG Avion - Animation & Helice");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);

    glutMainLoop();

    return 0;
}