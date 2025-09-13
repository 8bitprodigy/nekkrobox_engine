

#pragma once


class xSmokeBox : public xActor
{
public:
 void update(void);
 void render(void);

};//xSmokeBox

REG_ACT_FOR_LOAD(xSmokeBox)

void xSmokeBox::update(void)
{
  //~80-100 particles with these settings 
  //todo adjust for size
  if ((gt+id)%5!=0){ return; }
  if (isVisible(cx, cy, cz, xrad)==false) { return; }

  xChunk * xc; 
    xc = addGlobChunkSmoke(cx,cy,cz);
    xc->pos.x += (xrad * fxrand.getRand2()) * 2.0f;
    xc->pos.y += (yrad * fxrand.getRand2()) * 2.0f;
    xc->pos.z += (zrad * fxrand.getRand2()) * 2.0f;
    xc->size = 256.0f + fxrand.getRand()*256.0f;
    if (xc->size > yrad*2.0f) { xc->size = yrad*2.0f; }
    xc->fade = 0.0035f + fxrand.getRand()*0.0035f;;
    xc->hp = 1000.0f;
//    xc->rgba[3] = 0.35f + fxrand.getRand()*0.35f;
    xc->vel.x = fxrand.getRand2() * 0.3f;
    xc->vel.y = fxrand.getRand2() * 0.3f;
    xc->vel.z = fxrand.getRand2() * 0.3f;
    xc->spin = fxrand.getRand2()*0.015f;
    xc->rgba[3] = 2.0f; //fade in  1.0f >
    xc->alpha = 0.5f; //max alpha 
    getLmapRgba(xc->pos, xc->rgba);

}//update

void xSmokeBox::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   if (isVisible(cx, cy, cz, xrad)==false) { return; }

  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,0.5, 1, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);

}//render

