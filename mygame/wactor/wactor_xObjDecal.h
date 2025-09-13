

#pragma once


//its working alright
//but .. need to wait until
//the animmesh is updated
//(to use own skeleton per object etc)



class xObjDecal : public xActor
{
public:
  xMdx4 mesh;


public:
  xObjDecal(void);
  void init(void);
  void update(void);
  void think(void);
  void render(void);
  
  void setExtra(xSaveInfo * xs);

  void gotHit(float d);

};//xthing

REG_ACT_FOR_LOAD(xObjDecal)

xObjDecal::xObjDecal(void)
{
  skin = 0;
  xrad=yrad=zrad=3;
  drawPass = 1;
  hp = 1.0f;
  skin = 24;
  na = 16.0f; //decal size
  asleep = true;
  specType = ST_OBJDECAL;
}//ctor

void 
xObjDecal::setExtra(xSaveInfo * xs) 
{
  xs->setMdx("mesh", &mesh);
}//saveextra

void 
xObjDecal::gotHit(float d) { reload = 1; }

void 
xObjDecal::update(void)
{
  /*
  xActor * a;
  a = getAct(ownerid); if (a==0){dead=true; return;}

  if (reload > 0)
  { hp -= 0.01f;  if (hp<=0.0f) { dead=true; return; } }



  xSkel * xs;
  xs = a->getSkel();
  xBone * xb;
  xb = xs->getBone(mtag);
  
  pos = xb->wpos;
  ori = xb->wori;

  cx = pos.x;
  cy = pos.y;
  cz = pos.z;
*/
  //argh .. need to update the full skeleton for rendering
 //maybe put this actor right after the update of the one its decalled to ?
/*
  //copy over lightmap info
  rgbax[0] = a->rgbax[0];
  rgbax[1] = a->rgbax[1];
  rgbax[2] = a->rgbax[2];

  pos = a->pos; ori = a->ori;

  gamex::xVec3f tmp;
    tmp.setValue(gx,gy,gz);
    a->ori.mulVec3(tmp);
      cx = a->cx + tmp.x;
      cy = a->cy + tmp.y;
      cz = a->cz + tmp.z;
      */
  //putInGrid();
}//update

  
void 
xObjDecal::think(void)
{
  xActor * a;  a = getAct(ownerid); if (a==0){ dead=true; return;}
}//think


void 
xObjDecal::render(void)
{
  xActor * a;  a = getAct(ownerid); if (a==0){ return;}

//  if (isVisible(cx,cy,cz, xrad)==false) { return; }
  if (isVisible(a->cx,a->cy,a->cz, a->yrad)==false) { return; }

  xSkel * xs;  xs = a->getSkel();
  xBone * xb;  xb = xs->getBone(mtag);
  
  scale = xb->wscale.x;
  pos = xb->wpos;  ori = xb->wori;
  cx = pos.x;  cy = pos.y;  cz = pos.z; //for debug only

 //copy over lightmap info
  rgbax[0] = a->rgbax[0];
  rgbax[1] = a->rgbax[1];
  rgbax[2] = a->rgbax[2];


  setSkin(skin);glColor4f(rgba[0]*rgbax[0],rgba[1]*rgbax[1],rgba[2]*rgbax[2], hp);
//  drawMesh(&mesh, pos.x, pos.y, pos.z, &ori, 1.0f, 0);
  drawMesh(&mesh, pos.x, pos.y, pos.z, &ori, scale, 0);

}//render




int stickyObjDecal(float ax, float ay, float az, float r, gamex::xQuat &xq, xMdx4 * mesh, int startFace, int numFace, xMdx4 * targMesh)
{
  int i; int num; int f;  mVertx * v[3];
  float d;  xDecVert * xd;
  int ret;  xSkelTri tri;
  ret = 0;

  gamex::xVec3f avgNorm;
  float n; n = 0.0f;

  float nx,ny,nz;
   nx = xq.getFrontX();
   ny = xq.getFrontY();
   nz = xq.getFrontZ();
  
  r *= r; //needs to be squared

  targMesh->drawFace = 0;
  
  int k;
  int sk, nk;
  sk = startFace * 3;
  nk = numFace * 3;

  //todo -- use lumpmesh
  num =  mesh->numFace*3;
//  for (i=0;i<num;i+=3)
  for (k=0;k<nk; k+=3)
  {
    i = k + sk;
    f = mesh->vecIndex[i];    v[0] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+1];  v[1] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+2];  v[2] = &mesh->vecVert[f]; 
  
    tri.x0 = v[0]->pos.x;    tri.y0 = v[0]->pos.y;    tri.z0 = v[0]->pos.z;
    tri.x1 = v[1]->pos.x;    tri.y1 = v[1]->pos.y;    tri.z1 = v[1]->pos.z;
    tri.x2 = v[2]->pos.x;    tri.y2 = v[2]->pos.y;    tri.z2 = v[2]->pos.z;
    tri.calcNormal(); //oh noes
    d = tri.nx * nx + tri.ny*ny + tri.nz*nz;
   // if (d > 0.0f){continue;}
   // if (d>0.1f) {continue; }

    if (tri.getDist(ax,ay,az, 0) >= r) { continue; }
     int k;  
     int w;
      w = targMesh->drawFace * 3;
     
       targMesh->vecVert[w].pos =   v[0]->pos;
       targMesh->vecVert[w+1].pos = v[1]->pos;
       targMesh->vecVert[w+2].pos = v[2]->pos;

       n+=1.0f; 
       avgNorm.x+=tri.nx;
       avgNorm.y+=tri.ny;
       avgNorm.z+=tri.nz;

     targMesh->drawFace+=1;
     if (targMesh->drawFace>=targMesh->numFace){ break; }

  }//nexti
  if (n != 0.0f ) {  avgNorm /= n; } 
   xq.reset();
    xq.lookAtXYZ(0,0,0,avgNorm.x, avgNorm.y, avgNorm.z);

  return targMesh->drawFace;
}//makeobjdec


