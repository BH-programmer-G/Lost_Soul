#include "interface.h"
#include "game.h"
#include "attacks.h"
#include <ctime>

Image img;
Music music;
Texture2D SoulTexture;
Texture2D EnemyTexture;
Texture2D LogoTexture;


void setup(){
    playerMAX_HP = 60;
    playerHP = 60;
    playerDAMAGE = 7;
    playerINV = 0;
    playerINV_DURATION = 45;
    PlayMusicStream(music);
}


bool game(){
    while( !WindowShouldClose() ){
        if( IsWindowResized() ){
            windowW = GetScreenWidth();
            windowH = GetScreenHeight();
        }

        moveProjectiles();
        short int lastBoxStartX = boxStartX;
        short int lastBoxStartY = boxStartY;
        short int lastBoxEndX = boxEndX;
        short int lastBoxEndY = boxEndY;
        spawnAttacks();

        MoveSoul(IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT), IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP));

        if(playerINV > 0){
            -- playerINV;
        }
        else{
            if( projectileCollisions() ){
                playerINV = playerINV_DURATION;
                unsigned char damage = playerDAMAGE + playerHP / 10;
                for(int i = 0; i < damage && playerHP > 0; i++){
                    if(playerHP > 0){
                        -- playerHP;
                    }
                }
            }
        }

        BeginDrawing();
            // Projectile Clean-Up
            for(int i = 0; i < projX.size(); i++){
                if(projTYPE[i] == "fireball"){
                    DrawCircle(projX[i] - projSX[i], projY[i] - projSY[i], 10, BLACK);
                }
                if(projTYPE[i] == "ember"){
                    char offX = projSY[i] * (sin( (projTIMER[i]+1) /5 ) );
                    char offY = projSX[i] * (sin( (projTIMER[i]+1) /5 ) );
                    DrawCircle(projX[i] - projSX[i] - offX, projY[i] - projSY[i] - offY, 11, BLACK);
                }
                if(projTYPE[i] == "slash"){
                    if(projDELAY[i] > 0){
                        DrawCircle(340, 100, 20, BLACK);
                    }else{
                        DrawRectangle(projX[i]-75, projY[i]-100, 150, 200, BLACK);
                    }
                }
            }
            // Enemy
                {
                Vector2 pos = {320-312.5/3, 0};
                Vector2 dim = {500/3, 200};
                DrawTextureEx(EnemyTexture, pos, 0, 0.333, WHITE);
                }
            // Battle Box
            DrawRectangle(lastBoxStartX - boxWallSize , lastBoxStartY - boxWallSize , lastBoxEndX - lastBoxStartX +  2*boxWallSize , lastBoxEndY - lastBoxStartY + 2*boxWallSize , BLACK);
            DrawRectangle(boxStartX - boxWallSize , boxStartY - boxWallSize , boxEndX - boxStartX +  2*boxWallSize , boxEndY - boxStartY + 2*boxWallSize , WHITE);
            DrawRectangle(boxStartX, boxStartY, boxEndX - boxStartX, boxEndY - boxStartY, BLACK);
            // Player Soul
            {
                Vector2 pos = {soulX - (soulSize-1)/2, soulY - (soulSize-1)/2};
                Vector2 dim = {soulSize, soulSize};
                if(playerINV > 0){
                    DrawTextureEx(SoulTexture, pos, 0, 0.333, RED);
                    DrawTextureEx(SoulTexture, pos, 0, 0.333, RED);
                    DrawTextureEx(SoulTexture, pos, 0, 0.333, MAROON);
                }else{
                    DrawTextureEx(SoulTexture, pos, 0, 0.333, RED);
                }
            }
            // Projectiles
            for(int i = 0; i < projX.size(); i++){
                if(projTIMER[i] <= 0){
                    continue;
                }
                if(projTYPE[i] == "fireball"){
                    DrawCircle(projX[i], projY[i], 10, WHITE);
                }
                if(projTYPE[i] == "ember"){
                    DrawCircle(projX[i], projY[i], 10, WHITE);
                }
                if(projTYPE[i] == "slash"){
                    if(projDELAY[i] > 0){
                        if(projSX[i] < 15){
                            projSX[i] += (20-projSX[i])/6;
                            if(projSY[i]){
                                DrawCircle(340, 100, projSX[i], ORANGE);
                            }else{
                                DrawCircle(340, 100, projSX[i], SKYBLUE);
                            }
                        }
                    }else{
                        if(projSY[i]){
                            DrawRectangle(projX[i]-75, projY[i]-100, 150, 200, ORANGE);
                        }else{
                            DrawRectangle(projX[i]-75, projY[i]-100, 150, 200, SKYBLUE);
                        }
                    }
                }
            }
            // Draw Health Bar;
            DrawRectangle(320-playerMAX_HP, 440, 2*playerMAX_HP, 20, RED);
            if(playerHP > 0){
                DrawRectangle(320-playerMAX_HP, 440, 2*playerHP, 20, YELLOW);
            }
        EndDrawing();
        UpdateMusicStream(music);
    }
    return true;
}


