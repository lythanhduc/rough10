#include "include/Player.h"
#include "include/raylib.h"
#include "include/resource_dir.h"
Texture2D Player::playerTexture;

void Player::LoadPlayerTexture() {
    playerTexture = LoadTexture("resources/fighterJet.png");
}

void Player::UnloadPlayerTexture() {
    UnloadTexture(playerTexture);
}

Player::Player(int positionX, int positionY, int speed) {
m_isActive = true;
//Texture2D fighterJet = LoadTexture("resources/fighterJet.png");
m_positionX = positionX;
m_positionY = positionY;
m_speed = speed;
}

int Player:: getPosX() {
   return m_positionX;
}

int Player:: getPosY() {
   return m_positionY;
}
void Player::draw() {
	if (m_isActive == true) {
	DrawTexture(playerTexture, m_positionX, m_positionY, WHITE); 
	}
   //DrawRectangle(m_positionX, m_positionY, 40,40, WHITE);
}

Texture2D* Player:: getTexture() const {
    return &playerTexture;
}

void Player::deactivate() {
    m_isActive = false;
}


void Player::move() {
    if (IsKeyDown(KEY_UP)) {
        m_positionY -= 5*m_speed;
    }
     if (IsKeyDown(KEY_DOWN)) {
        m_positionY += 5*m_speed;
    }
     if (IsKeyDown(KEY_RIGHT)) {
        m_positionX += 5*m_speed;
    }
     if (IsKeyDown(KEY_LEFT)) {
        m_positionX -= 5*m_speed;
    }
}