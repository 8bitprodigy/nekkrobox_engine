

#pragma once


//maybe skeletons should be seperate objects after all?



class xPuppetSkel : public xActor
{
public:
  xSkel skel;
  xMdx4 * mesh;

public:
  //float walkFrame;

   float startFrame;
   float repFrame;
   float endFrame;
   float animSpeed;
   float animBlend;
   
   float alertBlend; 
   bool noBlend;
   bool alert;

   int legFlag;
   int spineBone;

   float walkStart;
   float walkNum;

   
  int animSleep;
public:
  //attachment for shadows
  int vecAttId[8];
  int numAttId;
public:
  //not saved
   gamex::xVec3f * skelVert;
   gamex::xVec3f * skelNorm;
   int lastSkelGt; 
   float lastSkelFrame; 
public:
  void setExtra(xSaveInfo * xs);

public:
  xPuppetSkel(void);
  ~xPuppetSkel(void);
  void init(void);
  void update(void);
  void updateSkel(void);
  void updateBox(void);
  void render(void);

public:
  void gotImp(float ax, float ay, float az);
  void advHit(float d, int aid, int mid);
  void onKilled(void);

public:
  void setAnim(std::string name);
  void setAnimWalk(float wstart, float wnum);

  virtual void updateColor(void);

public:
  xSkel * getSkel(void);
  xMdx4 * getMesh(void);
 bool lineTest(float x0, float y0, float z0,  
   float x1, float y1, float z1, float r, xHitInfo * xh);

public:
  void shadRender(void); 
  void updateSkelVert(void);

  void setAttId(int i, int aid);

};//xPuppetSkel

REG_ACT_FOR_LOAD(xPuppetSkel)

xPuppetSkel::xPuppetSkel(void)
{
  mesh = 0;
  walkFrame = 0.0f;
  //yoff = 0;
  xrad=32; zrad=32; yrad=96.0f;

  flags = FR_SHOOTABLE;
  
  hp = 10.0f;

  startFrame = 0;
  repFrame = 0;
  endFrame = 0;
  curFrame = 0;
  animSpeed = 0;
  animBlend = 0;

  alertBlend = 0;

  animSleep = 0;

  noBlend = false;
  alert = false;
  defeat = false;
   
  legFlag = 0; //4 | 8 | 64 | 256 | 1024 | 16384;
  spineBone = 0;

  walkStart = 10.0f;
  walkNum = 20.0f;

  skelVert = 0;
  skelNorm = 0;

  wstr = "torso";
  skin = -1;
  matter =  1;

  lastSkelFrame = -1.0f;
  lastSkelGt = 0;
  
  numAttId = 0;
  int i;
  for (i=0;i<8;i+=1){vecAttId[i]=0;}

  //temp  
   legFlag = 1 | 2 | 4 | 8 | 64 | 256 | 1024 | 16384;
   spineBone =  1;
}//ctor

void 
xPuppetSkel::updateSkelVert(void)
{ 
  if (lastSkelGt == gt) { return; }
  //if (defeat && abs(lastSkelFrame-curFrame)<0.001f) { return; } 
  if (animSpeed > 0 && curFrame >= endFrame && abs(lastSkelFrame-curFrame)<0.01f ) 
  { animSleep += 1; if (animSleep>32) { return; } }  else { animSleep = 0; }
  if (skel.numVert <= 0){ return; }
  if (skelVert == 0) { skelVert = new gamex::xVec3f[skel.numVert]; }
  if (skelNorm == 0) { skelNorm = new gamex::xVec3f[skel.numVert]; }
  skel.applySkin(skelVert, skel.numVert);
  skel.applyNorm(skelNorm, skel.numVert);
  lastSkelFrame = curFrame;
  lastSkelGt = gt;
}//updatevert

xPuppetSkel::~xPuppetSkel(void)
{
  if (skelVert != 0) { delete [] skelVert; skelVert = 0; }
  if (skelNorm != 0) { delete [] skelNorm; skelNorm = 0; }
}//dtor

