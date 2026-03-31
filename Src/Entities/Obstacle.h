#pragma once

class Obstacle {
private:
    float x_pos; // Position horizontale
    float y_pos; // Hauteur
    float z_pos; // Profondeur

public:
    Obstacle(float start_z);
    void update(float speed);
    void draw();
};