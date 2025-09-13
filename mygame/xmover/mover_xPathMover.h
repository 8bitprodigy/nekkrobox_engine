

#pragma once


class xPathMover : public xMover
{
public:
  xPath path;
  gamex::xVec3f ppos;
  gamex::xQuat pori;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathMover(void);
  void init(void);
 // void onKilled(void);
  void updateColor(void);
  void onMove(void);
  void render(void);
  void linkToActor(xActor * a);
  
  void pushAct(xActor * a);

};//xPathMover

REG_ACT_FOR_LOAD(xPathMover)

xPathMover::xPathMover(void)
{
//  hp = 5000; //non destructable
 // hp = 9000;
 // flags |= FR_NODECAL;
  //drawPass = 3;
  nz = 1.0f;
}//ctor

//i dont remember why was this disabled
/*
void 
xPathMover::onKilled(void)
{

}//onkilled
*/

void 
xPathMover::setExtra(xSaveInfo * xs)
{
  xMover::setExtra(xs);
  xs->setPath("path", &path);
}//setextra


void
xPathMover::init(void)
{
  xMover::init();

  xPath * p;
  p = vecPath.getPath(wname);
  if (p == 0)
  { path.loadPath( mapDir+"/"+wname+".path"); }
  else { path.copyPath(p); }  

  //nah need to fix this in exporter
  // path.getFrame(0, mpos, mori); 

  //printf("path loaded %d  exist %d \n", path.numNode,   (isDataExist( mapDir+"/"+wname+".path") ? 1:0));
}//init

void
xPathMover::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xPathMover::linkToActor(xActor * a) 
{
  xMover::linkToActor(a);

  ppos = mpos;
  pori = mori;
}//linktoactor


void 
xPathMover::onMove(void)
{
  //if (isKeyDown(KEY_J)==false){return;}

  if (path.numNode<=0){return;}


  //mz is used for speed 
  curFrame += speed; //mz; //0.25f * mz;

  if (canJump && curFrame >= path.numNode-1){curFrame=0;}
  if (curFrame >= path.numNode)
  { curFrame = 0; }

  int f0, f1;
  f0 = floorf(curFrame);
 // if (canJump)
 // { f1 = f0+1; if (f1>=path.numNode) { f1=path.numNode-1; }}
  //else { f1 = (f0 + 1) % path.numNode; }
  f1 = (f0 + 1) % path.numNode;
  //if (f1 >= path.numNode){f1 = 0;}
  float u;
  u = curFrame - float(f0);

  gamex::xVec3f p0,p1;
  gamex::xQuat q0,q1;

  path.getFrame(f0, p0, q0);
  path.getFrame(f1, p1, q1);

  if (ownerid > 0)
  {
    
     mpos = (p0 + (p1-p0) * u);
     mori.nlerp(q0, q1, u); mori.normalise();
     attachUpdate(ownerid);
     return;
  
  }//enndif

  colob.npos = p0 + (p1-p0) * u;
  colob.nori.nlerp(q0, q1, u); colob.nori.normalise();



}//onmove

void 
xPathMover::render(void)
{
  xMover::render();

  if (bDebug && isKeyDown(KEY_H))
  {
    setSkin(0);
    glColor4f(1,1,1,1);

    int i; gamex::xVec3f p, pw;
    for (i=0;i<path.numNode;i+=1)
    {
      p =  path.vecPnt[i];
      xDraw::drawCube3(p.x,p.y,p.z,8,8,8);
      if (i<path.numNode-1)
      {
        pw = path.vecPnt[i+1];
        drawLine5(p.x,p.y,p.z,  pw.x,pw.y,pw.z, 3);
      }
    }//nexti
  }//endif

}//render


//lifted from xBoulder
void 
xPathMover::pushAct(xActor * a)
{
  if (hasFlag(FR_CRUSHER)==false)
  { xMover::pushAct(a); /*printf("nocrusher flag \n");*/ return; }

  if (a->hp <= 0.0f) { return; }

  gamex::xVec3f spos;
  spos = a->pos;

  //only check if not instagib
  if (dmg <= 100.0f)
  {
  //  printf("%d special push %d %d \n",gt, id, a->id);
    //so now you can run after it and dont get damaged
    spos.x -= a->vx;  spos.y -= a->vy;  spos.z -= a->vz;

    //do it twice and we are in business
    //you can travel on top of the boulder even
    spos.x -= a->vx;  spos.y -= a->vy;  spos.z -= a->vz;
  }//endif

    colob.getClosest(&spos, a->crad);

    //instagib
    if (dmg > 100.0f  && a->onMoverId == id)
    { a->gotHit(dmg); return; }

  if (colob.bHit)
  { 
   float d;
    d = (colob.colPos - a->pos).getMag();
   //of course this crushes you if you are not in the way as well
   //if (d < a->crad+8.0f) { a->gotHit(10); }
   if (hasFlag(FR_SOFTCRUSHER)==false)
   {
      if (d < a->crad+8.0f) { a->gotHit(dmg); }
      return;
   }
   else
   {
     //ok this was to be for elevators moving up
   //but it gets rid of other crushing
 
     if (d < a->crad+8.0f) 
     {
       //no good -- this also triggers
       //if close to a wall
       //wob.getClosest(&a->pos, a->crad);

       
       //this works better
       spos = colob.colPos;
       wob.getClosest(&spos, a->crad);
       if (wob.bHit)
       {
        // float dot;
       //  dot = wob.lastNorm.x * vx +  wob.lastNorm.y * vy +  wob.lastNorm.z * vz;
        // printf("%d dot %0.2f -- %0.2f %0.2f %0.2f  \n",gt,dot, wob.lastNorm.x, wob.lastNorm.y, wob.lastNorm.z);

         d = (wob.colPos - a->pos).getMag();
         if (d < a->crad+8.0f) { a->gotHit(dmg); }
       }
     }//endif5

   }//endif3

  }//endif

  //it seems the pushing out already works
  //and not hurting when not moving also works
  //puts itself to sleep at end of path
  xMover::pushAct(a);

}//pushact