bool menu(){
    Texture2D options[3];
    Image img;
    img = LoadImage("../art/B1.png");
    options[0] = LoadTextureFromImage(img);
    img = LoadImage("../art/B2.png");
    options[1] = LoadTextureFromImage(img);
    img = LoadImage("../art/B3.png");
    options[2] = LoadTextureFromImage(img);
    UnloadImage(img);

    bool keys[3] = {0, 0, 0};
    char pick = 0;
    while( !WindowShouldClose() ){
        if( IsWindowResized() ){
            windowW = GetScreenWidth();
            windowH = GetScreenHeight();
        }

        // Inputs
        keys[0] = IsKeyPressed(KEY_Z);
        keys[1] = IsKeyPressed(KEY_UP);
        keys[2] = IsKeyPressed(KEY_DOWN);

        if(keys[0]){
            DrawRectangle(20, 20, 600, 200, BLACK);
            DrawRectangle(100, 253+pick*45, 50, 50, BLACK);
            for(int i = 0; i < 3; i++){
                DrawRectangle(150, 250+i*45, 150, 30, BLACK);
            }
            for(int i = 0; i < 3; i++){
                UnloadTexture(options[i]);
            }
            return false;
        }
        if(keys[1] - keys[2]){
            DrawRectangle(100, 253+pick*45, 50, 50, BLACK);
            pick -= keys[1]-keys[2];
            pick = (pick+3)%3;
        }

        BeginDrawing();
        {
            //Clean
            DrawRectangle(20, 20, 600, 200, BLACK);
            for(int i = 0; i < 3; i++){
                DrawRectangle(150, 250+i*45, 150, 30, BLACK);
            }

            // Logo
            Vector2 pos = {320-300, 20};
            DrawTextureEx(LogoTexture, pos, 0, 0.4, WHITE);

            // Options
            for(int i = 0; i < 3; i++){
                pos = {150, 250 + i*45};
                if(pick == i){
                    DrawTextureEx(options[i], pos, 0, 0.25, YELLOW);
                }else{
                    DrawTextureEx(options[i], pos, 0, 0.25, WHITE);
                }
            }

            // Soul
            pos = {100, 253 + pick*45};
            DrawTextureEx(SoulTexture, pos, 0, 0.5, RED);
        }
        EndDrawing();
    }
    DrawRectangle(20, 20, 600, 200, BLACK);
    DrawRectangle(100, 253+pick*45, 50, 50, BLACK);
    for(int i = 0; i < 3; i++){
        DrawRectangle(150, 250+i*45, 150, 30, BLACK);
    }
    for(int i = 0; i < 3; i++){
        UnloadTexture(options[i]);
    }
    return true;
}


