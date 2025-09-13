

#pragma once



class xCrate : public xMover
{
public:
  xCrate(void);
  void init(void);
  void gotUsed(int uid);
  void onKilled(void);
  void gotCmd(std::string str);
  void render(void);

};//xCrate

REG_ACT_FOR_LOAD(xCrate)

xCrate::xCrate(void)
{
  asleep = true;
  flags |= FR_TRIGABLE;
  flags |= FR_BLOCKVIEW;

  matter = MATTER_WOOD;

}//ctor


void
xCrate::init(void)
{
  xMover::init();

  updateColor();
  update();
}//init

void 
xCrate::onKilled(void)
{
  xMover::onKilled();

    sendTagMsg(wtag, id, "open");

/*
   xActor * a;
   a = new xBonus();
     a->cx = cx; a->cy = cy; a->cz = cz;
   addAct(a);
 */

  xChunk * xc;
  int i;
  for (i=0;i<27;i+=1)
  {
    xc  = addGlobChunkCustomSpark("nuspark",cx,cy,cz);
     
    xc->adot = -1.1f;
    xc->gy = -0.3f;

    xc->moveSpec = 1;
    xc->dec = 0.99f;

    xc->hp = 300;

    xc->rad = 7.0f + fxrand.getRand()*8.0f;
    xc->size = xc->rad;

    xc->spin = fxrand.getRand2() * 0.13f;

    xc->fade = 0.003f + fxrand.getRand()*0.01f;

    xc->vel.x = fxrand.getRand2()*13;
    xc->vel.z = fxrand.getRand2()*13;
    xc->vel.y = fxrand.getRand()*17;
  
  }//nexti

}//onkilled







void 
xCrate::gotCmd(std::string str)
{
  
  if (str == "kick") { wtag = 0; kill(); return; }
  if (str == "open") { wtag = 0; kill(); return; }

}//gotcmd

void 
xCrate::gotUsed(int uid)
{
  printf("%d gotused deco %d \n",gt, id);
  
  kill();

}//gotused

void 
xCrate::render(void)
{
  xMover::render();


}//render

