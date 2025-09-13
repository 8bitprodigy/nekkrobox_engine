

#pragma once

//todo -- move this to wactor

//todo -- rework boxmover 
// so its attached to other movers 
// and checks in the regual mover close check if something inside 
// move the chunk particles somehow


//special mover -- no geometry -- giant obb that moves everything inside it 

//todo -- completely disable linetest for this one 

class xBoxTester : public xActor
{
public:
  xBoxTester(void);
  void init(void);
  void update(void);
  void render(void);

  void onPush(float ax, float ay, float az);
};//boxtester

REG_ACT_FOR_LOAD(xBoxTester)

xBoxTester::xBoxTester(void)
{
  printf("created boxtester \n");
  xrad = 16;
  yrad = 16; 
  zrad = 16;
  crad = 16;
  specType = ST_BOXMOVER;
}//boxtester

void 
xBoxTester::init(void)
{
  pos.setValue(cx,cy,cz);
}//init

void
xBoxTester::onPush(float ax, float ay, float az)
{
 pos.setValue(ax,ay,az);
 asleep = false;
}//onpush


void 
xBoxTester::update(void)
{
  cx = pos.x;
  cy = pos.y;
  cz = pos.z;
  putInGrid();
  asleep = true;
}//update

void 
xBoxTester::render(void)
{
  
  xSolid * xs;
  xMdx4 * mesh;
  mesh = requestMesh("bonus");
  //xs = addSolidAdd(mesh);
  xs = addSolidMesh(mesh);
   xs->skin = 92;
   xs->pos = pos;
   xs->ori.reset();

}//update






class xBoxMover : public xMover
{
public:
  xBoxMover(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void render(void);
  bool handCol(xActor * a);

public:
  void frameStart(void);
  //void pushChunk(gamex::xVec3f & p);

  bool isInside(float ax, float ay, float az);
};//xBoxMover

REG_ACT_FOR_LOAD(xBoxMover)

xBoxMover::xBoxMover(void)
{
  hp = 5000; //non destructable
  flags = FR_MOVER;
  flags |= FR_NOMOVE;
  flags |= FR_NODECAL;
  //flags |= FR_BOXMOVER;
  
  specType = ST_BOXMOVER;
  //drawPass = 3;

}//ctor


void 
xBoxMover::onKilled(void)
{

}//onkilled


void
xBoxMover::init(void)
{
  xMover::init();
  
  //mesh is used for setting the obb
  //but cmesh is not used 

//  cmesh.clear();

}//init

void
xBoxMover::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xBoxMover::frameStart(void)
{
  int i; xChunk * a;
  for (i = 0; i < chunkList.it; i+=1)
  {
    a = chunkList.vecChunk[i];
    //-1 not assigned to boxmover
    // 0 ignore boxmover
    if (a->boxId >= 0) { continue; }
    if (pointObbTest(&a->pos, 8.0f, 1.0f, 
     &colob.pos, &colob.ori, &colob.min, &colob.max)==false)
    { continue; }
    a->boxId = id;
   // printf("set chunk %d %d \n",gt, a);

  }//nexti
}//framestart

 
bool 
xBoxMover::isInside(float ax, float ay, float az)
{
  gamex::xVec3f p;
  p.setValue(ax,ay,az);
  return pointObbTest(&p, 8.0f, 1.0f, 
     &colob.pos, &colob.ori, &colob.min, &colob.max);

}//isinside

//moved to xmover
/*
void 
xBoxMover::pushChunk(gamex::xVec3f & p)
{
  gamex::xVec3f v;
  colob.getLocalPos(p.x,p.y,p.z, &v);
  colob.nori.mulVec3(v);
  p.x = colob.npos.x + v.x;
  p.y = colob.npos.y + v.y;
  p.z = colob.npos.z + v.z;
 
}//pushchunk
*/

//todo -- overlapping boxmovers 
//might move an actor twice
// .. how to fix that .. ?

bool 
xBoxMover::handCol(xActor * a) 
{
 // if (a->id == playerId && a->onMoverId <= 0)
 // { printf("boxmover player to push in air %d \n", gt); }

  if (a->hasFlag(FR_MOVER))  { return true;  }
  if (a->hasFlag(FR_NOMOVE)) { return true;  }
           

  if (a->onMoverId > 0) { return true; } //already on a mover

//           if (this->hasFlag(FR_BOXMOVER) && pointObbTest(&a->pos,a->crad, 1.0f, 
//         &colob.pos, &colob.ori, &colob.min, &colob.max))
//       { colob.bHit = true; }

  if (pointObbTest(&a->pos,a->crad, 1.0f, 
    &colob.pos, &colob.ori, &colob.min, &colob.max)==false)
  {return true; }


  //push position
  gamex::xVec3f v;
  colob.getLocalPos(a->pos.x, a->pos.y, a->pos.z, &v);
  colob.ori.mulVec3(v);
  v.x = colob.pos.x + v.x;
  v.y = colob.pos.y + v.y;
  v.z = colob.pos.z + v.z;

    wob.lineTest(&a->pos, &v, 3.0f, true); //check if pushed into world
     if (wob.bHit == false)  
    { a->onPush(v.x,v.y,v.z); }

  //rotate angle
   float ax,ay;  float bx,by;  float ta, ta2;
      ax = prevOri.getFrontX();
      ay = prevOri.getFrontZ();
      bx = colob.ori.getFrontX();
      by = colob.ori.getFrontZ();
      //not good -- distance can be quite small 
      //if (getMagx(ax-bx,ay-by)<1.0f) { return; }
      //there might be errors on very low numbers -- we need this check
      if (getMagx(ax-bx,ay-by)<0.0001f) { return true; }
      
      ta = atan2f(ay, ax);
      ta2 = atan2f(by, bx);
      //printf("%d axay %0.4f %0.4f bxby %0.4f %0.4f   ta %0.4f ta2 %0.4f \n",gt,ax,ay,bx,by, ta,ta2);
      ta = angDiff(ta,ta2);
      ta = -ta;
      //{ printf("%d ta %0.4f  %0.4f \n",gt, ta, ta2);   }
     // if (ta < -1.0f) { printf("%d  dist %0.2f   ta %0.4f  %0.4f \n",gt, getMagx(ax-bx,ay-by), ta, ta2);  }
     // printf("ta %0.2f \n", ta);
      //assume invalid (just in case -- a better check but limits rotation possible)             
      if (ta<-0.3f || ta>0.3f) { ta=0.0f; }
    
       a->onYawPush(ta);


  /*
  gamex::xVec3f v;
    colob.getLocalPos(a->pos.x, a->pos.y, a->pos.z, &v);
    colob.ori.mulVec3(v);
    v.x = colob.pos.x + v.x;
    v.y = colob.pos.y + v.y;
    v.z = colob.pos.z + v.z;
    wob.lineTest(&a->pos, &v, 4.0f, true); //check if pushed into world
     if (wob.bHit == false)  
     {
       a->onPush(v.x,v.y,v.z);
       a->onYawPush(ang);
     
     }
*/

  return true;
}//handcol
   

void 
xBoxMover::render(void)
{

  if ((bDebug && isKeyDown(KEY_G)) == false ) { return; }

  //xMover::render(); 

  // do i have a draw obb function somewhere?
  // update:
   //  xSegmentBox.cpp
  //  void drawObb(float scale, gamex::xVec3f  bpos, gamex::xQuat bori, 
  //              gamex::xVec3f bmin, gamex::xVec3f  bmax)

  //just use the debug part 
  
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      setSkin(0); glColor4f(0.8,0.8,1,1);
       drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
     glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);