void 
xPuppetSkel::setExtra(xSaveInfo * xs)
{


  xs->setFloat("startFrame", startFrame);
  xs->setFloat("repFrame", repFrame);
  xs->setFloat("endFrame", endFrame);
  xs->setFloat("animSpeed", animSpeed);
  xs->setFloat("animBlend", animBlend);
  
  xs->setFloat("alertBlend", alertBlend);
  xs->setBool("noBlend", noBlend);
  xs->setBool("alert", alert);

  xs->setInt("legFlag", legFlag);
  xs->setInt("spineBone", spineBone);

  xs->setFloat("walkStart", walkStart);
  xs->setFloat("walkNum", walkNum);

  xs->setInt("numAttId", numAttId);
  xs->setInt("vecAttId0", vecAttId[0]);
  xs->setInt("vecAttId1", vecAttId[1]);
  xs->setInt("vecAttId2", vecAttId[2]);
  xs->setInt("vecAttId3", vecAttId[3]);
  xs->setInt("vecAttId4", vecAttId[4]);
  xs->setInt("vecAttId5", vecAttId[5]);
  xs->setInt("vecAttId6", vecAttId[6]);
  xs->setInt("vecAttId7", vecAttId[7]);
     
  xs->setInt("animSleep", animSleep);


  xs->setMdxPtr("mesh", &mesh);
  if (xs->isLoadMode())
  {
    if (mesh == 0) { dead=true;  return; }
    skel.copySkel(mesh->skel, false);
  }//endif
}//setextra

void 
xPuppetSkel::init(void)
{

//  mesh = getMeshByName("torso");
  mesh = getMeshByName(wstr);
  if(mesh==0){ dead=true; return;}
  if (mesh->skel==0){ dead=true; return; }
  skel.copySkel(mesh->skel, false);
  
  if (skin<0) { skin = mesh->skin; }
  
  //yoff = -96;
  // legFlag = 4 | 8 | 64 | 256 | 1024 | 16384;
//   legFlag |= 1 | 
//   legFlag = 1 | 2 | 4 | 8 | 64 | 256 | 1024 | 16384;
 //  spineBone =  1;

 // cy=96; 

 /*
   if (bDebug)
  {
    if (team == 1) { rgba[0] =0; rgba[2] =0; }
    if (team == 3) { rgba[1] =0; rgba[2] =0; }
    if (team > 3) { rgba[0] = 0.5; rgba[1]=1; rgba[2] =0.3; }
  }//endif
*/

}//init

void 
xPuppetSkel::setAttId(int i, int aid)
{
  //actually addattid
  vecAttId[numAttId] = aid;
  numAttId +=1; if (numAttId>=8){numAttId = 7;}
}//attid


extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);

void 
xPuppetSkel::updateColor(void)
{
  //get color from lightmap (raycast straight down)
  //   lineTestLmapRgb(cx+vx*8, cy+vy*8, cz+vz*8, cx+vx*ms,cy+vy*ms,cz+vz*ms, this->rgbax);
//  lineTestLmapRgb(cx,cy,cz, cx,cy-2048, cz, this->rgbax);

//  lineTestLmapRgb(cx,cy,cz, cx,cy-2048, cz, this->rgbax);
  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);

  /*
  if (wob.bHit == false) { return; }

  float ky;
  ky = wob.colPos.y;
  ky -= 128;
  if (ky< pos.y) { ky =pos.y; }
  float t;
  t = (pos.y - ky) / 1024;
  t = 1 - t;
  if (t<0) { t = 0; }
  if (t>1) { t = 1; }
  //printf("%d t %0.2f  %0.2f %0.2f  %0.2f \n", id, t, pos.y, ky, (ky-pos.y));
  rgbax[0] = 1.0f -  (1 - (rgbax[0] * t));
  rgbax[1] = 1.0f -  (1 - (rgbax[1] * t));
  rgbax[2] = 1.0f -  (1 - (rgbax[2] * t));
*/
  //todo -- raycast by gravity dir

}//upcolor


