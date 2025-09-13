

#pragma once


class xFlyTest : public xActor
{
public:
  xWalk5 walk;
  xMdx4 * mesh;
public:
//  gamex::xQuat lookOri;
  gamex::xQuat moveOri;
  int seeTime;
  int bounceTime;
  int fireCount;
public:
  void setExtra(xSaveInfo * xs);
public:
  xFlyTest(void);
  void init(void);
  void think(void);
  void update(void);
  void render(void);
public:  
  void gotImp(float ax, float ay, float az);
  bool handCol(xActor * a);
  void advHit(float d, int aid, int mid);

public:
  void onFire(void);

public:
  xMdx4 * getMesh(void);
  bool lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh);
};//xFlyTest

REG_ACT_FOR_LOAD(xFlyTest)


xFlyTest::xFlyTest(void)
{
  hp = 40000;
  matter = MATTER_FLESH;
  flags |= FR_SHOOTABLE;
  flags |= FR_BLOCK;

  walk.rad = 64.0f;
  crad = 64.0f;
  
  asleep = true;

  bounceTime = 0;
  fireCount = 0;


  wstr = "sphere";
  wstr = "flytest";

}//ctor

void
xFlyTest::advHit(float d, int aid, int mid)
{
 hp -= d; dmgTime = gt+60; if (hp<=0.0f) { kill();} 
}//advhit

void 
xFlyTest::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  skin = mesh->skin;
}//setextra

void xFlyTest::init(void)
{
  mesh = requestMesh(wstr);
  skin = mesh->skin;

   xrad = (mesh->max.x - mesh->min.x)*0.5f;
   yrad = (mesh->max.y - mesh->min.y)*0.5f;
   zrad = (mesh->max.z - mesh->min.z)*0.5f;
   //rad = getMag3(xrad,yrad,zrad);
   //need a bigger aabb to correctly move characters
   float d; d = getMag3(xrad,yrad,zrad); 
   xrad = yrad = zrad = d; 

   pos.setValue(cx,cy,cz);
   walk.pos = pos;
    vx = ori.getFrontX()*6;
    vy = ori.getFrontY()*6;
    vz = ori.getFrontZ()*6;
}//init



 void 
 xFlyTest::think(void)
 {

  xActor * a;
  float dot;

  if (asleep)
  {
      a = getAct(playerId);
      if (a!=0)
      {
//        dot = (ori.getFrontX()*(a->pos.x-pos.x))+
//              (ori.getFrontY()*(a->pos.y-pos.y))+
 //             (ori.getFrontZ()*(a->pos.z-pos.z));
   
        dot = (ori.getFrontX()*(a->pos.x-pos.x)) + (ori.getFrontZ()*(a->pos.z-pos.z));
              
        if (lastAlert > gt) { dot = 9.0f; } //player made a loud sound nearby 
        if (dot > 0.5f)
        { 
          //check if reach head
          
          if ( seeCast(pos.x,pos.y+walk.standHeight-8.0f,pos.z,  a->pos.x, a->pos.y+48.0f, a->pos.z)) 
          { 
            targid = playerId; asleep = false;
            //huntState = 1; 
            seeTime = gt + 60;
            gx = a->pos.x; gy = a->pos.y; gz = a->pos.z; 
            playSound3Name(wstr+"_notice",pos.x,pos.y,pos.z, 1.0f);
            alertNear(id, team, cx,cy,cz, 512);
         } //endif5
        }//endif3
      }//endif
    return;
  }//endif

  if (wait > gt || reload > gt ) { return; } //firing -- dont change target pos

  if (targid != playerId)
  { if (mrand.getRand()<0.35f) { targid=0; }}
  
  a = getAct(targid);
  if (a == 0) { targid = playerId; return; }
  if (a->hp <= 0) { targid =0; return; } //target defeated

  //todo -- check lastalert
  //and see if its in fov view before setting seetime

  
  //todo -- for mechs this happens with walk direction
  //but it should with look direction

//nah this check should only happen if the seecast fails
//  dot = (ori.getFrontX()*(a->pos.x-pos.x)) + (ori.getFrontZ()*(a->pos.z-pos.z));
//  if (lastAlert > gt) { dot = 9.0f; } //player made a loud sound nearby 
//  if (seeTime > gt) { dot = 9.0f; } //last seen was succesful
 
 // if (dot > 0.25f) //use larger fov than first detect
  if ( seeCast(pos.x,pos.y,pos.z,  a->pos.x, a->pos.y, a->pos.z))
    { gx = a->pos.x; gy = a->pos.y; gz = a->pos.z;  seeTime = gt + 60; } 
 
  //huntState: try to reach gx gy gz  if 1
 
 }//think

