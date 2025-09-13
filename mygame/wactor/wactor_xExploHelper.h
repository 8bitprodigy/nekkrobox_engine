

#pragma once

//draw a sphere by a radius that stays for a few seconds 

class xExploHelper : public xActor
{
public:
  xMdx4 * mesh; //nosave
public:
  xExploHelper(void);
  void init(void);
  void update(void);
  void render(void);

};//xExploHelper

REG_ACT_FOR_LOAD(xExploHelper)

xExploHelper::xExploHelper(void)
{
 drawPass=3;
 mesh = 0;
 na = 8.0f;
 hp = 1.0f;
}//ctor

void 
xExploHelper::init(void)
{
  if (xrad == 0.0f) { dead=true; return; }
  crad = xrad;
  crad*=0.5f;
  yrad=zrad=xrad=xrad*0.5f;
  
}//init

void 
xExploHelper::update(void)
{

  crad += na;
  na -= 1.0f;
  if (crad<=0.0f){dead=true; return;}

   // hp+=1;
 //   if(hp>=30){dead=true;}

  hp -= 0.05f;

  
}//update


extern void drawSphere(float ax, float ay, float az, float r);
void xExploHelper::render(void)
{
  if (mesh == 0) { mesh = requestMesh("sphere"); }
  //if (isKeyDown(KEY_H)==false){return;}
  setSkin(81);
  glColor4f(1,1,1, hp);
  // drawSphere(cx,cy,cz, crad);
    glEnable(GL_TEXTURE_GEN_S); 
           glEnable(GL_TEXTURE_GEN_T);     
             glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
             glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
           glEnable(GL_NORMALIZE);
                drawMesh(mesh, cx,cy,cz,0,crad *0.015625f); //  / 64.0f);
          glDisable(GL_NORMALIZE);
      glDisable(GL_TEXTURE_GEN_S); 
      glDisable(GL_TEXTURE_GEN_T);
}//render
  