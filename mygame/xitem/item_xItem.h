

#pragma once



class xItem : public xActor
{
public:
   xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xItem(void);
  void init(void);
  void render(void);

  void gotUsed(int uid);

public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
};//xItem

REG_ACT_FOR_LOAD(xItem)

xItem::xItem(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  asleep = true;

  meshPtr = 0;

  xrad=yrad=zrad=64.0f;

}//ctor


 void 
xItem::init(void)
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
xItem::setExtra(xSaveInfo * xs)
{
  if (xs->isLoadMode())
  {
   meshPtr = requestMesh(wstr);  
   skin = meshPtr->skin;
  }//endif

}//setextra

void 
xItem::gotUsed(int uid)
{
  if (dead) { return; }
  dead = true;

  gameSoundName("pickup", 1.0f);
  
  if (uid == playerId) 
  { 
    itemTime = 15;

    if (wstr.find("armor")!=-1)    { armorTime = 20; }
    else if (wstr.find("hp")!=-1)    { hpTime = 20; }

 
  }//endif

  sendTagMsg(dtag, id, "open");
}//gotused



void
xItem::onPush(float ax, float ay, float az)
{
  pos.setValue(ax,ay,az);
  cx=ax;cy=ay;cz=az;

  putInGrid();
}///onpush

void 
xItem::onYawPush(float yp)
{

}//onyawpush



void 
xItem::render(void)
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


