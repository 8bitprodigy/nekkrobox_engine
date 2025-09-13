

#pragma once


//flare for moving objects
//with dynamic light 


class xMetroLight : public xGlued
{
public:
  bool result; //temp, not saved
public:
  xMetroLight(void);
  void init(void);
  void render(void);


};//xMetroLight

REG_ACT_FOR_LOAD(xMetroLight)


xMetroLight::xMetroLight(void)
{
  drawPass = DP_ADD;
}//ctor



void 
xMetroLight::init(void)
{
  xLight * a;
  a = new xLight();
   a->ownerid = id;
   a->xrad = 512.0f;
  addAct(a);
}//init


void 
xMetroLight::render(void)
{

 //if (isVisible(cx,cy,cz, 512.0f)==false) {  rgba[3] = 0.0f; return; }

 //glDisable(GL_CULL_FACE);
  xActor::render();

  xFlare * a;
   a = addFlare(cx,cy,cz, 1.0f , &result);
   a->spec = -1;
   //only test 

   if (result) 
   { rgba[3] += 0.1f; 
    if (rgba[3]>1.0f){rgba[3]=1.0f;} 
   }
   else { 
    rgba[3] -= 0.1f;
    if (rgba[3]<0.0f) {rgba[3]=0.0f;}
   }//endif

   if (rgba[3] <= 0.0f) { return; }

    glPushAttrib(GL_DEPTH_BUFFER_BIT);
     glDisable(GL_DEPTH_TEST);
      glColor4f(rgba[0],rgba[1],rgba[2],rgba[3]);
       xSprite * xs; 
        xs = getSpr("spark"); if (xs==0){return;}
        setSkin(xs->skin);
        drawCamSprRect(sprMat,  xs, cx,cy,cz, 64,64, 0.0f);
    glPopAttrib();
 
}//render