bool cutscene(){
    Texture2D bg, enemy;
    Image img;
    img = LoadImage("../art/AreaBright.png");
    bg = LoadTextureFromImage(img);
    img = LoadImage("../art/EnemyOverworld.png");
    enemy = LoadTextureFromImage(img);
    UnloadImage(img);
    Font fnt;
    fnt = GetFontDefault();
    uint timer = 0;
    uint timerEnd = 65;
    unsigned char lnSplit = 99;
    unsigned char ln2Split = 99;
    unsigned char num = 1;
    bool buttons[2] = {0, 0};
    while( !WindowShouldClose() ){

        buttons[0] = IsKeyPressed(KEY_Z);
        buttons[1] = IsKeyPressed(KEY_X);

        if(buttons[1]){
            timer = 10000;
        }else{
            ++timer;
        }
        if(buttons[0] && timer > timerEnd){
            timer = 0;
            switch(num){
                case 1:
                timerEnd = 65;
                lnSplit = 99;
                ln2Split = 99;
                break;
                case 2:
                timerEnd = 155;
                lnSplit = 25;
                ln2Split = 99;
                break;
                case 3:
                timerEnd = 270;
                lnSplit = 25;
                ln2Split = 43;
                break;
                case 4:
                timerEnd = 90;
                lnSplit = 25;
                ln2Split = 99;
                break;
                case 5:
                timerEnd = 170;
                lnSplit = 24;
                ln2Split = 99;
                break;
                case 6:
                timerEnd = 125;
                lnSplit = 99;
                ln2Split = 99;
                break;
                case 7:
                    timerEnd = 65;
                    lnSplit = 99;
                    ln2Split = 99;
                    DrawRectangle(0, 0, 680, 480, BLACK);
                    UnloadFont(fnt);
                    UnloadTexture(bg);
                    UnloadTexture(enemy);
                    return false;
                break;
                case 8:
                timerEnd = 155;
                lnSplit = 25;
                ln2Split = 99;
                break;
                case 9:
                timerEnd = 155;
                lnSplit = 25;
                ln2Split = 99;
                break;
            }
            ++num;
        }

        char ln1[75] = {'H', 'e', 'l', 'l', 'o', ' ', 'h', 'u', 'm', 'a', 'n', '.'};
        char ln2[75] = {'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 'y', 'o', 'u', 'r', ' ', 'e', 'n', 'd', '.'};
        char ln3[75] = {'I', ' ', 'h', 'a', 'v', 'e', ' ', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 't', 'a', 'k', 'e', ' ', 'y', 'o', 'u', 'r', ' ', 's', 'o', 'u', 'l', '.'};
        char ln4[75] = {'D', 'i', 'd', ' ', 'y', 'o', 'u', ' ', 'r', 'e', 'a', 'l', 'l', 'y', ' ', 't', 'h', 'i', 'n', 'k', ' ', 'y', 'o', 'u', ' ', 'c', 'o', 'u', 'l', 'd', ' ', 's', 'i', 'n', ' ', 'w', 'i', 't', 'h', 'o', 'u', 't', ' ', 'c', 'o', 'n', 's', 'e', 'q', 'u', 'e', 'n', 's', 'e', 's', '?'};
        char ln5[75] = {'H', 'a', ' ', 'h', 'a', ' ', 'f', 'u', 'n', 'n', 'y', ',', ' ', 'k', 'i', 'd', '.'};
        char ln6[75] = {'Y', 'o', 'u', ' ', 'a', 'r', 'e', ' ', 't', 'o', 'o', ' ', 'f', 'a', 'r', '-', 'g', 'o', 'n', 'e', ' ', 't', 'o', ' ', 'b', 'e', ' ', 's', 'a', 'v', 'e', 'd', '.'};
        char ln7[75] = {'E', 'n', 'j', 'o', 'y', ' ', 'y', 'o', 'u', 'r', ' ', 't', 'i', 'm', 'e', ' ', 'i', 'n', ' ', 'H', 'E', 'L', 'L', '.'};
        char ln8[75] = {'I', ' ', 'h', 'a', 'v', 'e', ' ', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 't', 'a', 'k', 'e', ' ', 'y', 'o', 'u', 'r', ' ', 's', 'o', 'u', 'l', '.'};
        char ln9[75] = {'I', ' ', 'h', 'a', 'v', 'e', ' ', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 't', 'a', 'k', 'e', ' ', 'y', 'o', 'u', 'r', ' ', 's', 'o', 'u', 'l', '.'};
        std::string write = "";
        for(int i = 0; i < timer/4 && i < 75; i++){
            switch(num){
                case 1:
                write += ln1[i];
                break;
                case 2:
                write += ln2[i];
                break;
                case 3:
                write += ln3[i];
                break;
                case 4:
                write += ln4[i];
                break;
                case 5:
                write += ln5[i];
                break;
                case 6:
                write += ln6[i];
                break;
                case 7:
                write += ln7[i];
                break;
                case 8:
                write += ln8[i];
                break;
                case 9:
                write += ln9[i];
                break;
            }
        }
        char txt[50] = "";
        char txt2[50] = "";
        char txt3[50] = "";
        for(int i = 0; i < 75; i++){
            if(i >= ln2Split){
                txt3[i-ln2Split] = write[i];
            }
            else if(i >= lnSplit){
                txt2[i-lnSplit] = write[i];
            }else{
                txt[i] = write[i];
            }
        }
        BeginDrawing();
        {
            DrawTextureEx(bg, {0,0}, 0, 0.5, WHITE);
            DrawTextureEx(enemy, {195,125}, 0, 0.4, WHITE);
            DrawRectangle(20, 310, 600, 150, WHITE);
            DrawRectangle(25, 315, 590, 140, BLACK);

            DrawText(txt, 50, 325, 40, WHITE);
            if(timer/4 >= lnSplit){
                DrawText(txt2, 50, 365, 40, WHITE);
            }
            if(timer/4 >= ln2Split){
                DrawText(txt3, 50, 405, 40, WHITE);
            }
        }
        EndDrawing();
    }
    UnloadFont(fnt);
    UnloadTexture(bg);
    UnloadTexture(enemy);
    return true;
}


bool battleCutscene(){
    Font fnt;
    fnt = GetFontDefault();
    uint timer = 0;
    uint timerEnd = 170;
    unsigned char lnSplit = 12;
    unsigned char ln2Split = 31;
    unsigned char num = 1;
    char ln1[99] = {'*',' ', 'A', ' ', 's', 't', 'r', 'a', 'n', 'g', 'e', ' ', 't', 'w', 'i', 'l', 'i', 'g', 'h', 't', ' ', 'f', 'i', 'l', 'l', 's', ' ', 't', 'h', 'e', ' ', 'a', 'r', 'e', 'a', '.'};
    char ln2[99] = {'*', ' ', 'F', 'l', 'a', 'm', 'e', 's', ' ', 's', 'u', 'r', 'r', 'o', 'u', 'n', 'd', ' ', 'y', 'o', 'u', '.'};
    char ln3[99] = {'*', ' ', 'I', 't', ' ', 's', 'e', 'e', 'm', 's', ' ', 'y', 'o', 'u', 'r', ' ', 'l', 'i', 'f', 'e', ' ', 'i', 's', ' ', 'c', 'o', 'm', 'i', 'n', 'g', ' ', 't', 'o', ' ', 'a', 'n', ' ', 'e', 'n', 'd', '.'};
    char ln4[99] = {'*', ' ', 'D', 'e', 's', 'p', 'i', 't', 'e', ' ', 't', 'h', 'i', 's', ',', ' ', 'y', 'o', 'u', ' ', 'r', 'e', 'm', 'a', 'i', 'n', ' ', 'H', 'O', 'P', 'E', 'F', 'U', 'L', 'L', '.'};
    char ln5[99] = {'H', 'a', ' ', 'h', 'a', ' ', 'f', 'u', 'n', 'n', 'y', ',', ' ', 'k', 'i', 'd', '.'};
    char ln6[99] = {'Y', 'o', 'u', ' ', 'a', 'r', 'e', ' ', 't', 'o', 'o', ' ', 'f', 'a', 'r', '-', 'g', 'o', 'n', 'e', ' ', 't', 'o', ' ', 'b', 'e', ' ', 's', 'a', 'v', 'e', 'd', '.'};
    char ln7[99] = {'E', 'n', 'j', 'o', 'y', ' ', 'y', 'o', 'u', 'r', ' ', 't', 'i', 'm', 'e', ' ', 'i', 'n', ' ', 'H', 'E', 'L', 'L', '.'};
    char ln8[99] = {'I', ' ', 'h', 'a', 'v', 'e', ' ', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 't', 'a', 'k', 'e', ' ', 'y', 'o', 'u', 'r', ' ', 's', 'o', 'u', 'l', '.'};
    char ln9[99] = {'I', ' ', 'h', 'a', 'v', 'e', ' ', 'c', 'o', 'm', 'e', ' ', 't', 'o', ' ', 't', 'a', 'k', 'e', ' ', 'y', 'o', 'u', 'r', ' ', 's', 'o', 'u', 'l', '.'};
    while( !WindowShouldClose() ){

        if(timer > timerEnd){
            timer = 0;
            switch(num){
                case 1:
                timerEnd = 140;
                lnSplit = 18;
                ln2Split = 99;
                break;
                case 2:
                timerEnd = 200;
                lnSplit = 15;
                ln2Split = 30;
                break;
                case 3:
                timerEnd = 240;
                lnSplit = 15;
                ln2Split = 27;
                break;
                case 4:
                    UnloadFont(fnt);
                    return false;
                timerEnd = 90;
                lnSplit = 25;
                ln2Split = 99;
                break;
                case 5:
                timerEnd = 170;
                lnSplit = 24;
                ln2Split = 99;
                break;
                case 6:
                timerEnd = 125;
                lnSplit = 99;
                ln2Split = 99;
                break;
                case 7:
                    timerEnd = 65;
                    lnSplit = 99;
                    ln2Split = 99;
                    DrawRectangle(0, 0, 680, 480, BLACK);
                    UnloadFont(fnt);
                    return false;
                break;
                case 8:
                timerEnd = 155;
                lnSplit = 25;
                ln2Split = 99;
                break;
                case 9:
                timerEnd = 155;
                lnSplit = 25;
                ln2Split = 99;
                break;
            }
            ++num;
        }

        // Get correct line.
        std::string write = "";
        for(int i = 0; i < timer/4 && i < 75; i++){
            switch(num){
                case 1:
                write += ln1[i];
                break;
                case 2:
                write += ln2[i];
                break;
                case 3:
                write += ln3[i];
                break;
                case 4:
                write += ln4[i];
                break;
                case 5:
                write += ln5[i];
                break;
                case 6:
                write += ln6[i];
                break;
                case 7:
                write += ln7[i];
                break;
                case 8:
                write += ln8[i];
                break;
                case 9:
                write += ln9[i];
                break;
            }
        }

        // Move text to arrays.
        char txt[50] = "";
        char txt2[50] = "";
        char txt3[50] = "";
        for(int i = 0; i < 75; i++){
            if(i >= ln2Split){
                txt3[i-ln2Split] = write[i];
            }
            else if(i >= lnSplit){
                txt2[i-lnSplit] = write[i];
            }else{
                txt[i] = write[i];
            }
        }

        BeginDrawing();
        {
            // Enemy
            {
                Vector2 pos = {320-312.5/3, 0};
                Vector2 dim = {500/3, 200};
                DrawTextureEx(EnemyTexture, pos, 0, 0.333, WHITE);
            }

            // Battle Box
            DrawRectangle(boxStartX - boxWallSize , boxStartY - boxWallSize , boxEndX - boxStartX +  2*boxWallSize , boxEndY - boxStartY + 2*boxWallSize , WHITE);
            DrawRectangle(boxStartX, boxStartY, boxEndX - boxStartX, boxEndY - boxStartY, BLACK);

            // Health Bar
            DrawRectangle(320-playerMAX_HP, 440, 2*playerMAX_HP, 20, YELLOW);

            // Text
            DrawText(txt, 135, 210, 40, WHITE);
            if(timer/4 >= lnSplit){
                DrawText(txt2, 135, 255, 40, WHITE);
            }
            if(timer/4 >= ln2Split){
                DrawText(txt3, 135, 300, 40, WHITE);
            }
        }
        EndDrawing();
        ++ timer;
    }
    UnloadFont(fnt);
    return true;
}



int main(){
    srand(time(NULL));
    openWindow();
    InitAudioDevice();
    music = LoadMusicStream("../art/Undertale Yellow OST_126 - Final Encounter - Fight Part.mp3");
    music.looping = false;
    img = LoadImage("../art/HeartSoul.png");
    SoulTexture = LoadTextureFromImage(img);
    UnloadImage(img);
    img = LoadImage("../art/EnemySprite.png");
    EnemyTexture = LoadTextureFromImage(img);
    UnloadImage(img);
    img = LoadImage("../art/SoulLogo.png");
    LogoTexture = LoadTextureFromImage(img);
    UnloadImage(img);
    
    while(/*! menu()*/ true ){
        setup();
        /*
        if( cutscene() ){
            break;
        }
        */
        if( battleCutscene() ){
            break;
        }
        if( game() ){
            break;
        }
    }

    UnloadTexture(SoulTexture);
    UnloadTexture(EnemyTexture);
    UnloadTexture(LogoTexture);
    closeWindow();
    UnloadMusicStream(music);
    CloseAudioDevice();
    return 0;
}
