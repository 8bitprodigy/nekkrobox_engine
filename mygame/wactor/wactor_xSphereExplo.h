

#pragma once

class xSphereExplo : public xActor
{
public:
  xMdx4 * mesh;
public:
    void setExtra(xSaveInfo * xs);
public:
  xSphereExplo(void);
  void init(void);
  void update(void);
  void render(void);
  
};//sphereexplo

REG_ACT_FOR_LOAD(xSphereExplo)

xSphereExplo::xSphereExplo(void)
{
  xrad = 16.0f;
  vy = 4.0f;
  mesh = 0;
  //drawPass = PASS_PART;
  drawPass = 1;
}//ctor

void 
xSphereExplo::setExtra(xSaveInfo * xs) 
{
//  xs->setMdx("mesh", &mesh, true);
  xs->setMdxPtr("mesh", &mesh);
}//setextra

void 
xSphereExplo::init(void)
{

  mesh = getMeshByName("sphere64");
  hp = 1.0f;  
/*
  xActor * a;
  a = getAct(parentId);
  if ( a!= 0)
  { 
    pos.setValue(cx,cy,cz);
    pos -= a->wpos;
  }//endif
  */

}//init

void 
xSphereExplo::update(void)
{
  /*
  xActor * a;
  if (parentId > 0)
  {
   a = getAct(parentId);
   if ( a!= 0)
   {
     cx = pos.x + a->wpos.x;
     cy = pos.y + a->wpos.y;
     cz = pos.z + a->wpos.z;     
   }
  }
*/

  hp -= 0.03f;

  xrad += vy;
  vy -=0.3f;
  if (xrad <= 0.0f) { dead=true; return; }
  
}//update

void 
xSphereExplo::render(void)
{ 


  setSkin(0);
  glColor4f(rgba[0],rgba[1],rgba[2], hp*0.1f);
  drawMesh(mesh, cx,cy,cz, 0, (xrad*0.125f)*0.5f);

  /*
  xBulk * bulk;
    bulk = addBulkMesh(mesh, cx,cy,cz, &ori, (xrad*0.125f) );
    bulk->rgba[0] = rgba[0];
    bulk->rgba[1] = rgba[1];
    bulk->rgba[2] = rgba[2];
    bulk->rgba[3] = hp*0.1f;
    */
  //  bulk->blendType = B_BLEND_ADD;

  /*return;
  //glColor4f(1,1,1, 0.25f);
 // glColor4f(1,1,1, hp*0.7f);
   //glColor4f(1,1,1, hp*0.3f);
  //glColor4f(rgba[0],rgba[1],rgba[2], hp*0.3f);
  glColor4f(rgba[0],rgba[1],rgba[2], hp*0.1f);
  setSkin(0);
  //todo -- blendmesh
  //setSkin(128);
  //glEnable(GL_BLEND);
    // glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  drawMesh(mesh, cx,cy,cz, 0, (xrad*0.125f));
    // glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
*/
}//render




