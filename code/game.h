#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>
#include <math.h>

extern unsigned short int boxStartX;
extern unsigned short int boxStartY;
extern unsigned short int boxEndX;
extern unsigned short int boxEndY;
extern unsigned short int boxWallSize;

extern unsigned short int soulX;
extern unsigned short int soulY;
extern unsigned short int soulSize;
extern unsigned short int soulSpeed;
extern unsigned short int soulDiagonalSpeed;
extern bool moving;

extern unsigned char playerHP;
extern unsigned char playerMAX_HP;
extern unsigned char playerDAMAGE;
extern unsigned char playerINV;
extern unsigned char playerINV_DURATION;

void MoveSoul(char inputX, char inputY);

extern std::vector<short int> projX;
extern std::vector<short int> projY;
extern std::vector<std::string> projTYPE;
extern std::vector<short int> projSX;
extern std::vector<short int> projSY;
extern std::vector<short int> projTIMER;
extern std::vector<short int> projDELAY;

void moveBoxTo(short int x1, short int y1, short int x2, short int y2);
void moveBoxBy(char x1, char y1, char x2, char y2);

void createProj(std::string type, short int x0, short int y0, short int sx, short int sy, unsigned short int timer, unsigned short int delay);

void moveProjectiles();

bool projectileCollisions();

void deleteProjectile(unsigned char id);

#endif

