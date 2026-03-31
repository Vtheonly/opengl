#ifndef ____Pos3D____
#define ____Pos3D____

#include "CH3D.h"

class Pos3D : public CH3D {
public:
    /* Constructeur sans paramètre (Origine) */
    Pos3D(void);

    /* Constructeur avec x, y, z */
    Pos3D(float x, float y, float z);

    /* Constructeur de copie (Clone) */
    Pos3D(Pos3D* p);

    /* Destructeur */
    virtual ~Pos3D(void);
};

#endif