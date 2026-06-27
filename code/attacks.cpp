#include "attacks.h"

unsigned long int attackTimer;

int attackTMP;
unsigned int attTMP[150];

void healPlayer(unsigned int t, unsigned char hp){
    if(attackTimer == t){
        playerHP += hp;
        if(playerHP > playerMAX_HP){
            playerHP = playerMAX_HP;
        }
    }
}


void attackFireballWalls(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }

    if( (attackTimer-t0)%60 == 0){
        attackTMP = rand() % 5;
    }
    for(int i = 0; i < 5; i++){
        if( (attackTimer-t0)%60 == i*5 && i != attackTMP){
            createProj("fireball", 75, 215 + i*30, 7, 0, 709, 40- i*5);
        }
    }

    if( (attackTimer-t0)%60 == 30){
        attackTMP = rand() % 5;
    }
    for(int i = 0; i < 5; i++){
        if( (attackTimer-t0)%60 ==30+ i*5 && i != attackTMP){
            createProj("fireball", 565, 215 + i*30, -7, 0, 709, 40- i*5);
        }
    }
}


void attackFireballsFromDown(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }
    if( (attackTimer-t0)%20 == 0 ){
        char ux = rand() % 3 -1;
        short int x0 = rand() % 350 - 175 + 320;
        createProj("fireball", x0, 415, ux, -3, 80, 0);
    }
    if( (attackTimer-t0)%20 == 4 ){
        char ux = rand() % 3 -1;
        short int x0 = rand() % 350 - 175 + 320;
        createProj("fireball", x0, 415, ux, -3, 80, 0);
    }
    if( (attackTimer-t0)%20 == 8 ){
        char ux = rand() % 3 -1;
        short int x0 = rand() % 350 - 175 + 320;
        createProj("fireball", x0, 415, ux, -3, 80, 0);
    }
}


void attackFireballCyrclesFromUp(unsigned int t0, unsigned int t1, bool dir){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }
    if( (attackTimer-t0) % 25 == 0 ){
        unsigned short int x0 = ( (float)(attackTimer-t0) / (t1-t0))*400 +120;
        if(dir){
            x0 = 640-x0;
        }
        createProj("fireball", x0, 100, 0, 4, 120, 0);
        createProj("fireball", x0, 100, -1, 3, 150, 0);
        createProj("fireball", x0, 100, 1, 3, 150, 0);
        createProj("fireball", x0, 100, -2, 2, 200, 0);
        createProj("fireball", x0, 100, 2, 2, 200, 0);
        createProj("fireball", x0, 100, -3, 1, 300, 0);
        createProj("fireball", x0, 100, 3, 1, 300, 0);
    }
}