void 
xPuppetSkel::update(void)
{
 // walkFrame += 1.0f;
//  skel.pos.setValue(cx,cy+yoff,cz);
//  skel.pos.setValue(cx,cy-96.0f,cz);

  skel.pos = pos;
  skel.ori = ori;

  updateSkel();
  updateBox();
  

  putInGrid();
}//update

void 
xPuppetSkel::updateBox(void)
{
  xrad = (skel.max.x - skel.min.x) * 0.5f;
  zrad = (skel.max.z - skel.min.z) * 0.5f;
  yrad = (skel.max.y - skel.min.y) * 0.5f;
  //if (xrad>zrad) {zrad=xrad;} else{xrad=zrad;}
//  xrad=yrad=zrad= getMagx3(xrad,yrad,zrad);
  xrad=yrad=zrad= getMagx3(xrad,yrad,zrad) + 32.0f;

  cx = skel.min.x + (skel.max.x-skel.min.x)*0.5f;
  cy = skel.min.y + (skel.max.y-skel.min.y)*0.5f;
  cz = skel.min.z + (skel.max.z-skel.min.z)*0.5f;

}//updatebox

void 
xPuppetSkel::updateSkel(void)
{
  xBoneAnim * ba;
  float walka;

  ba = mesh->anim;


//update anim 

  if (animSpeed >= 0)
  {
    curFrame += animSpeed;
    if (curFrame >= endFrame)
    {if (repFrame<=0){endFrame=0;animSpeed=0; noBlend =  false;}else{curFrame=repFrame; } }
  } 
  else if (animSpeed < 0)
  {
    curFrame += animSpeed;
    if (curFrame <= endFrame) { endFrame=0;animSpeed=0;noBlend=false; }
  }//endif

  if (endFrame<=0.0f){  animBlend-=0.03f; if (animBlend<0.0f){animBlend=0.0f;} }

  

//update skel 

  //walka = float((gt%60))/60.0f;
  walka = float((int(walkFrame)%60))/60.0f;
  if (walka < 0.0f) { walka = -walka; }
  //going backwards makes walkframe neg

  //todo -- unique to model
  //int legFlag;
 // legFlag = 4 | 8 | 64 | 256 | 1024 | 16384;

  if (alert){alertBlend +=0.1f; if (alertBlend>1.0f){alertBlend=1.0f;}}
  else { alertBlend -= 0.05f; if (alertBlend<0.0f){alertBlend=0.0f;}}
  
  if (noBlend)
  {   ba->flagLock = 0; ba->applyFrame2(curFrame, &skel); }
  else
  {
      //seems walk has a little jump in it?
      //walk start at 10, num 20
      ba->flagLock = 0;
//      ba->applyFrame2(10.0f+(20.0f*walka), &skel); 
      ba->applyFrame2(walkStart+(walkNum*walka), &skel); 
      ba->flagLock = legFlag;

      if (alertBlend > 0)
      { ba->blendFrame(50.0f, &skel, alertBlend); }

      if (endFrame > 0.0f)
      { ba->applyFrame2(curFrame, &skel); }
      else if (animBlend > 0.0f)
      { ba->blendFrame(curFrame, &skel, animBlend); }
  }//endif

  //look ud 
  /*
  if (noBlend==false)
  {
    float pitch;
    gamex::xQuat o;
    pitch = o.lookAtXYZ(cx,cy,cz, targ.x, targ.y, targ.z);
    //aim at feet
//    pitch = o.lookAtXYZ(cx,cy,cz, targ.x, 0, targ.z);
    //aim at .. whaetever
   // pitch = o.lookAtXYZ(cx,cy,cz, targ.x, 512, targ.z);
    //for upperbody
    if (pitch>0.83f){pitch=0.83f;}
    else if (pitch<-0.83f){pitch=-0.83f;}
    //spine
     gb = skel.getBone(spineid);
      gb->ori.reset();
      gb->ori.rotPitch(pitch);
      gb->ori.normalise();
  }//endif
  */

  if (noBlend==false)
  {
    float p;
    p = pitch;
    if (p>0.83f){p=0.83f;}
    else if (p<-0.83f){p=-0.83f;}
    xBone * gb;
       gb = skel.getBone(spineBone);
        gb->ori.reset();
        gb->ori.rotPitch(p);
        gb->ori.normalise();
  }//endif
  
  //leg turn 
  /*
   float diff;
  diff = angDiff(yaw, walkYaw);
  if (diff>0.3f){diff=0.3f;}
  else if (diff<-0.3f){diff=-0.3f;}
    //for legs
  //hip
  if (noBlend==false)
  {
    gb = skel.getBone(hipid);
      //gb->ori.reset();
      gb->ori.rotYaw(diff);
      gb->ori.normalise();
  }//endif

  */

  //todo -- walkstart, walknum
  //ba->flagLock = 0; ba->applyFrame2(10.0f+(20.0f*walka), &skel);

  skel.update(); 
  
  //updatebox for aabb update 
}//update

