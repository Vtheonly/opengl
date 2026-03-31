#include "Dir3D.h"
#include <math.h>
#include <stdio.h>
/* Direction par défaut : (0,0,1) avec w=0 */
Dir3D::Dir3D(void) : CH3D(0.0F, 0.0F, 1.0F, 0.0F) {
}

/* Direction spécifique : (x,y,z) avec w=0 */
Dir3D::Dir3D(float xp, float yp, float zp) : CH3D(xp, yp, zp, 0.0F) {
}

/* Clone : on passe le pointeur à la classe mère */
Dir3D::Dir3D(Dir3D* d) : CH3D(d) {
}

/* Direction entre deux points : P2 - P1 */
Dir3D::Dir3D(Pos3D* p1, Pos3D* p2) : CH3D(p2->x - p1->x, p2->y - p1->y, p2->z - p1->z, 0.0F) {
}

float Dir3D::getNorme(void) {
    return sqrtf(x * x + y * y + z * z);
}

void Dir3D::normaliser(void) {
    float n = getNorme();
    if (n > 0.0F) {
        x /= n;
        y /= n;
        z /= n;
    }
    else {
        printf("Normalisation impossible : vecteur nul.\n");
    }
}
float Dir3D::operator*(Dir3D* d) {
    // Somme des produits des composantes x, y et z
    return (this->x * d->x) + (this->y * d->y) + (this->z * d->z);
}

Dir3D* Dir3D::operator^(Dir3D* d) {
    float nx = (this->y * d->z) - (this->z * d->y);
    float ny = (this->z * d->x) - (this->x * d->z);
    float nz = (this->x * d->y) - (this->y * d->x);
    return new Dir3D(nx, ny, nz);
}

Dir3D::~Dir3D(void) {
}