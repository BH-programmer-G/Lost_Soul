#include "game.h"

unsigned short int boxStartX = 120;
unsigned short int boxStartY = 200;
unsigned short int boxEndX = 520;
unsigned short int boxEndY = 350;
unsigned short int boxWallSize = 5;

unsigned short int soulX = 320;
unsigned short int soulY = 275;
unsigned short int soulSize = 15;
unsigned short int soulSpeed = 4;
unsigned short int soulDiagonalSpeed = 3;
extern bool moving = false;
unsigned char playerHP;
unsigned char playerMAX_HP;
unsigned char playerDAMAGE;
unsigned char playerINV;
unsigned char playerINV_DURATION;

void MoveSoul(char inputX, char inputY){
    unsigned short int x0 = soulX;
    unsigned short int y0 = soulY;
    if(inputX * inputY == 0){
        soulX += inputX * soulSpeed;
        soulY += inputY * soulSpeed;
    }else{
        soulX += inputX * soulDiagonalSpeed;
        soulY += inputY * soulDiagonalSpeed;
    }
    if(soulX > boxEndX - (soulSize -1)/2 -1){
        soulX = boxEndX - (soulSize -1)/2 -1;
    }
    if(soulY > boxEndY - (soulSize -1)/2 -1){
        soulY = boxEndY - (soulSize -1)/2 -1;
    }
    if(soulX < boxStartX + (soulSize -1)/2 +1){
        soulX = boxStartX + (soulSize -1)/2 +1;
    }
    if(soulY < boxStartY + (soulSize -1)/2 +1){
        soulY = boxStartY + (soulSize -1)/2 +1;
    }
    moving = !( soulX == x0 && soulY == y0);
}


std::vector<short int> projX;
std::vector<short int> projY;
std::vector<std::string> projTYPE;
std::vector<short int> projSX;
std::vector<short int> projSY;
std::vector<short int> projTIMER;
std::vector<short int> projDELAY;


void moveBoxTo(short int x1, short int y1, short int x2, short int y2){
    boxStartX = x1;
    boxStartY = y1;
    boxEndX = x2;
    boxEndY = y2;
}


void moveBoxBy(char x1, char y1, char x2, char y2){
    boxStartX += x1;
    boxStartY += y1;
    boxEndX += x2;
    boxEndY += y2;
}


void createProj(std::string type, short int x0, short int y0, short int sx, short int sy, unsigned short int timer, unsigned short int delay){
    projTYPE.push_back(type);
    projX.push_back(x0);
    projY.push_back(y0);
    projSX.push_back(sx);
    projSY.push_back(sy);
    projTIMER.push_back(timer);
    projDELAY.push_back(delay);
}

void moveProjectiles(){
    for(int i = 0; i < projTYPE.size(); i++){
        if(projTYPE[i] == "fireball"){
            if(projDELAY[i] > 0){
                --projDELAY[i];
                continue;
            }
            if(projTIMER[i] > 0){
                projX[i] += projSX[i];
                projY[i] += projSY[i];
                --projTIMER[i];
                continue;
            }
            if(projTIMER[i] == 0){
                --projTIMER[i];
                continue;
            }
            deleteProjectile(i);
            --i;
            continue;
        }
        if(projTYPE[i] == "ember"){
            if(projDELAY[i] > 0){
                --projDELAY[i];
                continue;
            }
            if(projTIMER[i] > 0){
                projX[i] += projSX[i];
                projY[i] += projSY[i];
                projX[i] += projSY[i]*sin(projTIMER[i]/5);
                projY[i] += projSX[i]*sin(projTIMER[i]/5);
                --projTIMER[i];
                continue;
            }
            if(projTIMER[i] == 0){
                --projTIMER[i];
                continue;
            }
            deleteProjectile(i);
            --i;
            continue;
        }
        if(projTYPE[i] == "slash"){
            if(projDELAY[i] > 0){
                --projDELAY[i];
                continue;
            }
            if(projTIMER[i] > 0){
                --projTIMER[i];
                continue;
            }
            if(projTIMER[i] == 0){
                --projTIMER[i];
                continue;
            }
            deleteProjectile(i);
            --i;
            continue;
        }
    }
}


bool projectileCollisions(){
    for(int i = 0; i < projTYPE.size(); i++){
        if(projTIMER[i] == 0){
            continue;
        }
        if(projTYPE[i] == "fireball"){
            if( abs( soulX - projX[i] ) < 15){
                if( abs( soulY - projY[i] ) < 15){
                    return true;
                }
            }
        }
        if(projTYPE[i] == "ember"){
            if( abs( soulX - projX[i] ) < 15){
                if( abs( soulY - projY[i] ) < 15){
                    return true;
                }
            }
        }
        if(projTYPE[i] == "slash"){
            if(projDELAY[i] > 0){
                continue;
            }
            if(projSY[i]){
                if(moving == false){
                    return true;
                }
            }else{
                if(moving == true){
                    return true;
                }
            }
        }
    }
    return false;
}


void deleteProjectile(unsigned char id){
    projX[id] = projX[projTYPE.size()-1];
    projX.pop_back();
    projY[id] = projY[projTYPE.size()-1];
    projY.pop_back();
    projSX[id] = projSX[projTYPE.size()-1];
    projSX.pop_back();
    projSY[id] = projSY[projTYPE.size()-1];
    projSY.pop_back();
    projTIMER[id] = projTIMER[projTYPE.size()-1];
    projTIMER.pop_back();
    projDELAY[id] = projDELAY[projTYPE.size()-1];
    projDELAY.pop_back();
    projTYPE[id] = projTYPE[projTYPE.size()-1];
    projTYPE.pop_back();
}







