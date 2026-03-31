#pragma once

class Player {
private:
    float y_pos; 
    int slices;  
    int stacks;
    float prop_angle; // NOUVEAU : Angle de l'hélice

public:
    Player();
    void moveUp(float speed);
    void moveDown(float speed);
    void increaseDetail();
    void decreaseDetail();
    
    // NOUVEAU : Met à jour l'animation de l'avion (rotation de l'hélice)
    void update(float speed); 

    void draw();
};