

#pragma once

//put this somewhere in 2D drawing part 
void handGameOver(void)
{
  static int defTime = 0;
  xActor * m;
  m = getAct(playerId);
  if (m==0){return;}

  //player was defeated NOT
 if (m->defeat == false) { defTime = 0; return; }


 defTime += 1;
 
  setSkin(0); glColor4f(1.0f,0,0,0.5f); 
    xDraw::fillRect(sleft-1,0-1, sright-sleft+2,480+2); 
 
  if (defTime > 60 && holdFire == 1)
  {
    holdFire = 3;
    defTime = 0;

    restartMap();
    return;
  }//endif
  
  
  
}//handgameover