void
xObjDecal::init(void)
{
//for animated obj -- need to update skel to current position first 
//(they share a common skeleton) 
//on the other hand we can assume it has been done just before the decal is to be done 

 xActor * a; xSkel * xs; xBone * xb; float in;
 a = getAct(ownerid);  if (a==0){dead=true;return;} 
// xs = a->getSkel(); if (xs==0){dead=true; return;}
 

  xAnimObj * aobj;  
  xSubMesh * sm;
  aobj = requestObj(a->wstr);
  xs = &aobj->skel; 
  xb = xs->getBone(mtag);
 
  sm = aobj->obj.getSub(mtag);
  if (sm==0) { dead=true; return; }
 
 //local ori should be fine and given by xbull like this:
//  gamex::xVec3f ret;    xb->getLocalPos(cx,cy,cz, &ret);

  gamex::xQuat tori;
  tori = ori;
  ori.mul(xb->wori);
/*
    gamex::xQuat tori;
    tori = xb->wori;
    tori.invert();
    tori.mul(ori);
*/

 mesh.initEmpty(xrad>32?64:32);

 cx=gx; cy=gy; cz=gz;

 float r; r = na;
 xMdx4 * m;
 m = &aobj->mesh;

 //new -- tori is now transformed to average normal ori
 stickyObjDecal(cx,cy,cz, r, tori, m, sm->startFace, sm->numFace,    &mesh);

 mesh.decalClean(mesh.drawFace, mesh.drawFace * 3);
 // printf("sticky drawface %d \n", mesh.drawFace);

 tori.rotRoll(ang);
 
 //use averaged normal of hit tris instead?
 /*
   mesh.projectUv(cx, cy, cz,
    tori.getUpX(), tori.getUpY(), tori.getUpZ(),
    tori.getSideX(), tori.getSideY(), tori.getSideZ(),
    r*0.9f, r*0.9f, mesh.drawFace*3);
*/
 //for this decal this gives better results
  // gamex::xVec3f vrgb; vrgb = 1.0f;
  //  mesh.fakePhongUv(cx,cy,cz, r*0.9f, mesh.drawFace*3,  &vrgb,  1.0f ); 

    //tori.reset();
    //tori.lookAtXYZ(0,0,0,avgNorm.x, avgNorm.y, avgNorm.z);
     //tori.rotRoll(ang);

  mesh.projectUv(cx, cy, cz,
    tori.getUpX(), tori.getUpY(), tori.getUpZ(),
    tori.getSideX(), tori.getSideY(), tori.getSideZ(),
    r*0.9f, r*0.9f, mesh.drawFace*3);

  //'send' ori to xBull to use for normal
  ori = tori;


    //so the problem with this
    //is that actor decals are not cut exactly
    //and clamp doesnt work with the atlas
/*
    //todo -- put this in a function
    //(apply sprite uv on decal)
    std::string str;
    str = makeStr("dec%d", int(mrand.getRand()*4));
    xSprite * spr;
    spr = getSprite(str);
    if (spr!=0)
    {
      skin = spr->skin;
      int i; int num; 
      float u, v;
      num = mesh.drawFace * 3;
      for (i=0;i<num;i+=1)
      {
         u = mesh.vecVert[i].u;
         v = mesh.vecVert[i].v;
         mesh.vecVert[i].u = spr->u0 + (spr->u1 - spr->u0) * u;
         mesh.vecVert[i].v = spr->v0 + (spr->v1 - spr->v0) * v;
      }//nexti
    }//endif
*/


  update();


}//init



      