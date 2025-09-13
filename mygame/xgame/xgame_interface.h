

#pragma once

//reset
void resetPowerUps(void) {}
void setGameItem(xSaveInfo * xs) {}


//update only
void handSelectGun(void);
extern void handFireGun(void);

//update the 3D game gun
extern void updateGameGun(void);
extern void resetHudGun(void);   

extern void updateAnimSkin(void);   

extern void setGameGun(xSaveInfo * xs);

//draw 
extern void drawGameGun(void);
extern void drawGameHud(void);

//draw and update
void handGameOver(void);

 #include "xgame/game_global.h"
 #include "xgame/game_pickup.h"


