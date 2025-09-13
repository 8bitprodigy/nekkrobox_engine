

#pragma once




extern xActor * addDecal(float ax, float ay, float az,  float bx, float by, float bz, float r, bool perm); 
extern xActor * gibMove(xActor * a, float rad, int decal);


class xBlood : public xActor
{
public:
  xBlood(void);
  void init(void);
  void update(void);
  void render(void);

};//xBlood

REG_ACT_FOR_LOAD(xBlood)

xBlood::xBlood(void)
{
   crad = 9.0f;
   yrad=zrad= xrad = crad * 2;
    hp = 1.0f;
    
    skin = 23;
    drawPass = 1;

    rgba[0] = 0.23f;       
    rgba[1] = 0.99f;      
    rgba[2] = 0.03f;
}//ctor
  
void
xBlood::init(void)
 {

 }//init



void 
xBlood::update(void)
{
  cx+=vx; cy+=vy;cz+=vz;

  float ms;
  vy-=0.2f;
  ms=0.99f; vx*=ms; vy*=ms; vz*=ms;

  wallhit = 0;

  xActor * a;
  a = gibMove(this, crad, 20);
  if (a!=0) { a->rgba[0] = rgba[0]*0.5; a->rgba[1] =rgba[1]*0.5; a->rgba[2] =rgba[2]*0.5; }


  if (wallhit > 0)
  {  ms=0.5f; vx*=ms; vy*=ms; vz*=ms; dead= true;  }


}//update


extern void quadSprite(float ax, float ay, float az, float r, float ang);

 void 
  xBlood::render(void)
 { 
   if (isVisible(cx,cy,cz, xrad)==false) { return; }

  //  addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 1.0f);  

   setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    quadSprite(cx,cy,cz, crad, ang);
   

 }//render
