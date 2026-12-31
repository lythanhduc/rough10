#ifndef _Bullet_h
#define _Bullet_h

#include "raylib.h"

class Bullet {
private:
    int m_posX, m_posY;
    int m_speed;
    bool m_isActive;

public:
    static Texture2D bulletTexture;
    Bullet(int posX, int posY, int speed);

    void update();
    void draw();
    
    bool isActive() const;
    void deactivate();
    int getX() const;
    int getY() const;
    void setActive(bool value) { m_isActive = value; }


    static void LoadBulletTexture();
    static void UnloadBulletTexture();

};


#endif