void 
xFlyTest::gotImp(float ax, float ay, float az)
{
  ax*=2;ay*=2;az*=2;
  vx += ax;  vy += ay;  vz += az;
}//gotimp

void 
xFlyTest::update(void)
{


 walk.vx= vx; walk.vy= vy; walk.vz=vz;

 walk.adot = 2.0f;
 //   walk.fall(0.3f);
 //    walk.decel(0.08f);
     walk.limitSpeed();
     walk.ballUpdate();
//     walk.update();
///      walk.updateDraw();
 // onMoverId = walk.onMoverId;
  pos = walk.pos;
  vx=walk.vx; vy=walk.vy; vz=walk.vz;
  cx = pos.x; cy= pos.y; cz= pos.z;


  if (walk.wallHit)
  {
    bounceTime = gt + 30;
    //moveOri.lookAtXYZ(0,0,0, vx,vy,vz);
   // moveOri.rotYaw(mrand.getRand2());
   // moveOri.rotPitch(mrand.getRand2());

  }//endif
  
  putInGrid();


  checkCol();


  
  //only update in think
  /*
  xActor * a;
  a = getAct(targid);
  if (a!=0) { gx=a->cx; gy=a->cy; gz= a->cz; }
*/

  gamex::xQuat tq;
    float ms;
    ms = 0.13f;
  float d; 
  d = getMagx3(gx-cx,gy-cy,gz-cz); 


  
  if (seeTime > gt)
  {   tq.lookAtXYZ(cx,cy,cz, gx,gy,gz);   }
  else { tq = moveOri; }

 // if (bounceTime <= gt)
  {
   moveOri.nlerp(moveOri, tq, 0.05f);
   moveOri.normalise();
  }//endif

  if ( (gt+id)%128 == 0)
  {
    mx = cx+mrand.getRand2()*512.0f;
//    my = cy+mrand.getRand2()*512.0f;
    mz = cz+mrand.getRand2()*512.0f;
    my = gy+mrand.getRand2()*512.0f + 256.0f;
  }//endif
    gamex::xQuat q;
    q.lookAtXYZ(cx,cy,cz, mx,my,mz); 
    moveOri.nlerp(moveOri, q, d<1024?0.08f : 0.01f);
     moveOri.normalise();


   ori.nlerp(ori, tq, 0.05f); ori.normalise(); 






   tq = moveOri;


//  printf("%d firecount %d \n",gt, fireCount );
   if (fireCount > 240)
   {
    fireCount += 1;
    if (fireCount == 270){ onFire(); }
    if (fireCount > 300) { fireCount = 0; }
    ms = 0.95f;
    vx*=ms;  vy*=ms;  vz*=ms;
   // return;
   }
   else
   {
    if (seeTime > gt) { fireCount += mrand.getRand()*7;}
    if (seeTime > gt && d > 1300) { fireCount += mrand.getRand()*5;}
   }//endif


   ms = 0.3f;
   ms = 0.19f;

   //only back off if target can be seen
   if (seeTime > gt)
   {
    //if (d < 512) { if (d <256){ms=-0.5f;} else { ms = 0.0f; } }
    if (d < 1024) { if (d <256){ms=-0.5f;} else { /*ms = 0.0f;*/ } }
   }//endif
  


 //  if (dmgTime > gt) { ms = 0; vy -= 0.3f; }
   if (dmgTime > gt) { ori.ballRot(vx,vz, crad); }

    vx += tq.getFrontX()*ms;
    vy += tq.getFrontY()*ms;
    vz += tq.getFrontZ()*ms;

    ms =0.98f;
   vx *=ms; vy *=ms; vz *=ms;

}//update


