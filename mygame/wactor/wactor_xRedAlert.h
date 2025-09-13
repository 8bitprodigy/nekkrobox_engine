
#pragma once 

// cmd 0 auto decal
// cmd 1 permanent decal


class xRedAlert : public xActor
{
public:
  xMdx4 mesh;

public:
    void setExtra(xSaveInfo * xs);
public:
    xRedAlert(void);

    void init(void);
    void update(void); 
    void render(void);
};//xRedAlert

REG_ACT_FOR_LOAD(xRedAlert)

void xRedAlert::setExtra(xSaveInfo * xs) 
{
  xs->setMdx("mesh", &mesh);
}//saveextra


xRedAlert::xRedAlert(void)
  {
    drawPass = 1;
    skin = SKIN_REDALERT;
    asleep = true;




    rgba[0] = 1.00f;
    rgba[1] = 0.10f;
    rgba[2] = 0.10f;

    rgba[3] = 0.50f;
  }//ctor

extern xCutMan cutMan;

void xRedAlert::init(void)
{  
  gamex::xVec3f smin, smax; xColOb * ob;
  ob = &wob;

  crad = getMag3(xrad,yrad,zrad);

  //todo -- caustic meshes will be large, use a getoptdecalmesh function or something
  mesh.initEmpty(2048);
  mesh.drawFace = 0;

  smin.setValue(cx-xrad, cy-yrad, cz-zrad);
  smax.setValue(cx+xrad, cy+yrad, cz+zrad);
  cutMan.setBox(smin,smax);  

  ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, &mesh, 0, -1, 0);
  mesh.decalClean(mesh.drawFace, mesh.drawFace * 3);
 
  //use a cheap box mapping instead?
  //just capture the original uv?

 // gamex::xVec3f rgb; rgb.setValue(1,1,1);
 // mesh.fakePhongUv(cx,cy,cz, 128, mesh.drawFace*3,  &rgb, 1.0f ); 

  float r;
  r = getMag(smax.x-smin.x, smax.z-smin.z) * 0.5f;
  mesh.planeUvXZ(cx, cz,  r, -1);
  mesh.moveUV(-0.5f, -0.5f);

  /*
      skin = SKIN_FTEST;
      rgba[0] = 1.0f;
      rgba[1] = 1.0f;
      rgba[2] = 1.0f;
      rgba[3] = 1.0f;
 */

  /*
  //ABGR?
  //rem its additive so all colors count
  //dont show caustics on top of water surface
  int i; int num;
  num = mesh.numVert;
  for (i=0;i<num;i+=1)
  {
   // mesh.vecVert[i].rgba=0xFFffFFff;
   if (abs(mesh.vecVert[i].pos.y - smax.y)<16.0f)
   { mesh.vecVert[i].rgba = 0; }
   else { mesh.vecVert[i].rgba= 0xff535353; }
  }//nexti
*/

  //convert ang to radian
  ang *= (3.1415f / 180.0f);

}//init

void xRedAlert::update(void)
{ 

}//update



void 
xRedAlert::render(void)
{  
   if (isVisible(cx, cy, cz, crad)==false) { return; }

   glMatrixMode(GL_TEXTURE);
   glLoadIdentity();
  // glScalef(2.0, 2.0, 1.0); 
   glTranslatef(0.5f, 0.5f, 0.0f);
    glRotatef(ang + gt*3, 0.0f, 0.0f, 1.0f);

  // glTranslatef(-0.5f, -0.5f, 0.0f);
   glMatrixMode(GL_MODELVIEW);

  //glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

    drawMesh(&mesh, 0,0,0,  0, 1.0f); 
    //drawMeshColor(&mesh,0,0,0, 0, 1.0f);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

   glMatrixMode(GL_TEXTURE);
   glLoadIdentity();
   glMatrixMode(GL_MODELVIEW);


/*
  setSkin(0);
  glColor3f(1,1,1);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  drawMesh(&mesh, 0,0,0,  0, 1.0f); 
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
*/

}//render

 
 