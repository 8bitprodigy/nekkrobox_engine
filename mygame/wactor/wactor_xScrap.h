

#pragma once




static xActor * scrapMove(xActor * a, float rad)
{
  gamex::xVec3f pn;  gamex::xVec3f p0, p1;
  float dot;
  xColOb * ob; ob = &wob;

  p0.setValue(a->cx,a->cy,a->cz);
  p1.setValue(a->cx+a->vx,a->cy+a->vy,a->cz+a->vz);

  xActor * b; xActor * dc; dc = 0;
  b = getActLineExt(&p0, &p1, rad, a->id, -1, FR_MOVER, -1,  0);

  if (b != 0) { ob = b->getColob();   if (ob == 0) { ob = &wob;  } }
 
  if (ob->bHit)
  {
    dot = a->vx * ob->lastNorm.x+  
          a->vy * ob->lastNorm.y + 
          a->vz * ob->lastNorm.z;
    dot *= -2.0f;
    a->vx += (ob->lastNorm.x * dot);
    a->vy += (ob->lastNorm.y * dot);
    a->vz += (ob->lastNorm.z * dot);        
    a->wallhit |= 1;
    a->wallhit |= 128;
    
  }//endif

  return 0;
}//bouncemove

class xScrap : public xActor
{
public:
  xMdx4 * mesh;
  int inWater;
public:
  void setExtra(xSaveInfo * xs);
public:
  xScrap(void);
  void init(void);
  void update(void);
  void render(void);
  bool handCol(xActor * a);
  void onPush(float ax, float ay, float az);
  void gotImp(float ax, float ay, float az);

};//xScrap

REG_ACT_FOR_LOAD(xScrap)

void xScrap::onPush(float ax, float ay, float az)
{
  cx = ax; cy = ay; cz = az;
  asleep = false;
}//onpush

xScrap::xScrap(void)
{

  wstr = "scrap";
//  wstr ="spark";  drawPass = 3;
//    flags |= FR_SHOOTABLE;
   crad = 16.0f;
   //yrad=zrad= xrad = crad * 2;
   
   yrad=zrad= xrad = 64.0f;

   hp = 1.0f;
   hp = 3.0f;

    onMoverId =-999;   
  
    matter = 1;

    
    
}//ctor
  
void
xScrap::init(void)
 {
   mesh = getMeshByName(wstr);
   if (mesh==0){dead=true; return;}
   if (skin<=0){ skin = mesh->skin; }

 }//init

void 
xScrap::setExtra(xSaveInfo * xs)
{
  xs->setInt("inWater", inWater);
  xs->setMdxPtr("mesh", &mesh);
}//setextra


void 
xScrap::gotImp(float ax, float ay, float az)
{ vx+=ax;vy+=ay;vz+=az; asleep = false; }






void 
xScrap::update(void)
{
  cx+=vx; cy+=vy;cz+=vz;

  /*
  if ((gt+id)%4==0)
  {
    xPart * p;
      p = wpart.addPartSpr(getSpr("smoke5"), cx,cy,cz,vx*0.1f,vy*0.1,vz*0.1f);
      p->rgba[0]=0;
      p->rgba[1]=0;
      p->rgba[2]=0;
      p->rgba[3]=hp>1.0f?1.0f:hp;
      p->fade = 0.02f;
      p->ang = mrand.getRand()*6.28f;
      p->grow=0.03f;
      p->scale = 0.3f + mrand.getRand()*0.33f;
  }//endif
*/

  float ms;
  //vy-=0.2f;
  vy -= 0.05f;
  
  ms=0.997f; vx*=ms; vy*=ms; vz*=ms;

  wallhit = 0;
  xActor * a;
  a = scrapMove(this, crad);
  //if (a!=0) { a->rgba[0] = rgba[0]*0.5; a->rgba[1] =rgba[1]*0.5; a->rgba[2] =rgba[2]*0.5; }

  pos.setValue(cx,cy,cz);
  if (cy < wmap.min.y - 512) { dead=true; return; }



      if ( (inWater == 0 && isWaterAt(cx+vx,cy+vy,cz+vz))
        || (inWater == 1 && isWaterAt(cx+vx,cy+vy,cz+vz)==false) )
    {
       float t;
       if (inWater == 1)
       {t = getWaterHeightAt(cx, cy, cz);}
       else { t = getWaterHeightAt(cx+vx,cy+vy, cz+vz); }

       t = (t - cy) / ((cy+vy) - cy);
       waterFx(cx+vx*t, cy+vy*t, cz+vz*t);
       inWater = inWater == 1 ? 0 : 1;
    }//endif

    if (inWater == 1)
    { vy+=0.21f;  vy *=0.98f; vx*=0.91f; vz*=0.91f; }


  if (wallhit > 0) {  ms=0.5f; vx*=ms; vy*=ms; vz*=ms;   }
 // if (wallhit > 0) {  ms=0.85f; vx*=ms; vy*=ms; vz*=ms;   }

//  ori.ballRot(vx, vz, crad * 2.0f);
  ori.ballRot(vx, vz, crad * 2.0f);
  ori.normalise();

//  hp -= 0.01f; if (hp<=0.0f){ dead = true; return; }
  hp -= 0.03f; if (hp<=0.0f){ dead = true; return; }
  if (hp<=1.0f) { drawPass = 1; }

  /*
  if (drawPass != 0)
  { hp -= 0.01f; if (hp<=0.0f){ dead = true; return; } }

  float d; 
  d = getMagx3(vx,vy,vz);
  if (drawPass == 0 && d<0.1)
  { reload +=1; if (reload>30) { asleep = true; flags |= FR_SHOOTABLE; } }
*/

}//update


 bool 
 xScrap::handCol(xActor * a) 
 {
   return true;
 }//handcol


 void 
  xScrap::render(void)
 { 
  // if (isVisible(cx,cy,cz, xrad)==false) { return; }

   //updateColor();

//   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, asleep ? 0 : 1, 1.0f);  }
   //if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 1.0f);  }

  // if (mesh == 0) { xActor::render(); return; }
   setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], hp);
   // glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], hp);
     // drawCamSpr(getSpr(wstr),cx,cy,cz, 16.0f, ang);
//    if (mesh!=0){ drawMesh(mesh, cx,cy,cz, &ori, 1.0f); }
    if (mesh!=0){ drawMesh(mesh, cx,cy,cz, &ori, scale); }

  if (bDebug && isKeyDown(KEY_G)) 
  {
    glColor3f(1,1,1);  setSkin(0);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

 }//render

