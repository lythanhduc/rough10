#ifndef ENEMYMANAGER_H
#define ENEMYMANAGER_H

#include "Enemy.h"
#include "Bullet.h"
#include "Player.h"
#include "raylib.h"
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

class EnemyManager {
public:
EnemyManager(int screenWidth, int screenHeight);

void update();

void drawBullets(std::vector<Bullet>& enemyBullets);

void handleBulletCollisions(std::vector<Bullet>& bullets, Sound& explosionSound);

void handlePlayerCollision(Player& player, std::vector<Bullet>& enemyBullets, int& playerHealth, Sound& explosionSound);

int getKills();
void resetKills();
std::vector<Enemy>& getEnemies();

std::vector<Bullet>& getEnemyBullets();
void spawnEnemy();
void handleEnemyShooting(std::vector<Bullet>& enemyBullets,  Player& player);
bool handlePlayerHit(Player& player, std::vector<Bullet>& enemyBullets, Sound& explosion);
private:
    

    std::vector<Enemy> enemies;
    std::vector<Bullet> enemyBullets;
    int m_kills = 0;
    int m_screenWidth;
    int m_screenHeight;
    int m_shootCooldown = 0;
    int m_shootCooldownInterval = 20;
    int m_spawnTimer = 0;
    int m_spawnInterval = 120;
};
#endif