void attackEmbersFromSides(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }
    if(attackTimer == t0){
        attackTMP = rand()%100 + 250;
    }
    if( (attackTimer - t0) % 40 == 0){
        attackTMP = rand()%100 + 250;
        createProj("ember", 100, attackTMP, 5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 4){
        createProj("ember", 100, attackTMP, 5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 8){
        createProj("ember", 100, attackTMP, 5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 12){
        createProj("ember", 100, attackTMP, 5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 16){
        createProj("ember", 100, attackTMP, 5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 20){
        attackTMP = rand()%100 + 250;
        createProj("ember", 540, attackTMP, -5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 24){
        createProj("ember", 540, attackTMP, -5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 28){
        createProj("ember", 540, attackTMP, -5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 32){
        createProj("ember", 540, attackTMP, -5, 0, 120, 0);
    }
    if( (attackTimer - t0) % 40 == 36){
        createProj("ember", 540, attackTMP, -5, 0, 120, 0);
    }
}


void attackFireballsLikeBullets(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }
    if( (attackTimer - t0) % 20 == 0 ){
        createProj("fireball", 100, soulY - rand()%50, 5, 1, 100, 0);
    }
    if( (attackTimer - t0) % 20 == 10 ){
        createProj("fireball", 540, soulY - rand()%50, -5, 1, 100, 0);
    }
    if( (attackTimer - t0) % 3 != 2 ){
        moveBoxBy(1, 0, -1, 0);
    }
}


void attackSlashes(unsigned int t0, unsigned int t1, unsigned int count, unsigned char delay){
    if(attackTimer < t0){
        return;
    }

    if( ( (attackTimer - t0 ) % delay ) == 0 && (attackTimer-t0) <= (count-1)*delay ){
        createProj("slash", 320, 280, 0, rand()%2, delay-5, t1 - t0);
    }
}


void attackExplosiveFireballs(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }

    if( (attackTimer - t0) % 20 == 0 && attackTimer < t1-40){
        unsigned char i = (attackTimer-t0)/20;
        unsigned short int tmp = (100+rand()%75)*((rand()%2)*2-1)+320;
        unsigned short int tmP = rand()%20 + 20;
        createProj("fireball", tmp, 75, 0, 6, tmP, 0);
        attTMP[i*3] = tmp;
        attTMP[i*3+1] = tmP;
        attTMP[i*3+2] = attackTimer + tmP;
    }
    if(attackTimer - t0 - 20 >=0){
        for(int i = 0; i <= 50 && attackTimer >= attTMP[i*3+2]; i++){
            if(attackTimer == attTMP[i*3+2]){
                unsigned short int tmp = attTMP[i*3];
                unsigned short int tmP = attTMP[i*3+1] * 6 + 75;
                createProj("fireball", tmp, tmP, -3, 0, 100, 0);
                createProj("fireball", tmp, tmP, 3, 0, 100, 0);
                createProj("fireball", tmp, tmP, 0, -3, 100, 0);
                createProj("fireball", tmp, tmP, 0, 3, 100, 0);
                createProj("fireball", tmp, tmP, -2, -2, 100, 0);
                createProj("fireball", tmp, tmP, 2, 2, 100, 0);
                createProj("fireball", tmp, tmP, -2, 2, 100, 0);
                createProj("fireball", tmp, tmP, 2, -2, 100, 0);
            }
        }
    }


}


void attackFireballRain(unsigned int t0, unsigned int t1){
    if(attackTimer < t0 || attackTimer > t1){
        return;
    }
    if( (attackTimer-t0) % 4 == 0 ){
        if( (attackTimer-t0) % 8){
            createProj("fireball", rand()%75+300, -50, -4, 3, 150, 0);
            createProj("fireball", rand()%75+600, -50, -4, 3, 175, 0);
            createProj("fireball", rand()%75+900, -50, -4, 3, 200, 0);
        }else{
            createProj("fireball", rand()%75+450, -50, -4, 3, 175, 0);
            createProj("fireball", rand()%75+750, -50, -4, 3, 200, 0);
        }
    }
}




void spawnAttacks(){
    ++attackTimer;

    //attackExplosiveFireballs(10, 300);
    //return;

    attackFireballWalls(10, 150);
    attackFireballsFromDown(200, 370);
    attackFireballCyrclesFromUp(420, 540, 0);
    attackFireballCyrclesFromUp(540, 620, 0);
    attackFireballCyrclesFromUp(620, 740, 1);
    attackFireballsFromDown(750, 800);
    attackFireballsFromDown(750, 800);
    attackEmbersFromSides(860, 1000);
    attackFireballsLikeBullets(1080, 1230);
    attackSlashes(1220, 1280, 3, 15);
    attackExplosiveFireballs(1300, 1680);
    attackSlashes(1700, 1740, 1, 20);

    healPlayer(1760, 15);

    attackFireballRain(1760, 2000);

    return;
    if(attackTimer == 25){
        createProj("fireball", 50, soulY, 5, 0, 200, 30);
    }
    if(attackTimer == 50){
        createProj("fireball", 590, soulY, -5, 0, 200, 30);
    }
    if(attackTimer == 75){
        createProj("fireball", 50, soulY, 5, 0, 200, 30);
    }
    if(attackTimer == 100){
        createProj("fireball", 590, soulY, -5, 0, 200, 30);
    }
    if(attackTimer == 125){
        createProj("fireball", 50, soulY, 5, 0, 200, 30);
    }
    if(attackTimer == 150){
        createProj("fireball", 590, soulY, -5, 0, 200, 30);
    }

}

