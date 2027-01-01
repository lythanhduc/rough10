#include "include/Enemy.h"
#include "include/Bullet.h"
#include "include/raylib.h"
#include <iostream>

//Texture2D Enemy::enemyTexture;
Texture2D Enemy::enemyLight;
Texture2D Enemy::enemyMedium;
Texture2D Enemy::enemyHeavy;
Enemy::Enemy(int x, int y, int speed, int type)
    : m_posX(x), m_posY(y), m_speed(speed), m_isActive(true) {
        
    m_type = type;
 // Set health and damage based on enemy type
    switch (m_type) {
        case 1: // Easy enemy
            m_texture = &enemyLight;
            m_health = 1; // Low health
            m_damage = 5; // Low damage
            break;
        case 2: // Medium enemy
            m_texture = &enemyMedium;
            m_health = 3; // Medium health
            m_damage = 10; // Medium damage
            break;
        case 3: // Hard enemy
            m_texture = &enemyHeavy;    
            m_health = 5; // High health
            m_damage = 15; // High damage
            break;
    }
    }

void Enemy::update() {
    m_posX -= m_speed;
}
/*
void Enemy::shoot(int playerPosX int playerPosY) {
	if (m_posY == playerPosY) {
		 enemyBullets.emplace_back(m_posX() + 100, m_PosY(), 10);
}
*/

void Enemy::draw() {
    if (m_isActive) {
        DrawTexture(*m_texture, m_posX, m_posY, WHITE);
    }
}

void Enemy::deactivate() {
    m_isActive = false;
}

bool Enemy::isActive() const {
    return m_isActive;
}

int Enemy::getPosX() const {
    return m_posX;
}

int Enemy::getPosY() const {
    return m_posY;
}

Texture2D* Enemy:: getTexture() const {
    return m_texture;
}


 void Enemy::LoadEnemyTexture() {
    enemyLight = LoadTexture("resources/enemy_light.png");
    enemyMedium = LoadTexture("resources/enemy_medium.png");
    enemyHeavy = LoadTexture("resources/enemy_heavy.png");
}



 void Enemy::UnloadEnemyTexture() {
            UnloadTexture(enemyLight);
            UnloadTexture(enemyMedium);
            UnloadTexture(enemyHeavy);
}
