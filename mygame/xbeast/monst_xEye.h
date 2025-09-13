

#pragma once


//stationary monster
//used to test damage

class xEye : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xEye(void);

public:
  virtual void updateState(void);

  void init(void);
  void render(void);

  void onKilled(void);
  
   void advHit(float d, int aid, int mid);

   void update(void);

};//xEye

REG_ACT_FOR_LOAD(xEye)




 void 
 xEye::advHit(float d, int aid, int mid)
 {
   //only to be shot by player
   
   if (aid != playerId) { return; }
   
   xMonster::advHit(d,aid,mid);
   
 }//advhit

   
void xEye::update(void)
{ 
   updateState();
   putInGrid();
}//update


void 
xEye::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xEye::xEye(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  hp = 10.0f;

  state = STATE_DORMANT;

  flags |= FR_NOMOVE;

  requestMesh("eye");
  meshPtr = getMeshByName("eye");


  crad = 32;
  xrad = yrad = zrad = crad;

}//ctor



void 
xEye::init(void)
{
  xMonster::init();

  walkFrame = mrand.getRand() * 99.0f;

  drawOffy = 0.0f;

  walk.drawPos = pos;


  putInGrid();
}//init

  
void 
xEye::onKilled(void)
{

  gameSound3Name("eye",cx,cy,cz, 0.5f);

  smallBloodSplash(this, pos);

  xChunk * xc;
  float ms;
  int i;

      ms = 8;
      for (i=0;i<15;i+=1)
      {
        xc  = addGlobChunkShell(pos.x,pos.y,pos.z);
         setChunkSpr(xc, getSpr("blood"));
          xc->curAnim = -1;
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*15;
     //   xc->curAnim = 3;
       // getLmapRgba(xc->pos, xc->rgba);
        getBloodColor(this, xc->rgba);
 //       xc->rgba[0] *= 0.6f;
   //     xc->rgba[1] *= 1.0f;
    //    xc->rgba[2] *= 0.0f;
        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;
        //xc->fade = 0.01f;
        xc->hp = 500;
        xc->fade = 0.003f + fxrand.getRand()*0.01f;
       // xc->size *= fxrand.getRand()+1.0f;
        xc->size *= 0.5f;
        xc->rad = xc->size*0.5f;
      }//nexti
}//onkille



void 
xEye::updateState(void)
{
 float ms;

  walkFrame += 0.5f;

 // ms = 0.99f;
  //vx*=ms; vz*=ms; vy-=0.3f;

  if (state == STATE_DEFEAT)
  { kill(); }

}//updatestate

void drawEye(std::string meshName, float frame, 
             float ax, float ay, float az, 
             gamex::xQuat q, gamex::xVec3f scale)
{
  xAnimObj * a;
  a = requestObj(meshName);

  xBone * xb;
   xb = a->skel.getBone(2);


  a->skel.pos.setValue(ax,ay,az);
  a->skel.ori = q;
  a->skel.scale = scale;
  int f;
  f = int(frame)%99;
  a->anim.applyFrame2(f, &a->skel);
   
     //save original orientation before updating
   //(we only store a single skeleton for this)
   gamex::xQuat tq;
   tq = xb->ori;
    // xb->ori.rotYaw( sinf(frame*0.3f) );
     //xb->ori.rotPitch(sinf(frame*0.3f+0.7f) );
    xb->ori.rotRoll( sinf(frame*0.03f) );
    
  a->skel.update();

      xb->ori = tq; //restore original orientation for bone


 int num;
 num = a->skel.numVert;
  if (num>MAXSKELVERT) { num = MAXSKELVERT; }
  a->skel.applySkin(tempVert, num);
  a->skel.applyNorm(tempNorm, num);

  setSkin(a->mesh.skin);
  drawMesh(&a->mesh, 0,0,0,  0, 1.0f, tempVert, tempNorm);   



}//drawmonst

void 
xEye::render(void)
{
  //xActor::render();

   if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

 // if (state >= 0) { addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f);  }

  if (debugView)
  {
    setSkin(0); 
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
     xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
   
   glColor4f(1,0,0,1);
     xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);

    setSkin(0);
      if (targValid) { glColor4f(0,1,0,1); }
      else { glColor4f(1,1,0,1);  }
      xDraw::drawCube3(targPos.x,targPos.y, targPos.z, 16,16,16);
  }//endif   

 // if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }

  enableLight();
     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
 //  mesh = meshPtr;
    //setSkin(0); 
    //glColor4f(0.5,0.5,0.5,1);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
    
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);

     //if(mesh!=0)
     //{drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0); }

   
//    drawMonst("biter", gt%25,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);
//    drawMonst("eye", int(walkFrame)%99,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);
    drawEye("eye", walkFrame,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);

  disableLight();




}//render