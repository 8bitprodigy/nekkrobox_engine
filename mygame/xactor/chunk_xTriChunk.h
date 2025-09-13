

#pragma once


class xTriChunk : public xActor
{
public:
  xVecChunk vecChunk;
public:
  void setExtra(xSaveInfo * xs);
public:
  xTriChunk(void);
  void init(void);
  void update(void);
  void render(void);

};//xTriChunk

REG_ACT_FOR_LOAD(xTriChunk)

xTriChunk::xTriChunk(void)
{
  xrad=yrad=zrad=64;
  cmd = 64; //numchunk

  forceSamp = true; //special case

  drawPass = 2;
  skin = 33; //spark 
  na = -2.0f; //-1.1f; //dot for bounce
  gy = -0.3f;
}//ctor
  
void 
xTriChunk::setExtra(xSaveInfo * xs)
{

  if (xs->isLoadMode())
  {  
    vecChunk.init(cmd); 
    skin = getSurfSkin(wstr);
  }

  xs->setVecChunk("vecChunk", &vecChunk);
}//setextra


void xTriChunk::init(void)
{
  if (cmd<4){cmd=4;}
  if (cmd>1024){cmd=1024;}
  vecChunk.init(cmd);
  /*
  int n; int i;
  n = vecChunk.maxChunk;
  for (i=0;i<n;i+=1)
  {
    xChunk * a;
    a = vecChunk.addChunk();
     a->pos.setValue(cx,cy,cz);
     a->vel.x = mrand.getRand2()*mx+vx*mrand.getRand();
     a->vel.y = mrand.getRand2()*my+vy*mrand.getRand();
     a->vel.z = mrand.getRand2()*mz+vz*mrand.getRand();
     a->rgba[0] = rgba[0];
     a->rgba[1] = rgba[1];
     a->rgba[2] = rgba[2];
     a->rgba[3] = rgba[3]; 
     a->size = 12+mrand.getRand()*5;
     a->rad = a->size;
     a->hp = 250.0f;
     a->fade = 0.008f + mrand.getRand()*0.015f;
  }//nexti
  */
}//init

void 
xTriChunk::update(void)
{

  vecChunk.updateChunk(na, gy);
 if (vecChunk.numChunk <= 0) { dead = true; }
 
}//update

void 
xTriChunk::render(void)
{

  //why its not the right skin
  //.. and how to save it..?
  setSkin(skin);
  //setSkin(waveSkin);
  //setSkin(33);
 // printf("trichunk skin %d \n", skin);
//    vecChunk.renderChunk();
    vecChunk.renderTri();

  if (bDebug && isKeyDown(KEY_G))
  {

  //  xActor::render();
    setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
     glColor4f(1, 1, 1, 1);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

}//render


void triShatter(xMdx4 * mesh, float * m, int skin, float rc, float gc, float bc)
{
  xTriChunk * a;
  xChunk * p;
  int i, num; xTri temp;
  mVertx * mv;
  num = mesh->numFace * 3; //get from param?

  a = new xTriChunk();
   a->cmd = mesh->numFace;
   a->skin = skin;
   a->rgba[0] = rc;
   a->rgba[1] = gc;
   a->rgba[2] = bc;
   a->na = -1.25f; //bounce factor
  addAct(a);
  num = a->cmd * 3;

  printf("trishatter %d %d \n", gt, num);

  //(limit faces? option to use lod indices?)
  for (i=0;i<num;i+=3)
  {
    
    p = a->vecChunk.addChunk();

    mv = &mesh->vecVert[mesh->vecIndex[i]];
     p->uv[0] = mv->u; 
     p->uv[1] = mv->v;
     p->vert[0].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[0].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[0].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+1]];
     p->uv[2] = mv->u; 
     p->uv[3] = mv->v;
     p->vert[1].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[1].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[1].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+2]];
     p->uv[4] = mv->u; 
     p->uv[5] = mv->v;
     p->vert[2].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[2].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[2].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

     p->pos = (p->vert[0] + p->vert[1] + p->vert[2]) * 0.33f;
     p->vert[0] -= p->pos;
     p->vert[1] -= p->pos;
     p->vert[2] -= p->pos;

     p->rgba[0] = rc;
     p->rgba[1] = gc;
     p->rgba[2] = bc;

     gamex::xVec3f norm;
     norm.setCross(p->vert[0]-p->vert[1], p->vert[0]- p->vert[2]);
     norm.normalise();

    // p->vel = norm * 8.0f;
     p->vel = norm * 1.0f;

     p->vel.x += fxrand.getRand2() * 6.0f;
     p->vel.y += fxrand.getRand2() * 6.0f;
     p->vel.z += fxrand.getRand2() * 6.0f;

     p->fade = 0.005f + fxrand.getRand()*0.011f;
     p->hp = 256.0f;

  }//nexti  
}//meshshatter





void triShatterGlass(xMdx4 * mesh, float * m, int skin, float rc, float gc, float bc)
{
  xTriChunk * a;
  xChunk * p;
  int i, num; xTri temp;
  mVertx * mv;
  num = mesh->numFace * 3; //get from param?

  a = new xTriChunk();
   a->cmd = mesh->numFace;
   a->skin = skin;
   a->wstr = getSurfSkinName(skin);
   a->rgba[0] = rc;
   a->rgba[1] = gc;
   a->rgba[2] = bc;
   a->na = -1.25f; //bounce factor
  addAct(a);
  num = a->cmd * 3;

  //(limit faces? option to use lod indices?)
  for (i=0;i<num;i+=3)
  {
    
    p = a->vecChunk.addChunk();

    mv = &mesh->vecVert[mesh->vecIndex[i]];
     p->uv[0] = mv->u; 
     p->uv[1] = mv->v;
     p->vert[0].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[0].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[0].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+1]];
     p->uv[2] = mv->u; 
     p->uv[3] = mv->v;
     p->vert[1].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[1].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[1].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+2]];
     p->uv[4] = mv->u; 
     p->uv[5] = mv->v;
     p->vert[2].x = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
     p->vert[2].y = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
     p->vert[2].z = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

     p->vert[0].x += mrand.getRand2()*8.0f;
     p->vert[0].y += mrand.getRand2()*8.0f;
     p->vert[0].z += mrand.getRand2()*8.0f;
     p->vert[1].x += mrand.getRand2()*8.0f;
     p->vert[1].y += mrand.getRand2()*8.0f;
     p->vert[1].z += mrand.getRand2()*8.0f;
     p->vert[2].x += mrand.getRand2()*8.0f;
     p->vert[2].y += mrand.getRand2()*8.0f;
     p->vert[2].z += mrand.getRand2()*8.0f;


     p->pos = (p->vert[0] + p->vert[1] + p->vert[2]) * 0.33f;
     p->vert[0] -= p->pos;
     p->vert[1] -= p->pos;
     p->vert[2] -= p->pos;

     p->rgba[0] = rc;
     p->rgba[1] = gc;
     p->rgba[2] = bc;

     gamex::xVec3f norm;
     norm.setCross(p->vert[0]-p->vert[1], p->vert[0]- p->vert[2]);
     norm.normalise();

    // p->vel = norm * 8.0f;
     p->vel = norm * 1.0f;

     p->vel.x += fxrand.getRand2() * 6.0f;
     p->vel.y += fxrand.getRand2() * 6.0f;
     p->vel.z += fxrand.getRand2() * 6.0f;

     p->fade = 0.005f + fxrand.getRand()*0.011f;
     p->hp = 256.0f;

  }//nexti  
}//trishatterglass
