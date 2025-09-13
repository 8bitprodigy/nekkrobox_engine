

#pragma once



class xKeyCard : public xActor
{
public:
  xMdx4 * mesh;

public:  
  void setExtra(xSaveInfo * xs);

public:
  xKeyCard(void);
  void init(void);
  void update(void);
  void render(void);
 
  void gotUsed(int uid);

};//xKeyCard

REG_ACT_FOR_LOAD(xKeyCard)




void 
xKeyCard::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  
}//setextra

xKeyCard::xKeyCard(void) 
{
  mesh = 0;
//  xrad=yrad=zrad = 24;

  hp = 256.0f;

  crad = 32.0f;
  xrad=yrad=zrad = crad;

  specType = ST_ITEM;

  flags |= FR_PICKUP;

  wstr = "redkey";

}//ctor

void xKeyCard::init(void) 
{
   mesh = requestMesh("keycard");
   skin = mesh->skin;

  pos.setValue(cx,cy,cz);

  putInGrid();

  xActor * a;
  a = new xLight();
   a->ownerid = id;
   a->rgba[0] = rgba[0];
   a->rgba[1] = rgba[1];
   a->rgba[2] = rgba[2];
   a->xrad = 256.0f;
  addAct(a);

}//init






void xKeyCard::update(void)
{

  //animate here
  ori.rotYaw(0.03f);

  pos.y = sinf(float(gt+id)*0.05f) * 8.0f + cy;


}//update


  
void 
xKeyCard::gotUsed(int uid)
{
 if (dead) { return; }
  dead = true;
 
  sendTagMsg(dtag, id, "open");
}//gotused



void 
xKeyCard::render(void) 
{
  if (isVisible(cx,cy,cz, xrad+xrad)==false) { return; }

  //addShadow(id, cx, cy, cz, 8.0f, xrad, 0, 1.0f);

  if (mesh != 0)
  {
    setSkin(skin); glColor4f(rgba[0],rgba[1],rgba[2], 1.0f);
    drawMesh(mesh, pos.x,pos.y,pos.z, &ori, 1.0f, 0);
  }//endif

  if (bDebug && isKeyDown(KEY_G))
  {
   setSkin(0); glColor3f(0.5f, 0.5f, 0.5f);
   xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif
}//render


