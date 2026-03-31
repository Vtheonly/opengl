#ifndef ____Dir3D____
#define ____Dir3D____

#include "CH3D.h"
#include "Pos3D.h"

class Dir3D : public CH3D {
public:
    /* Constructeur sans paramètre : direction (0,0,1) */
    Dir3D(void);

    /* Constructeur avec x, y, z */
    Dir3D(float x, float y, float z);

    /* Constructeur de copie (Clone) */
    Dir3D(Dir3D* d);

    /* Constructeur à partir de deux points P1 -> P2 */
    Dir3D(Pos3D* p1, Pos3D* p2);

    float getNorme(void);
    void normaliser(void);

    float operator*(Dir3D* d);
    Dir3D* operator^(Dir3D* d);

    /* Destructeur */
    virtual ~Dir3D(void);
};

#endif