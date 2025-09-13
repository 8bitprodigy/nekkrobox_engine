

#pragma once


class xSparkChunk : public xActor
{
public:
  xVecChunk vecChunk;
public:
  void setExtra(xSaveInfo * xs);
public:
  xSparkChunk(void);
  void init(void);
  void update(void);
  void render(void);

};//xSparkChunk

REG_ACT_FOR_LOAD(xSparkChunk)

xSparkChunk::xSparkChunk(void)
{
  xrad=yrad=zrad=64;
  cmd = 64; //numchunk

  drawPass = 3;
  skin = 33; //spark 
  ma = -2.0f; //-1.1f; //dot for bounce
  gy = -0.3f; //grav
}//ctor
  
void 
xSparkChunk::setExtra(xSaveInfo * xs)
{
  if (xs->isLoadMode())
  {  vecChunk.init(cmd); }
  xs->setVecChunk("vecChunk", &vecChunk);
}//setextra


void xSparkChunk::init(void)
{
  if (cmd<4){cmd=4;}
  if (cmd>256){cmd=256;}
  vecChunk.init(cmd);
  int n; int i;
  n = vecChunk.maxChunk;
  for (i=0;i<n;i+=1)
  {
    xChunk * a;
    a = vecChunk.addChunk();
     a->pos.setValue(cx,cy,cz);
     a->vel.x = mrand.getRand2()*mx+vx*mrand.getRand();
     a->vel.y = mrand.getRand2()*my+vy*mrand.getRand();
     a->vel.z = mrand.getRand2()*mz+vz*mrand.getRand();
     a->rgba[0] = rgba[0];
     a->rgba[1] = rgba[1];
     a->rgba[2] = rgba[2];
     a->rgba[3] = rgba[3]; 
     a->size = 12+mrand.getRand()*5;
     a->rad = a->size;
     a->hp = 250.0f;
     a->fade = 0.008f + mrand.getRand()*0.015f;
  }//nexti
}//init

void 
xSparkChunk::update(void)
{

 if (ma < 0.0f) { vecChunk.updateChunk(ma, gy); }
 else { vecChunk.updatePart(gy); } 
 if (vecChunk.numChunk <= 0) { dead = true; }
 
}//update

void 
xSparkChunk::render(void)
{

  setSkin(skin);
    vecChunk.renderChunk();

  if (bDebug && isKeyDown(KEY_G))
  {

  //  xActor::render();
    setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
     glColor4f(1, 1, 1, 1);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

}//render

