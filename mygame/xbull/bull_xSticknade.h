

#pragma once



class xSticknade : public xBlob // xSprCan
{
public:
  xSticknade(void);
  void onKilled(void);
  void update(void);
  void init(void);
//  void onDecal(void);
  void render(void);

 // bool handCol(xActor * a);

};//xSticknade

REG_ACT_FOR_LOAD(xSticknade)




xSticknade::xSticknade(void)
{
  crad = 16.0f;
  xrad = 16.0f;
  yrad=zrad= xrad;
  
  //wstr="grenade";

  wstr = "stickybomb";
  //wstr="wspark3";
   //drawPass = 2;

  crad = 8.0f;

  dmg = 160;

  hp = 8;
  wait = 100; 
  wait = 30;
  wait = 60 + 60 + 30; //2.5 seconds
  inWater = 0;
  flags  = 0;
  //flags = FR_EXPLOABLE;
  walk.adot = 1.15f;
}//grenade




extern void explodeCheck(float ax, float ay, float az, float r, float pow, float dmg, int ownerid, int team);
extern xPart * exploFx(float ax, float ay, float az, int partId);
extern xActor * addDecal(float ax, float ay, float az,  float bx, float by, float bz, float r, bool perm);

extern int getBoxMover(float ax, float ay, float az, float rad);



void 
xSticknade::init(void)
{
  xBlob::init();

  //if (cmd != 1)
  {
    xActor * a;
    a = new xLight();
    a->ownerid = id;
    a->rgba[0] = 0.1f;
    a->rgba[1] = 0.3f;
    a->rgba[2] = 0.1f;

    addAct(a);
  
  }

  reload = gt;

}//init