  float m[16];
  gamex::xVec3f p;
  gamex::xQuat o;
  gamex::xVec3f w0;
  gamex::xVec3f w1;
  p = colob.pos;
  o = colob.ori;

  w0 = colob.min;
  w1 = colob.max;

  setSkin(0);
  glColor4f(0,0,0,1);
     glPushMatrix();
          glTranslatef(p.x,p.y,p.z);
          o.setMatrix(m); glMultMatrixf(m); 
       // glScalef(sf, sf, sf);  

        xDraw::fillCube3(w0.x, w0.y, w0.z, 5,5,5);
        xDraw::fillCube3(w1.x, w1.y, w1.z, 5,5,5);

        xDraw::drawCube2(w0.x,w0.y,w0.z,w1.x,w1.y,w1.z);

     glPopMatrix();
    
}//render


/*
//ok so if we hit anything inside a boxmover
//it will be parented to it 
//(unless we hit something that is not a mover)

//get first box mover for particles
int getBoxMover(float ax, float ay, float az, float rad)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1;
  float ta; float d; xActor * ret; float dist;
  gamex::xVec3f p;
  xColOb * ob;

  x0 = ax-rad; z0 = az-rad; y0 = ay-rad;
  x1 = ax+rad; z1 = az+rad; y1 = ay+rad;
    
  num = mgrid.rectQuery(x0, z0, x1-x0, z1-z0); 
  

  ret = 0; dist = 999999.0f;

  p.setValue(ax,ay,az);

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
			if (a->dead) { continue; }
      if (a->hp <=0.0f ){continue; } //defeated
      if ((a->flags & FR_BOXMOVER) == 0) { continue; } 
       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

       ob = a->getColob(); if (ob==0){continue;}

       if (pointObbTest(&p, rad, 1.0f, &ob->pos, &ob->ori, &ob->min, &ob->max))
        {return a->id; }
    }//nextk
  }//nexti

  return 0;
};//gettargxz
*/