//extern void addShadow(int aid, float ax, float ay, float az, 
//               float rad = 8.0f, float srad = 256.0f, int spec=0, float alpha = 1.0f)

extern void addShadow(int aid, float ax, float ay, float az, 
               float rad, float srad, int spec, float alpha);

//todo -- need to use gravity dir for the shadow


void 
xPuppetSkel::shadRender(void) 
{

  //setSkin(0);   glColor3f(0,0,0);
/*
  skel.applySkin(tempSkin, TEMPSKIN_SIZE);
//  drawMesh(mesh, -cx,-cy,-cz, 0, 1.0f, tempSkin);
  drawMeshFlat(mesh, -cx,-cy,-cz, 0, 1.0f, tempSkin);
*/
  drawMeshFlat(mesh, -cx,-cy,-cz, 0, 1.0f, skelVert);

  //todo -- add attached stuff to shadow

  int i; xActor * a;
  for (i=0;i<numAttId;i+=1)
  {
    a = getAct(vecAttId[i]);
    //if (a!=0 && a->ownerid==id && a->visible) { a->shadRender(); }
    if (a!=0 && a->puppetId==id && a->visible) { a->shadRender(); }
  }//nexti


}//shadrender 

void 
xPuppetSkel::render(void)
{ 
  
  if (isVisible(cx,cy,cz, xrad)==false) { return; }

  addShadow(id, cx,cy,cz, 8.0f, xrad, 1, 1.0f);

  updateColor();


  if (mesh == 0) { return; }
 // glColor3f(0,0,1); setSkin(0);
  setSkin(skin);
 // glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]); 
  glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], rgba[3]*rgbax[3]);
    //skel.applySkin(tempSkin, TEMPSKIN_SIZE);
    //skel.applyNorm(tempNorm, TEMPSKIN_SIZE);
