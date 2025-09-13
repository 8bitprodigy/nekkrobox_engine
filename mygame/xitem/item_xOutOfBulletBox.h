

#pragma once



class xOutOfBulletBox : public xActor
{
public:
   xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xOutOfBulletBox(void);
  void init(void);
  void render(void);

  void gotUsed(int uid);

  void think(void);
public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
};//xOutOfBulletBox

REG_ACT_FOR_LOAD(xOutOfBulletBox)

xOutOfBulletBox::xOutOfBulletBox(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  asleep = true;

  visible = false;

  meshPtr = 0;

  xrad=yrad=zrad=64.0f;

}//ctor


 void 
xOutOfBulletBox::init(void)
{
 
 meshPtr = requestMesh(wstr);
 skin = meshPtr->skin;

// cy += (meshPtr->max.y-meshPtr->min.y) * 0.5f;
 cy += 16.0f;
 pos.setValue(cx,cy,cz);


 reload = mrand.getRand()*128;

 putInGrid();
}//init

  
void 
xOutOfBulletBox::setExtra(xSaveInfo * xs)
{
  if (xs->isLoadMode())
  {
   meshPtr = requestMesh(wstr);  
   skin = meshPtr->skin;
  }//endif

}//setextra

void 
xOutOfBulletBox::gotUsed(int uid)
{
 
  visible = false;   

  gameSoundName("pickup", 1.0f);

  //sendTagMsg(dtag, id, "open");
}//gotused


void xOutOfBulletBox::think(void)
{
  if (revAmmo <= 0 && revChamb <= 0)
  {
    if (getMag(camPos.x-cx, camPos.z-cz) > 2000)
    { return; }
    
    visible = true; 
  }
}//think


void
xOutOfBulletBox::onPush(float ax, float ay, float az)
{
  pos.setValue(ax,ay,az);
  cx=ax;cy=ay;cz=az;

  putInGrid();
}///onpush

void 
xOutOfBulletBox::onYawPush(float yp)
{

}//onyawpush



void 
xOutOfBulletBox::render(void)
{
if (isVisible(cx,cy,cz, yrad)==false) { return; }

  float ay;
  ay = sinf(float(gt+reload)*0.05f)*13.0f;

  xSolid * xs;

  xs = addSolidMesh(meshPtr);

//  xs = addSolidAdd(meshPtr);
   xs->skin = skin;
   xs->pos = pos;
   xs->pos.y += ay;
   xs->ori.reset();
   xs->ori.rotYaw((gt*0.03f));
   //xs->ori.rotRoll( sinf((gt*0.1f))*0.35f );
  // xs->rgba[3] = 0.25f;

//  setSkin(0); glColor4f(0,0,1,1);
  //xDraw::fillCube3(pos.x,pos.y+ay,pos.z, 16,16,16);


}//render