void 
xSticknade::onKilled(void)
{

  {
    //extra damage on beast it was stickied to 
     xActor * a;
     a = getAct(targid);
     if (a!=0)
     {
       if (a->hp < 200.0f)
       if (a->specType == ST_BEAST)
       { a->advHit(500.0f, ownerid, -1); }
       //printf("%d %d xSticknade dual damage\n",gt,targid);
     }//endif
  }


   playSound3Name("sticky_explo",cx,cy,cz,0.8f);

  //todo -- make an explode checker sphere or something

//    explodeCheck(cx,cy,cz, 600, 9, 128, ownerid, team);
//    explodeCheck(cx,cy,cz, 380, 9, 128, targid, team);
    explodeCheck(cx,cy,cz, 580, 9, dmg, ownerid, team);
   //exploFx(cx,cy,cz, -1);
 
  int i;
  xActor * a;


  a = new xLight();
   a->cx=cx; a->cy=cy; a->cz=cz;
   a->rgba[0] = 0.33f;
   a->rgba[1] = 0.93f;
   a->rgba[2] = 0.33f;
   a->xrad=512.0f;
  addAct(a);

  xChunk * xc;

  for (i=0;i<11;i+=1)
  {
    xc  = addGlobChunkShell(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*16;
    xc->vel.z = fxrand.getRand2()*16;
    xc->vel.y = fxrand.getRand()*16;
    xc->curAnim = 4;
    getLmapRgba(xc->pos, xc->rgba);
    xc->rgba[0] *= 0.0f;
    xc->rgba[1] *= 1.0f;
    xc->rgba[2] *= 0.0f;
    xc->fade = 0.005f + fxrand.getRand()*0.01f;
  }//nexti

     float ms;
  for (i=0;i<11;i+=1)
      {
      //  xc  = addGlobChunkSpark(cx,cy,cz);
        xc = addGlobChunkCustomSpark("flame6",cx,cy,cz);
        //xc->spec = 1;
        ms = 16.0f;
        xc->vel.x = nx+fxrand.getRand2() * ms;
        xc->vel.y = ny+fxrand.getRand2() * ms+8.0f;
        xc->vel.z = nz+fxrand.getRand2() * ms;
        xc->fade = 0.05f;
        xc->grow = -0.5f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 9.0f + fxrand.getRand()*8.0f;
        
        xc->rgba[0] *= 0.1f;
        xc->rgba[1] *= 1.0f;
        xc->rgba[2] *= 0.1f;
        xc->rgba[3] = fxrand.getRand() * 0.5f + 0.5f;

        xc->dec = 1.0f;
        //xc->spec = 2;
        xc->moveSpec = 2;
        xc->fade = 0.008f + fxrand.getRand2()*0.005f;
        xc->grow = 0.0f;
        xc->gy = -0.5f;
        xc->gy = -0.3f;

      }//nexti


   for (i=0;i<5;i+=1)
      {
        // xc = addGlobChunkSmoke(cx,cy,cz);
        xc  = addGlobChunkSmokeAdd(cx,cy,cz);
        //xc  = addGlobChunkCustomSpark("spark", cx,cy,cz);
        
        ms = 1.0f + fxrand.getRand();
        xc->vel.x = nx+fxrand.getRand2() * ms;
        xc->vel.y = ny+fxrand.getRand2() * ms;
        xc->vel.z = nz+fxrand.getRand2() * ms;
        xc->pos += xc->vel * 64.0f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->vel.y += 0.5f;
       
        xc->size = 64.0f + fxrand.getRand()*32.0f;
        xc->ang = fxrand.getRand2()*6.28f;
        xc->spin = fxrand.getRand2()*0.013f;
        xc->hp = 500;
        xc->grow = 1.0f;
        xc->fade = 0.005f + fxrand.getRand2()*0.0015f;
        xc->rgba[0] *= 0.45f;
        xc->rgba[1] *= 0.95f;
        xc->rgba[2] *= 0.25f;

       // xc->rgba[3] = 1.05f;

        xc->dec = 1.0f;
        //xc->hp = 15.0f;

        //xc->moveSpec = 2;

      }//nexti

  xc = addGlobChunkExplo(cx,cy,cz);
    xc->rgba[0] *= 0.3f;
    xc->rgba[1] *= 1.0f;
    xc->rgba[2] *= 0.3f;
  


      for (i=0;i<19;i+=1)
      {
      //  xc  = addGlobChunkSpark(cx,cy,cz);
        xc = addGlobChunkCustomSpark("dropfx",cx,cy,cz);
        //xc->spec = 1;
        ms = 16.0f;
        xc->vel.x = nx+fxrand.getRand2() * ms;
        xc->vel.y = ny+fxrand.getRand2() * ms+8.0f;
        xc->vel.z = nz+fxrand.getRand2() * ms;
        xc->fade = 0.035f + fxrand.getRand()*0.025f;
        xc->grow = -0.5f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->pos += xc->vel*5.0f;
        xc->size = 9.0f + fxrand.getRand()*8.0f;
        xc->length = 6.0f + fxrand.getRand()*8.0f;

        xc->rgba[0] = 0.1f;
        xc->rgba[1] = 1.0f;
        xc->rgba[2] = 0.3f;

        xc->spec = 1;

        xc->rgba[3] = fxrand.getRand() * 0.5f + 0.5f;

        xc->dec = 1.0f;
        //xc->spec = 2;
        xc->moveSpec = 2;
        xc->fade = 0.013f + fxrand.getRand2()*0.005f;
        xc->grow = 0.0f;
        xc->gy = -0.5f;
        xc->gy = -0.3f;

      }//nexti



    a = addDecal(cx,cy,cz,  cx,cy-64.0f,cz , 128.0f+mrand.getRand()*32.0f, true);
    if (a!=0) 
    {
      a->skin = 21;
      //a->xrad = 128.0f;
      a->rgba[3] = 0.5f;
      //a->ang = fxrand.getRand()*6.28f;
    }//endif
   
}//onkilled


//not used?
/*
void 
xSticknade::onDecal(void)
{
  if (cmd == 1)
  {
    cmd = 3; return;
  }

  if (vy>1.0f || vy < -1.0f)
  {
   playSound3Name("plank",cx,cy,cz, 0.3f);
  }

}//ondecal
*/


extern void waterFx(float ax, float ay, float az);


void getLocalPos(gamex::xVec3f ap, gamex::xQuat aori, gamex::xVec3f p, gamex::xVec3f &ret)
{
  float raw[16];   float rx, ry, rz;
  aori.setMatrix(raw);
  raw[12] = ap.x;
  raw[13] = ap.y;
  raw[14] = ap.z;

  rx = p.x - raw[12];  
  ry = p.y - raw[13];  
  rz = p.z - raw[14];
  ret.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
  ret.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
  ret.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

}//getlocalp

void 
xSticknade::update(void)
{


  //hack so you dont get smoke in your face
  if (reload + 5 < gt)
  {
    xChunk * xc; xChunk * bc;
     xc = addGlobChunkCustomSpark("flame11",cx,cy,cz);
       xc->pos.x += fxrand.getRand2()*16.0f;
       xc->pos.y += fxrand.getRand2()*16.0f;
       xc->pos.z += fxrand.getRand2()*16.0f;
       xc->vel.x = fxrand.getRand2()*0.3f;
       xc->vel.y = fxrand.getRand2()*0.3f + 0.6f;
       xc->vel.z = fxrand.getRand2()*0.3f;
       if (targid>0){ xc->vel.y+=1.0f; }

       xc->alpha = 0.5f;
       xc->ang = fxrand.getRand()*6.28f;
       xc->fade = 0.03f;
       xc->grow = 0.225f;
       xc->size = 18.0f;
       xc->hp = 500.0f;
       getLmapRgba(xc->pos, xc->rgba);
       xc->rgba[0] *= 0.0f;
       xc->rgba[1] *= 1.0f;
       xc->rgba[2] *= 0.0f;
       xc->rgba[3] = 1.0f;
  }//endif



  if (wait<15){scale+=0.1f;}
  { wait -= 1; if (wait<=0){ kill(); return; }  }

  //stuck to surface or mover
  if (cmd == 3) 
  { 
    cx = pos.x;  cy = pos.y;  cz = pos.z;
      putInGrid();
    return; 
  }//endif 

  if (targid > 0)
  {
    gamex::xVec3f tmp;   
    xBone * xb; xSkel * xs;
    xActor * a;

    a = getAct(targid);
    if (a == 0){targid=0;return;}
    xs = a->getSkel();
    if (xs == 0)
    {
      tmp = mpos;
       a->ori.mulVec3(tmp);
        pos = a->pos + tmp;
        ori = a->ori;
        ori.mul(mori);
        ori.normalise();
        cx = pos.x;  cy = pos.y;  cz = pos.z;
        //printf("%d sticky to mesh %d \n",gt,id);

      putInGrid();
      return;
    }
    else
    {
    // if (xs==0){targid=0;return;}
      xb = xs->getBone(mtag);
      tmp = mpos;
      xb->wori.mulVec3(tmp);
       pos = xb->wpos + tmp;
        ori = xb->wori;
        ori.mul(mori);
        ori.normalise();
  

        cx = pos.x;  cy = pos.y;  cz = pos.z;
        putInGrid();
    }//endif3

    return;
  }//endif

  vx *= 0.99f;  vy *= 0.99f;  vz *= 0.99f;

  xActor * a; xHitInfo  xh;
    a = getActLineBull(cx,cy,cz, cx+vx,cy+vy,cz+vz, 3.0f, ownerid, ownerid, team, FR_SHOOTABLE, &xh);

  //stick to mover or wall
  if (cmd == 1)
  {  
    gamex::xVec3f v0,v1;
     v0.setValue(cx,cy,cz);
     v1.setValue(cx+vx,cy+vy,cz+vz);
      wob.lineTest(&v0,&v1, 2.0f, true, -1, false);
      if ( (wob.lastSpec & (SF_SKYBULL)) > 0) { wob.bHit=false; }

      if (wob.bHit && a == 0) { cmd = 3; }
      if (a!=0)
      {

        bool stick; stick = true;

        if (a->specType == ST_REACTDOOR) { stick = false; a->onBumpAdv(id); }
        if (a->specType == ST_CHAIR) { stick = false; }
        if (a->hasFlag(FR_MOVER) == false) { stick = false; }
       
        if (stick)
        if (wob.bHit==false || wob.t > xh.t)
        { 
          onMoverId = a->id;
        
           rgbax[0] = a->rgbax[0];
           rgbax[1] = a->rgbax[1];
           rgbax[2] = a->rgbax[2];

          cmd = 3; 
        }//endif5
      }//endif3

      if (cmd == 3)
      {
        playSound3Name("sticky_wall",cx,cy,cz,0.5f);
        return;
      }
  }
 // else 
  {

    if (a!=0)
    {

      //dont check wall twice
      if (cmd != 1)
      {
        gamex::xVec3f v0,v1;
         v0.setValue(cx,cy,cz);
         v1.setValue(cx+vx,cy+vy,cz+vz);
          wob.lineTest(&v0,&v1, 2.0f, true, -1, false);
      }//endif3

        if (wob.bHit==false || wob.t > xh.t)
        {
           xSkel * xs; xBone * xb;
            xs = a->getSkel();

            if (xs!=0)
            {
               xb = xs->getBone(xh.mesh); 
              // if (xb->wscale <= 0.0f) {  } 
                 gamex::xVec3f ret;
                 xb->getLocalPos(cx,cy,cz, &ret);

                 targid = a->id;
                 mpos = ret;
                 mori = xb->wori;
                 mori.invert();
                 mori.mul(ori);
                 mtag = xh.mesh;

            }
            else if (a->hasFlag(FR_BLOCK))
            {
              //no skeleton -- single mesh
               targid = a->id;
              getLocalPos(a->pos, a->ori, pos, mpos);
              mori = a->ori;
              mori.invert();
              mori.mul(ori);
              mtag = -1;
            }
            //endif5
        }//endif3
      if (targid>0)
      {   playSound3Name("sticky_wall",cx,cy,cz,0.5f); return; }
    }//endif
  }//endifx

  //checkCol();


   int zp;
  zp = getZoneSpecAt(cx,cy,cz);
  inWater = zp > 0 && zp < 3; 
  //in water (0 1) but not in space (3)
  if (zp >= 0 && zp != 3) { float ms; ms = 0.98f; vx*=ms; vy*=ms; vz*=ms; }

  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
   if (zp!=3)
   {
     walk.fall(inWater?0.1f : 0.3f); 
    if (walk.onGround) { walk.decel(0.1f); }
   }//endif
    //  walk.update();
     walk.adot = 2.0f; //1.25f;
     if (cmd == 1) { walk.adot = 1.0f; }
     walk.ballUpdate();
      walk.updateDraw();
   onMoverId = walk.onMoverId;

  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  //stick to floor
  if (walk.wallHit)
  {
  
    if (cmd == 0)  //bounce
    { playSound3Name("sticky",cx,cy,cz,0.5f); }
    else //stick
    {
      if (walk.skyHit == false)
      {
        cmd = 3;
        playSound3Name("sticky_wall",cx,cy,cz,0.5f);
        return;
      }//endif5
    }//endif3
  }//endif
  

 // if (walk.wallHit) { wallhit = 1; }

  //it doesnt work right.. 
  // i guess the ownerid trick could be used for a boss though.. ?
  // but then it would be better to attach those into the animation
 // if (onMoverId > 0) { ownerid = onMoverId;  wallhit = 1;  }


  pos = walk.pos;
//  pos = walk.drawPos; //still not good with elevators

  cx = pos.x;  cy = pos.y;  cz = pos.z;


//todo -- need to stick to things in a different way
 // if (wallhit==1 )
 // { vx=0;vy=0;vz=0;  flags |= FR_SHOOTABLE;       }

 // if (walk.onGround)

   if (cy < wmap.min.y) { dead = true; return; } //fallen off map 

  putInGrid();





  float d;
  d = getMagx3(vx,vy,vz);

   ori.ballRot(vx, vz, crad * 2.0f);
  ori.normalise();

}//update

 void 
xSticknade::render(void)
 { 
   if (isVisible(cx,cy,cz, xrad)==false) { return; }

//   updateColor();
   if (cmd != 3 && onMoverId < 0)
   {  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax); }


   if (targid <=0 && cmd != 3)
   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 1.0f);  }

   if (mesh == 0) { xActor::render(); return; }
   setSkin(skin);
    //glColor4f(rgba[0], rgba[1], rgba[2], hp);
//    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], hp);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], rgba[3]);

  //if (focusId == id)  { glColor4f(0, 0, 1, 1);  }

 //   if (walk.onGround) { glColor4f(1,0,0,1); }
 
  enableLight();
//    drawMesh(mesh, cx,cy,cz, &ori, 1.0f);
    drawMesh(mesh, cx,cy,cz, &ori, scale);
  disableLight();

  if (bDebug && isKeyDown(KEY_G)) 
  {
    glColor3f(1,1,1);  setSkin(0);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

 }//render

/*
bool 
xSticknade::handCol(xActor * a) 
{

  //todo -- for grenades change grenade mode with alt mode
  // (add pipe bomb mode?)
//  if (cmd == 13) //grenademode 0
  if (a->hasFlag(FR_SHOOTABLE))
  if (a->hasFlag(FR_MOVER)==false)
  if (a->hasFlag(FR_TARGET))
 // if (a->defeat == false) //ignore dead bodies
  if (a->team != team)
  {
    kill();
    return false;
  }//endif
  

  return xBlob::handCol(a);

}//handcol
*/