//    drawMesh(mesh, 0,0,0, 0, 1.0f, tempSkin, tempNorm);

   //  if (bDebug && defeat && abs(lastSkelFrame-curFrame)<0.001f) { glColor3f(0,0,1); }
    //if (bDebug && animSpeed > 0 && curFrame >= endFrame && abs(lastSkelFrame-curFrame)<0.01f ){ glColor3f(0,0,1); }
  if (animSleep > 32 && bDebug && isKeyDown(KEY_G) ) { glColor3f(0,0,1); } 
    updateSkelVert();
    drawMesh(mesh, 0,0,0, 0, 1.0f, skelVert, skelNorm);

    /*
  //todo -- outline to be optional
  //outline only works if reusing the tempskin.. 
    int i;
    for (i=0;i<skel.numVert;i+=1)
    { skelVert[i] += skelNorm[i] * 3; }
//    { tempSkin[i] += tempNorm[i] * 3; }
  glColor3f(0,0,0);     glCullFace(GL_FRONT);
  if (defeat && abs(lastSkelFrame-curFrame)<0.1f) { glColor3f(0,0,1); }
*/

  //    drawMesh(mesh, 0,0,0, 0, 1.0f, tempSkin, tempNorm);
   // drawMesh(mesh, 0,0,0, 0, 1.0f, skelVert, skelNorm);
  //   glCullFace(GL_BACK);

  if (bDebug && isKeyDown(KEY_G)) 
  {
    glColor3f(1,1,1);  setSkin(0);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif
}//xPuppetSkel


void 
xPuppetSkel::gotImp(float ax, float ay, float az)
{
  xActor * a;
  a = getAct(puppetId);
  //if (matter == 0) { return; }
  if (a!=0) { a->gotImp(ax,ay,az); }
}//gotimp

void 
xPuppetSkel::advHit(float d, int aid, int mid)
{
  xActor * a;
 
  //hack -- player team to not damage each other
  a = getAct(aid);
  if (a!=0) { if (a->team==1 && team == 1) { d = 0.0f; } }

  if (defeat && d <= 50) { d *= 0.01f; }

  //printf("%d puppet %d hit %0.2f -- %0.2f \n", gt, id, d, hp);

  hp -= d;

  if (hp<-5 && (defeat || d > 50) ) { kill(); return;}

  if (hp<=0 && defeat == false) //endFrame != 80)
  {
     hp = 0.0f;
     defeat = true;
     setAnim("defeat");
     a = getAct(puppetId);
     if (a!=0){ a->defeat=true; a->advHit(0, 0, 0); }
   return;
  }//endif
  
  a = getAct(puppetId);
  if (a!=0) { a->advHit(d, aid, 0); }

  if (defeat) { return; }

 // targid = aid;
  setAnim("gothit");

}//advhit


void 
xPuppetSkel::onKilled(void)
{

 xPart * p; int i;
  for (i=0;i<13;i+=1)
  {    
    p = wpart.addPartSpr(getSpr("blood"), cx,cy,cz,
     fxrand.getRand2(), fxrand.getRand()+1, fxrand.getRand2(), 400.0f);
    p->grow= 0.01f;
    p->fade = 0.01f;
    p->gy = -0.06f;
    p->vx*=2.0f;
    p->vy*=2.0f;
    p->vz*=2.0f;
    //blood color to be based on material
    p->rgba[0] = 0.1;
    p->rgba[2] = 0.1;

  }//nexti

  {
    int i; xActor * a; xBone * xb;
    for (i=0;i<skel.numBone;i+=1)
    {
      xb = &skel.vecBone[i];
      if (xb->scale <= 0) { continue; }

      if (mrand.getRand()<0.5) { 
        p = wpart.addPartSpr(getSpr("blood"), xb->wpos.x, xb->wpos.y, xb->wpos.z,
         fxrand.getRand2(), fxrand.getRand()+1, fxrand.getRand2(), 400.0f);
         p->grow= 0.01f;    p->fade = 0.01f;    p->gy = -0.06f;
          p->rgba[0] = 0.1;    p->rgba[2] = 0.1;
        continue; 
      }//endif

      gamex::xVec3f v;
      v = xb->wpos - pos;
      v.normalise();

      a = new xGib();
       a->cx = xb->wpos.x;
       a->cy = xb->wpos.y+3;
       a->cz = xb->wpos.z;
       a->ori = xb->wori;
       //a->vx = punchx * 0.5f + mrand.getRand2()*8;
       //a->vy = punchy * 0.5f + mrand.getRand2()*8 + 3;
       //a->vz = punchz * 0.5f + mrand.getRand2()*8;
    //   a->vx = v.x * 5 + punchx*0.85f;
  //     a->vy = v.y * 5 + punchy*0.85f+3;
//       a->vz = v.z * 5 + punchz*0.85f;
       a->vx = mrand.getRand2()*8;
       a->vy = mrand.getRand() *8;
       a->vz = mrand.getRand2()*8;

      addAct(a);
      gibList.addId(a->id);

    }//nexti
  }


  //gib parts made out of flesh
  {
   int i; xActor * a;
    for (i=0;i<numAttId;i+=1)
    {
      a = getAct(vecAttId[i]);
      //if (a!=0 && a->ownerid==id && a->visible) { a->shadRender(); }
      if (a!=0 && a->puppetId==id && a->visible && a->matter !=0) 
      { a->dead = true; }
    }//nexti
  }

}//onkilled


