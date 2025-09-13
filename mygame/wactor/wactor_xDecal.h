
#pragma once 


//WORLD decal

// cmd 0 auto decal
// cmd 1 permanent decal


class xDecal : public xActor
{
public:
  xMdx4 mesh;
public:
  void setExtra(xSaveInfo * xs);
public:
    xDecal(void);

    void init(void);
    void gotHit(float d);
    void update(void); 
    void render(void);

    void onLightMap(void);

    void setDecal(xColOb * ob, float roll=0.0f);

  
};//xDecal

REG_ACT_FOR_LOAD(xDecal)


void xDecal::setExtra(xSaveInfo * xs) 
{
  //todo -- better optimisation for creating decals
  xs->setMdx("mesh", &mesh);

  if (cmd == 1 && xs->isLoadMode())
  {
    skin = getSurfSkin(wname);
  }//endif
}//saveextra


xDecal::xDecal(void)
  {
    drawPass = 1;

    
    xrad=16.0f;

    vx=0;vy=1;vz=0;
    hp = 2.0f;
    skin = 24;
     wallhit=  -1; //grpid of hit tri
    fireTime = -1; //set to > 0 to limit decal to hit grp
    asleep = true;
    rgbax[0] = 1.0f;
    rgbax[1] = 1.0f;
    rgbax[2] = 1.0f;
    rgbax[3] = 1.0f;
    cmd = 0;
    wstr = "none";
  }//ctor

void xDecal::init(void)
  { 
  //  printf("init %d %d  %0.2f \n", gt,id, xrad);

    //is this still used .. ??
    /*
    if (cmd == 1)
    {
      loadMesh(&mesh, dataDir+""+mapName+"/"+wstr+".mdx4");
      if (mesh.numFace == 0) { dead = true; return; }
        xrad = (mesh.max.x - mesh.min.x)*0.5f;
        yrad = (mesh.max.y - mesh.min.y)*0.5f;
        zrad = (mesh.max.z - mesh.min.z)*0.5f;
        xrad = yrad = zrad = getMag3(xrad,yrad,zrad); 
      return;
    }//endif
    */

    mesh.initEmpty(xrad>32?64:32);
    yrad = xrad;
    zrad = xrad;
    //yrad=zrad = xrad; //only matters for debug

    //xrad = 64.0f;

    //skin = 32;

  //  setDecal(&wob, 0.0f);

 //  printf("before setdecal %d %d  %0.2f \n", gt,id, xrad);

    setDecal(&wob, ang);

    if (mesh.drawFace<=0) {dead=true;return; }

      //  onEvent(E_LIGHTMAP_CHANGE);

    onLightMap();

    //if (isWaterAt(cx+vx*8, cy+vy*8, cz+vz*8)) { flags |= FR_INWATER; }
  }//init

void xDecal::gotHit(float d) { asleep = false;}

void xDecal::update(void)
{ hp -= 0.01f;  if (hp<=0.0f) { dead=true; return; } }


extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);


void 
xDecal::onLightMap(void)
{
    float ms; ms = -16.0f; ms = -32.0f;
      lineTestLmapRgb(cx+vx*8, cy+vy*8, cz+vz*8, cx+vx*ms,cy+vy*ms,cz+vz*ms, this->rgbax);
      //printf("lmap [%0.2f][%0.2f][%0.2f] \n", rgbax[0], rgbax[1], rgbax[2]);
}//onlight


  /*
  virtual void onEvent(int e)
  {
    float ms; ms = -16.0f; ms = -32.0f;
      lineTestLmapRgb(cx+vx*8, cy+vy*8, cz+vz*8, cx+vx*ms,cy+vy*ms,cz+vz*ms, this->rgbax);

  }//onevent
*/



void 
xDecal::render(void)
{  

  //if (inVisRad(cx,cy,cz, xrad)==false) { return; }
  //if (wfrust.isPointIn2(cx,cy,cz, xrad)==false) { return; }

   if (isVisible(cx, cy, cz, xrad)==false) { return; }


   if (cmd == 1)
   {
    setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(&mesh, cx,cy,cz,  &ori, 1.0f); 
    return;
   }//endif
  
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2],  hp>rgba[3]?rgba[3]:hp);
    setSkin(skin);
    drawMesh(&mesh, cx,cy,cz,  0, 1.0f); 

}//render



 


static void makeDecal(xColOb * ob, float ax, float ay, float az, float size, 
    float nx, float ny, float nz, float roll,  xMdx4 * mesh, int onlyGrp = -1)
{  
  static xCutMan cman;
  gamex::xVec3f norm;  gamex::xQuat ori;  gamex::xVec3f smin, smax;
  smin.setValue(ax-size,ay-size,az-size);
  smax.setValue(ax+size,ay+size,az+size);
  cman.setBox(smin,smax);
  
  mesh->drawFace = 0;
  
  //todo -- normal (reject backward facing walls)
  norm.setValue(nx,ny,nz); norm.normalise();
    ob->colMesh->rect.getDecalMesh(&cman,smin,smax, mesh, &norm, onlyGrp, SF_NODECAL);

    norm.normalise();
    nx = norm.x; ny = norm.y; nz = norm.z; //use averaged normal
  //printf("average norm %0.2f %0.2f %0.2f \n",nx,ny,nz);
  ori.lookAtXYZ(0.0f,0.0f,0.0f, nx,ny,nz);
  ori.rotRoll(roll);

  mesh->projectUv(ax,ay,az,
    ori.getUpX(), ori.getUpY(), ori.getUpZ(),
    ori.getSideX(), ori.getSideY(), ori.getSideZ(),
    size*0.9f, size*0.9f, mesh->drawFace*3);
  //printf("getdecal %d \n", mesh->drawFace);
}//getdecal


 void 
 xDecal::setDecal(xColOb * ob, float roll)
 {
  // printf("setdecal %d %d  %0.2f \n", gt,id, xrad);
   makeDecal(ob, cx,cy,cz, xrad, vx,vy,vz,roll, &mesh, fireTime > 0? wallhit: -1);
    mesh.decalClean(mesh.drawFace, mesh.drawFace * 3);
    mesh.moveMesh(-cx,-cy,-cz);
 }//setdecal
 
 