#ifndef ENEMY_H
#define ENEMY_H
#include "Enemy.h"
#include "raylib.h"
#include <vector>
class Enemy {
private:
    int m_posX, m_posY, m_speed;
    bool m_isActive;
    int m_type;
	//static std::vector <Bullet> enemyBullets;
	
    int m_health;
    int m_damage;

public:
    Texture2D* m_texture;
    static Texture2D enemyLight;
    static Texture2D enemyMedium;
    static Texture2D enemyHeavy;
    Enemy(int x = 0, int y = 0, int speed = 2, int type = 1);

    void update();
	void shoot();
    void draw();
    void deactivate();
    bool isActive() const;
    void setActive(bool value) { m_isActive = value; }


    int getPosX() const;
    int getPosY() const;

    static void LoadEnemyTexture();
    static void UnloadEnemyTexture();
    
    Texture2D* getTexture() const;
        
};

#endif
