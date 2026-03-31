#include "Pos3D.h"

/* Constructeur sans paramètre : appelle le constructeur vide de CH3D (0,0,0,1) */
Pos3D::Pos3D(void) : CH3D() {
}

/* Constructeur à paramètres : appelle CH3D avec w = 1.0F */
Pos3D::Pos3D(float xp, float yp, float zp) : CH3D(xp, yp, zp, 1.0F) {
}

/* Constructeur clone : appelle le constructeur de copie de CH3D */
Pos3D::Pos3D(Pos3D* p) : CH3D(p) {
}

/* Destructeur */
Pos3D::~Pos3D(void) {
}