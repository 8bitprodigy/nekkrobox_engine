
#pragma once 

// cmd 0 auto decal
// cmd 1 permanent decal


class xCaustic : public xActor
{
public:
  xMdx4 mesh;

public:
    void setExtra(xSaveInfo * xs);
public:
    xCaustic(void);

    void init(void);
    void update(void); 
    void render(void);
};//xCaustic

REG_ACT_FOR_LOAD(xCaustic)

void xCaustic::setExtra(xSaveInfo * xs) 
{
  xs->setMdx("mesh", &mesh);
}//saveextra


xCaustic::xCaustic(void)
  {
    drawPass = 1;
    skin = 25;
    asleep = true;
    //rgba[3]= 0.25f;
    //rgba[3]= 0.20f;
    rgba[3]= 0.10f;

    rgba[3] = 0.3f;
  }//ctor

extern xCutMan cutMan;

void xCaustic::init(void)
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

  gamex::xVec3f rgb; rgb.setValue(1,1,1);
  mesh.fakePhongUv(cx,cy,cz, 128, mesh.drawFace*3,  &rgb, 1.0f ); 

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

}//init

void xCaustic::update(void)
{ 

}//update



void 
xCaustic::render(void)
{  
   if (isVisible(cx, cy, cz, crad)==false) { return; }

  glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
   // setSkin(skin);
    setSkin(waveSkin);
   // drawMesh(&mesh, 0,0,0,  0, 1.0f); 
    drawMeshColor(&mesh,0,0,0, 0, 1.0f);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

/*
  setSkin(0);
  glColor3f(1,1,1);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  drawMesh(&mesh, 0,0,0,  0, 1.0f); 
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
*/

}//render

 
 