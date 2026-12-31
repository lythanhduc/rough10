#ifndef _Player_h
#define _Player_h
#include "raylib.h"
#include "resource_dir.h"
class Player {

private:
int m_positionX, m_positionY, m_speed;
bool m_isActive;

//Texture2D fighterJet = LoadTexture("resources/fighterJet.png");
public:
static Texture2D playerTexture;
Player(int positionX = 0, int positionY = 50, int speed = 1);

void draw();

void move();

int getPosX();
int getPosY();
void deactivate();
//void shoot();
static void LoadPlayerTexture();
static void UnloadPlayerTexture();
Texture2D* getTexture() const;
};

#endif