void xFlyTest::render(void)
{
  if (isVisible(cx,camPos.y,cz, 256)) 
  {  addShadow(id, cx,cy,cz, 16.0f, 48.0f, 0, 1.0f);     }


  if (isVisible(cx,cy,cz, xrad)==false) { return; }

  //draw shadow seperately 
  //addShadow(id, cx,cy,cz, 16.0f, 48.0f, 0, 1.0f);   
   lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);

   setSkin(skin);
   glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f); 
   //glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
   enableLight();
    drawMesh(mesh, cx,cy,cz, &ori, scale);
   disableLight();

   drawQuat(cx,cy,cz, ori);

  // setSkin(0);  glColor4f(1,1,1,1);
   //  drawLine5(cx,cy,cz, gx,gy,gz, 1);
}//render

bool 
xFlyTest::handCol(xActor * a)
{ 

  if (a->hasFlag(FR_BLOCK)) 
  {
    float nx, nz, ny; float dot;
      nx = pos.x - a->pos.x;
      ny = pos.y - a->pos.y;
      nz = pos.z - a->pos.z;

    float d;
      d = getMag3(nx,ny,nz);
      if (d > (crad+a->crad)) { return true; }
      if (d==0.0f) { return true; }
      d = 1.0f / d;
      nx*=d; ny*=d; nz*=d;  
      dot = nx*vx + nz*vz + ny * vy;
      if (dot > 0.0f) { return true; }
      dot *= 2.0f;
      vx -= nx * dot;  
      vy -= ny * dot; 
      vz -= nz * dot; 
      bounceTime = gt + 30;
  }//endif

return true;
}//handcol

 
xMdx4 * 
xFlyTest::getMesh(void) { return mesh; }

bool 
xFlyTest::lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh)
{


 if (xh==0){ return false;}
 if (mesh == 0)
 { return false; }

 /*
  xActor::lineTest(x0,y0,z0,x1,y1,z1,r, xh);
 if (xh->t < 0.0f || xh->t > 1.0f){return false;}
*/

 gamex::xVec3f v0, v1;
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);

   xColMdx cm; 
       cm.mdx = mesh;
       cm.pos = pos;
       cm.ori = ori;
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       cm.scale = 1.0f;
       cm.min = mesh->min;
       cm.max = mesh->max;
        cm.updateMatrix();

     float t;
       t = cm.lineTest(&v0, &v1, r, true, 999); 
       if (cm.bHit==false) { return false; }

  if (xh!=0)
  {
    xh->t = t;
    xh->mesh = 0; 
    xh->hitPos = cm.colPos;
  }//endif

  return true;
}//linetest



void 
xFlyTest::onFire(void)
{

//  if (reload>gt){return;}
 // reload = gt+8;

  gamex::xVec3f apos;
  gamex::xQuat aori;
  xActor * a;
//   getMuzzPos(0, apos, aori);

    apos = pos;
    aori = ori;
    // pitch = getPitch(ang, apos.x, apos.y, apos.z, gx,gy-32,gz);

    //aori.rotPitch(pitch);
 
    //check if we fire someone in the back
    //target -- ignore shootable (might be body)
  
        a = getActLine(apos.x,apos.y,apos.z, gx,gy,gz, 32.0f, id, -1, -1, FR_TARGET, 0);
        if (a!=0) {
          if (a->team==team && a->id!=targid)
          {
          //printf("%d  %d not shooting buddy \n",gt,id ); 
   
            
           return;
          }
        }//endif

  setAnim("fire");
  //blendTime = 0;
  fireTime = 10;


   gamex::xQuat kori;
  int k;
  float ms;

    kori = aori;
   // kori.rotYaw(mrand.getRand2()*0.2); kori.rotPitch(mrand.getRand2()*0.2);


    ms = 32;
    ms = 24;
    ms = 19.0f;
//    a = new xSprBull();
    a = new xFireBull();
     a->cx=apos.x; a->cy=apos.y; a->cz=apos.z;
      a->punchx=2.0f;  a->punchy=0.5f;
     a->vx=kori.getFrontX()*ms;
     a->vy=kori.getFrontY()*ms;
     a->vz=kori.getFrontZ()*ms;
     a->team=team;
     a->ownerid=id;
     a->group = group;
     a->ori = kori;
     a->dmg=27; 
     a->hp=300;
    addAct(a);

    int i;
    for (i=0;i<4;i+=1)
    {
      a->update(); if (a->dead){break;}
    }//nexti

    xActor * b;
      b = new xLight();
      b->ownerid = a->id;
      b->rgba[0] = 0.9f; b->rgba[1] = 0.7f; b->rgba[2] = 0.3f;
      b->xrad=384;
    addAct(b);
}//onfire