

#pragma once


//bone id for turning
//todo -- load from model
#define SCAM_YTURN 1
#define SCAM_PTURN 2


class xSecCam : public xActor
{
public:
  xAnimObj * obj;
  xSkel mySkel;
public:
  void setExtra(xSaveInfo * xs);
public:
  xSecCam(void);
  void init(void);
  void update(void);
  void render(void);

  void advHit(float d, int aid, int mid);
public:
  void updateSkel(void);
};//xSecCam

xSecCam::xSecCam(void)
{
  skin = 0;
  obj = 0;
  wstr = "camera";
  crad = 32.0f;
  xrad = crad;
  yrad = crad;
  zrad = crad;

  hp = 50.0f;

  drawOffy = yrad;

  flags = FR_NOMOVE;
  flags = FR_SHOOTABLE;
}//ctor

void 
xSecCam::setExtra(xSaveInfo * xs)
{
  xs->setAnimObjPtr("aobj", &obj);
  skin = obj->mesh.skin;
  
  if (xs->isLoadMode()) {  mySkel.copySkel(&obj->skel, false); }
  xs->setSkel("mySkel", &mySkel);

}//setextra

void 
xSecCam::init(void)
{
  cy -= drawOffy;
  pos.setValue(cx,cy,cz);

  obj = requestObj(wstr);
  if (obj == 0) { dead = true; return; }
  skin = obj->mesh.skin;
  mySkel.copySkel(&obj->skel, false);

}//init



void 
xSecCam::update(void)
{

  putInGrid();
}//update

void 
xSecCam::advHit(float d, int aid, int mid)
{
  if (hp <= 0.0f) { return; }

  hp -= d;

  if (hp <= 0.0f)
  {
    remFlag(FR_SHOOTABLE);

    xBone * xb;
      xb = mySkel.getBone(SCAM_PTURN);
      xb->scale = 0.0f;
  
    secCamExplo(pos);

     sendTagMsg(dtag, id, "open");
  }//endif

}//advHit

void 
xSecCam::updateSkel(void)
{
  //opt -- check if was updated this frame already (?)
  xSkel * skel;
  skel = &mySkel;
//  skel = &obj->skel;
   
 // obj->anim.applyFrame2(curFrame, skel); //&obj->skel);
 // if (blendTime > 0.0f) { obj->anim.blendFrame(blendFrame, skel, blendTime); }

   skel->pos = pos;
   skel->pos.y += drawOffy; // * skel->scale.y;
   skel->ori = ori;

  if (hp > 0.0f)
  {
   xBone * xb;
   xb = skel->getBone(SCAM_YTURN);
   xb->ori.reset();
   xb->ori.rotYaw( (sinf(float(gt+id)*0.01f)) );

   //todo -- need to re export 
   xb = skel->getBone(SCAM_PTURN);
   xb->ori.reset();
   xb->ori.rotPitch(-0.7f);
   // xb->ori.rotPitch(abs(sinf(float(gt)*0.1f)*0.5f)*-1.0f );
  // xb->ori.rotYaw(0.1f); //sinf(float(gt)*0.1f));
  // xb->ori.rotRoll(0.1f); //sinf(float(gt)*0.1f));
  }//endif

   skel->update();
}//updateskel

// todo
/*
void drawSkelDebug()
{
    if (bDebug && showBone == 1) //isKeyDown(KEY_G))
    {
      setSkin(0); glColor4f(1,1,0,1);
      int i; xBone * xb; float m[16];
      for (i=0;i<mySkel.numBone;i+=1)
      {
        xb = &mySkel.vecBone[i];
        float s;
        s = xb->wscale.x;

        if (xb->dmgTime > gt)
        { glColor4f(1,1,0,1); }
        else  {glColor4f(0,0,0,1); } 
    
        glPushMatrix(); 
          xb->wori.setMatrix(m);
          glTranslatef(xb->wpos.x, xb->wpos.y, xb->wpos.z);
          glMultMatrixf(m);
          xDraw::drawCube2(xb->min.x*s, xb->min.y*s, xb->min.z*s,
             xb->max.x*s, xb->max.y*s, xb->max.z*s);
        glPopMatrix();

      }//nexti
    }//endi
}
*/


void 
xSecCam::render(void)
{
  if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }


  if (debugView)
  {
   //setSkin(0); glColor4f(1,1,1,1);
   //xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

  updateSkel();

   xSkel * xs;
   xs = &mySkel;
 
   if (obj->skel.numVert > 1)
    {
        //prob -- skin needs a different linetest..
        int num;
          num = xs->numVert;
          if (num>MAXSKELVERT) { num = MAXSKELVERT; } //todo -- use define
          xs->applySkin(tempVert, num);
          xs->applyNorm(tempNorm, num);
        
    
        setSkin(skin);
          glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);

        enableLight();
          drawMesh(&obj->mesh, 0,0,0, 0, 1.0f, tempVert, tempNorm);             
        disableLight();
    }//endif

}//render

