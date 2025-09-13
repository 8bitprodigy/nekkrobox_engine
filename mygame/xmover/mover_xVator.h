

#pragma once



class xVator : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xVator(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);


  void onStandAdv(int uid);


public:
  void updateFrame(void);

};//xVator

REG_ACT_FOR_LOAD(xVator)

xVator::xVator(void)
{
  remFlag(FR_USEABLE);

}//ctor

void 
xVator::onKilled(void)
{

}//onkilled

void 
xVator::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xVator::gotUsed(int uid)
{ 
  //open = (open == 1) ? 0 : 1;
  //animDone = false; 

}//gotused


void 
xVator::onStandAdv(int uid)
{
  if (uid != playerId) { return; }

  if (open == 1)
  { animDone = false; wait = 0; }

  //gameSoundName("vatormove", 0.5f);

  wait = 0;

  reload += 1;
  if (reload < 20) { return; }
   reload = 0;

  if (animDone)
  { gameSound3Owner("vatormove", id, cx,cy,cz, 1.0f, false);  }
  

  if (curFrame >= path.numNode) { return; }

  open = 1;
  animDone = false;

}//onstandadv

/*
class xDebMesh : public xActor
{
public:
  void update(void) { hp -= 1; if (hp<=0){dead=true;} }
};//xdebmesh
*/

void 
xVator::onBumpAdv(int aid)
{
  //tricky 
  //vators by default
  //not allow someone going below them
  // think of the doom12 elevators
  //for now these vators just go through you
  //if you stand in their way

  //if (animDone) { return; }
 // open = 1;
 // animDone = false; 

  if (aid != playerId) { return; }

  //gamex::xVec3f co;


  xActor * a;
  a = getAct(aid);
  if (a == 0) { return; }
  //printf("%d pos y %0.2f  colob norm y %0.2f \n", gt, a->pos.y, colob.lastNorm.y);

  /*
  xChunk * xc;
  xc = addGlobChunkSpark(colob.pos.x, colob.pos.y, colob.pos.z);
  xc->vel = 0;
  */
  /*
  xActor * xa;
  xa = new xDebMesh();
   xa->cx = colob.pos.x;
   xa->cy = colob.pos.y;
   xa->cz = colob.pos.z;
   xa->hp = 10;
   xa->xrad = 128;
   xa->zrad = 128;
  addAct(xa);

*/
 // if (a->pos.y > colob.colPos.y) { return; }

  //todo -- this wont work sloped vator bottom
  // update also doesnt work if the vator top is below the player center
  //if (abs(colob.lastNorm.y) < 0.3f) { return; }

  //linetest into self from actor position center
  if (lineTest(a->pos.x, a->pos.y, a->pos.z,   
    a->pos.x, a->pos.y+a->yrad, a->pos.z, 16.0f, 0) == false)
  { return; }

    
  if (open == 0 && animDone == false)
  { wait = 0; open = 1; }

}//onbump

void
xVator::updateFrame(void)
{
  if (open == 1)
  {
    wait += 1; 
    if (wait>waitTime) 
    {
      wait = 0; open = 0; animDone = false;
      gameSound3Owner("vatormove", id, cx,cy,cz, 1.0f, false);
    }
  }//endif

  if (path.numNode<=0){return;}
  if (animDone) { return; } 
  if (wait > gt) { return; }

  if (open == 0) 
  { curFrame -= speed;  
    if (curFrame <= 0.0f) 
    { 
      stopSoundOwner(id);
      gameSound3Name("vatorstop", cx,cy,cz, 1.0f);
      curFrame = 0.0f; animDone = true;
    
    }
  }
  else if (open == 1)
  {
   curFrame += speed;
   if (curFrame >= path.numNode)
   { 
     
     if (stopSoundOwner(id))
     { gameSound3Name("vatorstop", cx,cy,cz, 1.0f); }
     curFrame = path.numNode - 1; animDone = true;
   }
  }//endif

}//updateframe


