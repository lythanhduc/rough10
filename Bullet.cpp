#include "include/Bullet.h"
#include "include/raylib.h"
#include "include/resource_dir.h"
#include <iostream>
Texture2D Bullet::bulletTexture;

void Bullet::LoadBulletTexture() {
    bulletTexture = LoadTexture("resources/bullet.png");
    if (bulletTexture.id == 0) {
        std::cout << "Gagal load bullet.png\n";
    }
}

void Bullet::UnloadBulletTexture() {
    UnloadTexture(bulletTexture);
}

Bullet::Bullet(int posX, int posY, int speed) {
    m_posX = posX;
    m_posY = posY;
    m_speed = speed;
    m_isActive = true;
}

void Bullet::draw() {
    if (m_isActive) {
        DrawTexture(bulletTexture, m_posX, m_posY, WHITE);
    }
}

void Bullet::update() {
    m_posX += m_speed;   
    if (m_posX > GetScreenWidth()) {
        m_isActive = false;
    }
}


bool Bullet::isActive() const {
    return m_isActive;
}


void Bullet::deactivate() {
    m_isActive = false;
}

int Bullet::getX() const {
    return m_posX;
}

int Bullet::getY() const {
    return m_posY;
}