void 
xPuppetSkel::setAnimWalk(float wstart, float wnum)
{
  walkStart = wstart;
  walkNum = wnum;
}//setanimwalk


void 
xPuppetSkel::setAnim(std::string name)
{
  if (name == "alert") { alert = true; return; }
  if (name == "noalert") { alert = false; return; }


  if (name == "fire")
  {
    noBlend =  false; //bullWait = 6;
    curFrame = 50; endFrame = 60; 
    repFrame =0.0f; animSpeed = 1.0f; animBlend = 1.0f;    
    return;
  }//endif

  if (name == "defeat")
  {
       noBlend = true;     
         curFrame = 80; endFrame = 90; repFrame = 90.0f; 
         animSpeed = 0.25f; animBlend = 1.0f;
     return;
  }//endif

  if (name == "gothit")
  {
   noBlend =  true;
    curFrame = 65; endFrame = 73; repFrame =0.0f; animSpeed = 0.5f; animBlend = 1.0f;
    return;
  }//gothit

  if (name == "angrywalk") { walkStart = 180; walkNum = 20;  return; }

}//setanim












xSkel * 
xPuppetSkel::getSkel(void)
{ return &skel; }

xMdx4 * 
xPuppetSkel::getMesh(void)
{ return mesh; }


/*
 static float lineObbTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
   float scale, gamex::xVec3f * bpos, gamex::xQuat * bori, gamex::xVec3f  * bmin, gamex::xVec3f * bmax)
  {
    static gamex::xVec3f va;
    static gamex::xVec3f vb;
    float rx, ry, rz;
    float raw[16];
 
     va = *start;    vb = *end;
    bori->setMatrix(raw);
    raw[12] = bpos->x;
    raw[13] = bpos->y;
    raw[14] = bpos->z;

    // raw[0] *= scale;    raw[1] *= scale;    raw[2] *=  scale;        
   //  raw[4] *= scale;    raw[5] *= scale;    raw[6] *=  scale;
   //  raw[8] *= scale;    raw[9] *= scale;    raw[10] *= scale;

      //transform line to object coordinates

     // raw = transMat.m;
      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
      rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

        vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

     //naive
        
      float invscale;
        //invscale = 1.0f / (scale*scale); 
        invscale = 1.0f / (scale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
         rad /= scale; //rad *= invscale;
 
        // xDraw::drawLine3(va.x,va.y,va.z, vb.x,vb.y, vb.z, 2);

    return segmentBox(&va, &vb, bmin, bmax, rad);
  }//lineobb

*/


