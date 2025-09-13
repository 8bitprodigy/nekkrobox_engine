

#pragma once


class xDecalMover : public xActor
{
public:
  //gamex::xVec3f pos;
  //gamex::xQuat ori;
  gamex::xQuat wori;
  xMdx4 mesh;
public:

  xDecalMover(void);
  void setExtra(xSaveInfo * xs);
  void init(void);
  void gotHit(float d);
  void render(void);
  void setDecal(xColOb * ob, float roll);
  void update(void);
  
};//xdecalmover

REG_ACT_FOR_LOAD(xDecalMover)

void 
  xDecalMover::setExtra(xSaveInfo * xs) 
  {
    //writevec?
    xs->setMdx("mesh", &mesh);
    xs->setQuat("wori", wori);
  }//saveextra

  xDecalMover::xDecalMover(void)
  {
    hp = 2.0f;
//    drawPass = PASS_DECAL;
    drawPass = 1;
    //spectype decal is only used for world decals
    //todo -- blending
    xrad = 16.0f;
    reload = 0;
    skin = 24;
  }//ctor

  void 
  xDecalMover::init(void)
  {
    xActor * a;    a = getAct(ownerid);    if (a == 0) { dead=true; return; }
    xColOb * ob;    ob = a->getColob();    if (ob == 0){  dead=true; return; }
    ob->getLocalPos(cx,cy,cz, &mpos);

    //todo -- use localpos of actor instead of mover (?)

    //movers only use rgba (cant remember why)
    rgbax[0] = a->rgba[0];
    rgbax[1] = a->rgba[1];
    rgbax[2] = a->rgba[2];
    rgbax[3] = a->rgba[3];
    
    ori.lookAtXYZ(0,0,0, vx,vy,vz);

    gamex::xQuat tmp;
    tmp = ob->ori; tmp.invert();
    tmp.mul(ori);
    vx = tmp.getFrontX();
    vy = tmp.getFrontY();
    vz = tmp.getFrontZ();
    ori.reset();
    
   // vx=0;vy=1;vz=0;

    yrad=zrad=xrad;//only matters for debug
    //xrad=yrad=zrad=32;

    mesh.initEmpty(xrad>32?64:16);

//    setDecal(ob, 0.0f);
    setDecal(ob, ang);

    update();
  }//init

  void 
  xDecalMover::gotHit(float d) { reload = 1;}

  void
  xDecalMover::update(void)
  {
    //return;

    //todo -- only do this in render?

    xActor * a;    a = getAct(ownerid);    if (a == 0) { dead=true; return; }
    xColOb * ob;    ob = a->getColob();    if (ob == 0){  dead=true;return; }

    if (reload > 0) { hp -= 0.01f;  if (hp<=0.0f) { dead=true; return; } }

   // cx = pos.x; cy = pos.y; cz = pos.z; return;
    //all mover attached decals now need to use wpos..

    
    gamex::xVec3f tmp;   
    tmp = mpos;
    ob->ori.mulVec3(tmp);
      cx = ob->pos.x + tmp.x;
      cy = ob->pos.y + tmp.y;
      cz = ob->pos.z + tmp.z;
    wori = ob->ori;
 //   wori.premul(ori);
    wori.mul(ori);

    pos.setValue(cx,cy,cz);
      
    /*
       gamex::xVec3f tmp;   
            tmp = pos;
              a->wori.mulVec3(tmp);
                cx = a->wpos.x + tmp.x;
                cy = a->wpos.y + tmp.y;
                cz = a->wpos.z + tmp.z;
              wori = a->wori;
              wori.mul(ori);
              wori.normalise();
      */

    //also -- need to mix own color with mover color
  }//update



static void getDecalOb(xColOb * ob, float ax, float ay, float az, float size, 
    float nx, float ny, float nz, float roll,  xMdx4 * mesh, bool bBack = false, int onlyGrp = -1)
{  
  static xCutMan cman;
  gamex::xVec3f norm;  gamex::xQuat ori;  gamex::xVec3f smin, smax;
  smin.setValue(ax-size,ay-size,az-size);
  smax.setValue(ax+size,ay+size,az+size);
  cman.setBox(smin,smax);
  
  mesh->drawFace = 0;
  
  //todo -- normal (reject backward facing walls)
  norm.setValue(nx,ny,nz);
  if (bBack) {    ob->colMesh->rect.getDecalMesh(&cman,smin,smax, mesh, 0, onlyGrp); }
  else { ob->colMesh->rect.getDecalMesh(&cman,smin,smax, mesh, &norm, onlyGrp); }

  //new -- use averaged normal
  norm.normalise();   nx = norm.x; ny = norm.y; nz = norm.z;

  ori.lookAtXYZ(0.0f,0.0f,0.0f, nx,ny,nz);
  ori.rotRoll(roll);

  mesh->projectUv(ax,ay,az,
    ori.getUpX(), ori.getUpY(), ori.getUpZ(),
    ori.getSideX(), ori.getSideY(), ori.getSideZ(),
    size*0.9f, size*0.9f, mesh->drawFace*3);
  //printf("getdecal %d \n", mesh->drawFace);
}//getdecal

 void 
 xDecalMover::setDecal(xColOb * ob, float roll)
 {
   //targid used to check if we hit backface
   getDecalOb(ob, mpos.x, mpos.y, mpos.z, xrad, vx,vy,vz, roll, &mesh, (targid == 1));
    //mesh.moveMesh(-cx,-cy,-cz);
   mesh.decalClean(mesh.drawFace, mesh.drawFace * 3);
   mesh.moveMesh(-mpos.x, -mpos.y, -mpos.z);
   //flip mesh for glass hit from black
   if (targid==1){ mesh.flipMesh(); } 
 }//setdecal

 void 
 xDecalMover::render(void)
 {
    if (isVisible(cx,cy,cz, xrad)==false) { return; }

  //  if (inVisRad(cx,cy,cz, xrad)==false) { return; }
  //  if (wfrust.isPointIn2(cx,cy,cz, xrad)==false) { return; }

   // glColor4f(1,0.2,0.2,  hp>1.0f?1.0f:hp);
   // glColor4f(rgba[0], rgba[1], rgba[2],  hp>1.0f?1.0f:hp);
    setSkin(skin);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2],  hp>rgba[3]?rgba[3]:hp);
    //glColor3f(1,1,1);  
    drawMesh(&mesh, cx,cy,cz,  &wori, 1.0f); 
 }//render





