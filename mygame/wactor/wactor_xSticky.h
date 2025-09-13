

#pragma once


#define MAXDVERT 384 

class xSticky : public xActor
{
public:
  xMdx4 mesh;

  //xDecVert vecVert[MAXDVERT];
  //int numVert;  

public:
  xSticky(void);
  void init(void);
  void update(void);
  void render(void);
  
  void setExtra(xSaveInfo * xs);

  void gotHit(float d);

};//xthing

REG_ACT_FOR_LOAD(xSticky)

xSticky::xSticky(void)
{
  skin = 0;
  xrad=yrad=zrad=3;
  drawPass = 1;
  hp = 1.0f;
  skin = 24;
  na = 16.0f; //decal size
}//ctor

void 
xSticky::setExtra(xSaveInfo * xs) 
{
  xs->setMdx("mesh", &mesh);
}//saveextra

void 
xSticky::gotHit(float d) { reload = 1; }

void 
xSticky::update(void)
{
  xActor * a;
  a = getAct(ownerid); if (a==0){dead=true; return;}

  if (reload > 0)
  { hp -= 0.01f;  if (hp<=0.0f) { dead=true; return; } }

  //copy over lightmap info
  rgbax[0] = a->rgbax[0];
  rgbax[1] = a->rgbax[1];
  rgbax[2] = a->rgbax[2];
  
  scale = a->scale;

  pos = a->pos; ori = a->ori;

  gamex::xVec3f tmp;
    tmp.setValue(gx,gy,gz);
    a->ori.mulVec3(tmp);
      cx = a->cx + tmp.x;
      cy = a->cy + tmp.y;
      cz = a->cz + tmp.z;
  //putInGrid();
}//update


extern int heldAct;

void 
xSticky::render(void)
{
  if (isVisible(cx,cy,cz, xrad)==false) { return; }

  if (ownerid == heldAct) { return; }

  //update vertex positions
  if (hasFlag(FR_VERTANIM))
  { 
    xActor * a;   a = getAct(ownerid); if (a==0){return;}
    xMdx4 * am;   am = a->getMesh(); if (am == 0) { return; }
    int i; int num;
    num = mesh.drawFace * 3;
    //todo -- for this to work the number of faces
    //used to generate the decal shouldnt change
    for (i=0;i<num;i+=1)
    {
      mesh.vecVert[i].pos = am->vecVert[ mesh.vecVert[i].rgba ].pos;
    }//nexti
  
  }//endif

  //scale doesnt seem to work..
  //todo -- take scale into account
  setSkin(skin);glColor4f(rgba[0]*rgbax[0],rgba[1]*rgbax[1],rgba[2]*rgbax[2], hp);
//  drawMesh(&mesh, pos.x, pos.y, pos.z, &ori, 1.0f, 0);
  drawMesh(&mesh, pos.x, pos.y, pos.z, &ori, scale, 0);

/*
  if (bDebug && isKeyDown(KEY_G))
  {
   setSkin(0); glColor3f(1,1,1); 
   xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);
  }
  */
}//render


//basenorm .. direction of the bullet hit
int stickyDecal(float ax, float ay, float az, float r, gamex::xVec3f vn,
              gamex::xQuat &xq, xMdx4 * mesh,  xMdx4 * targMesh)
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

  //todo -- use lumpmesh
  num =  mesh->numFace*3;
  for (i=0;i<num;i+=3)
  {
    f = mesh->vecIndex[i];    v[0] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+1];  v[1] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+2];  v[2] = &mesh->vecVert[f]; 
  
    tri.x0 = v[0]->pos.x;    tri.y0 = v[0]->pos.y;    tri.z0 = v[0]->pos.z;
    tri.x1 = v[1]->pos.x;    tri.y1 = v[1]->pos.y;    tri.z1 = v[1]->pos.z;
    tri.x2 = v[2]->pos.x;    tri.y2 = v[2]->pos.y;    tri.z2 = v[2]->pos.z;
    tri.calcNormal(); //oh noes

    d = tri.nx * nx + tri.ny*ny + tri.nz*nz;
    
    //dot product to bullet dir
    // d = tri.nx * vn.x + tri.ny*vn.y + tri.nz*vn.z;
     if (d > 0.0f){continue;}

    if (tri.getDist(ax,ay,az, 0) > r) { continue; }
     int k;  
     int w;
      w = targMesh->drawFace * 3;
     
       targMesh->vecVert[w].pos =   v[0]->pos;
       targMesh->vecVert[w+1].pos = v[1]->pos;
       targMesh->vecVert[w+2].pos = v[2]->pos;

       //new -- store indices
        targMesh->vecVert[w].rgba = mesh->vecIndex[i];
        targMesh->vecVert[w+1].rgba = mesh->vecIndex[i+1];
        targMesh->vecVert[w+2].rgba = mesh->vecIndex[i+2];

       n+=1.0f; 
       avgNorm.x+=tri.nx;
       avgNorm.y+=tri.ny;
       avgNorm.z+=tri.nz;

     targMesh->drawFace+=1;
     if (targMesh->drawFace>=targMesh->numFace){ break; }

   // if (ret>=maxVert) { break; }
  
  }//nexti

  if (n != 0.0f ) {  avgNorm /= n; }  
   xq.reset();
    xq.lookAtXYZ(0,0,0,avgNorm.x, avgNorm.y, avgNorm.z);

  return targMesh->drawFace;
}//makedec


void
xSticky::init(void)
{
 xActor * a;  
 xMdx4 * m;
 a = getAct(ownerid); if (a==0){dead=true;return;} 
  m = a->getMesh(); if (m == 0){dead=true;return;}

  if (a->scale == 0.0f){ dead=true;return;}

  if (a->hasFlag(FR_VERTANIM))
  { flags |= FR_VERTANIM; }

 float r;
 r = 16.0f; 
 r = na;
 r *= (1.0f / a->scale);

 gamex::xQuat tori;
  tori = a->ori;
  tori.invert();
  tori.premul(ori);
  tori.normalise();
 
 // printf("%d new sticky skin:%d \n",gt,skin);
 
 mesh.initEmpty(xrad>32?64:32);

 cx=gx; cy=gy; cz=gz;
 
 stickyDecal(cx,cy,cz, r, ori.getFront(), tori, m,  &mesh);
 mesh.decalClean(mesh.drawFace, mesh.drawFace * 3);
 // printf("sticky drawface %d \n", mesh.drawFace);

 tori.rotRoll(ang);
 
   mesh.projectUv(cx, cy, cz,
    tori.getUpX(), tori.getUpY(), tori.getUpZ(),
    tori.getSideX(), tori.getSideY(), tori.getSideZ(),
    r*0.9f, r*0.9f, mesh.drawFace*3);

  update();

  /*
 projectDecUv(cx, cy, cz,
        tori.getUpX(),   tori.getUpY(),   tori.getUpZ(),
        tori.getSideX(), tori.getSideY(), tori.getSideZ(),
        r*0.9f, r*0.9f, vecVert,  numVert);
*/

}//init



      