//problem with the skeletons is that the skinneed mesh pivot needs to be at 0,0,0 to work
//becasue the bones skin pose ignores this 

 static gamex::xVec3f boneHitPos;
 static float boneTest(xMdx4 * mesh, xBone * a, float rad, gamex::xVec3f * start, gamex::xVec3f * end)
 {
    static gamex::xVec3f va;
    static gamex::xVec3f vb;
    float rx, ry, rz;
    float raw[16];
    
 
     va = *start;    vb = *end;
     a->wori.setMatrix(raw);
     raw[12] = a->wpos.x;
     raw[13] = a->wpos.y;
     raw[14] = a->wpos.z;
/*
     raw[0] *= scale;    raw[1] *= scale;    raw[2] *=  scale;        
     raw[4] *= scale;    raw[5] *= scale;    raw[6] *=  scale;
     raw[8] *= scale;    raw[9] *= scale;    raw[10] *= scale;
*/
      //transform line to object coordinates

     // raw = transMat.m;
      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
      rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

        vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

     //naive
      float invscale;
        //invscale = 1.0f / (scale*scale); 
        invscale = 1.0f / (a->wscale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
         rad /= a->wscale; //rad *= invscale;


     //now transform by the skin position of the bone
     a->skinOri.setMatrix(raw);
     raw[12] = a->skinPos.x;
     raw[13] = a->skinPos.y;
     raw[14] = a->skinPos.z;

      rx = va.x ;  ry = va.y ;  rz = va.z ;

        va.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
        va.y = raw[1] * rx + raw[5] * ry + raw[9] * rz  + raw[13];
        va.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];
            
      rx = vb.x ;  ry = vb.y ;  rz = vb.z ;

        vb.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
        vb.y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
        vb.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

    //ok so the mesh shouldnt be transformed
    //just linetest to it
    xColMdx cm; 
       cm.mdx = mesh;
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       //disable aabb box test the dumbass way
       cm.min = -9999999;
       cm.max= 9999999;
       cm.updateMatrix();

      // cm.pos.y = 24*4;
       //it seems if the mesh is not exactly 
       //at the skeleton coordinates by pivot
       //we got problems
       //so the data of the skeleton need to be properly made for now
       //quick -- also for now correct on y 
       //nah it doesnt work..
       //need to reexport
       // ok so the pivot has to be at 0 0 0 of the feet
       // in a way that it overlaps the mesh.. sigh

/*
       setSkin(0); glColor3f(1,0.3,1);
//       drawMesh(mesh, 0,0,0, 0, 1.0f, 0);
       drawMesh(mesh, cm.pos.z,cm.pos.y,cm.pos.z, 0, 1.0f, 0);

       glColor3f(0,0,1);
       xDraw::fillCube3(va.x,va.y,va.z, 4,4,4);
       xDraw::fillCube3(vb.x,vb.y,vb.z, 4,4,4);
       xDraw::drawLine3(va.x,va.y,va.z, vb.x,vb.y, vb.z, 2);
*/

       float t;
       t = cm.lineTest(&va, &vb, rad, true, 999); 
       //printf("meshtest %0.2f \n", t);
       if (cm.bHit==false) { return 999.0f; }
       boneHitPos = cm.colPos;
       return t;
 }//bonetest
  
bool 
xPuppetSkel::lineTest(float x0, float y0, float z0,  
                   float x1, float y1, float z1,
                   float r, xHitInfo * xh)
{
  if (xh==0){ return false;}

  int i; xBone * a; gamex::xVec3f v0, v1; float t;
  float u; int k;  //int tri_id;
  gamex::xVec3f colPos;

  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);

  u = 999.0f;  k = -1; //tri_id = -1;

  for (i=0;i<skel.numBone;i+=1)
  {
    a = &skel.vecBone[i];
    if (a->spec == 1) { continue; } //nohit
    if (a->wscale <=0.0f){ continue;}
    t = lineObbTest(&v0, &v1, r, a->wscale, 
      &a->wpos, &a->wori, &a->min, &a->max);

    if (t >= u){ continue; }

        t = boneTest(mesh, a, r, &v0, &v1);  if (t >= u){ continue; }

      u = t;
      k = i;
      colPos = boneHitPos;
  }//nexti

    if (xh!=0)
    {
      xh->t = u;
      xh->mesh = k; 
      xh->hitPos = colPos;
    }//endif


  return (u>=0.0f && u<=1.0f);
}//linetest


