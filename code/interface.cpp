#include "interface.h"

int windowW = 640;
int windowH = 480;

bool openWindow(){
    InitWindow(windowW, windowH, "Undertale Lost Soul");
    SetWindowMinSize(120, 90);
    SetWindowMaxSize(GetMonitorWidth(GetCurrentMonitor()), GetMonitorHeight(GetCurrentMonitor()));
    SetTargetFPS(50);
    return 0;
}


bool closeWindow(){
    CloseWindow();
    return 0;
}
