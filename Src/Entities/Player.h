#pragma once

class Player {
private:
    // Positions
    float x_pos, y_pos, z_pos;
    
    // Rotations (Aeronautical angles)
    float pitch; // X-axis (Nose up/down)
    float yaw;   // Y-axis (Left/right turn)
    float roll;  // Z-axis (Banking)

    // Speed & Nitro logic
    float speed;
    float nitro;
    int x_press_count;

    // Geometry
    int slices, stacks;
    float prop_angle;

public:
    Player();
    void moveUp(float val);
    void moveDown(float val);
    void turnLeft(float val);
    void turnRight(float val);
    void hitNitro();
    
    void update(float globalTimeStep);
    void draw();

    // Getters for Stats
    float getSpeed() { return speed + nitro; }
    float getPitch() { return pitch; }
    float getRoll()  { return roll; }
    float getX()     { return x_pos; }
    float getY()     { return y_pos; }
    float getNitro() { return nitro; }
};