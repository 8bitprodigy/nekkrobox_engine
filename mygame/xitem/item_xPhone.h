

#pragma once



class xPhone : public xActor
{
public:
   xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPhone(void);
  void init(void);
  void render(void);

  void think(void);

  void gotUsed(int uid);

public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
};//xPhone

REG_ACT_FOR_LOAD(xPhone)

xPhone::xPhone(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  asleep = true;

  meshPtr = 0;

  xrad=yrad=zrad=64.0f;
  
  wstr = "phone";

}//ctor


 void 
xPhone::init(void)
{
 
 meshPtr = requestMesh(wstr);
 skin = meshPtr->skin;

// cy += (meshPtr->max.y-meshPtr->min.y) * 0.5f;
 cy += 16.0f;
 pos.setValue(cx,cy,cz);


 reload = mrand.getRand()*128;

 putInGrid();


   xActor * a;
  a = new xLight();
   a->ownerid = id;
   a->rgba[0] = 0.00f;
   a->rgba[1] = 0.30f;
   a->rgba[2] = 0.00f;
   a->rgba[3] = 0.30f;
   a->xrad = 128.0f;
  addAct(a);

}//init

  
void 
xPhone::setExtra(xSaveInfo * xs)
{
  if (xs->isLoadMode())
  {
   meshPtr = requestMesh(wstr);  
   skin = meshPtr->skin;
  }//endif

}//setextra

  
void 
xPhone::think(void)
{

    if (reload > gt) { return; }

    if (getMag3(camPos.x-cx, camPos.y-cy, camPos.z-cz) > 500)
    { return; }

    if (mrand.getRand() > 0.1f) { return; }

    reload = gt + 100;

    gameSound3Name("phone",cx,cy,cz, 0.55f);

}//think



void 
xPhone::gotUsed(int uid)
{
  if (dead) { return; }
  dead = true;
  
  sendTagMsg(dtag, id, "open");

  gameSoundName("phonepickup", 0.95f);

  gameSoundName("chutphone",0.95f);

  if (value == 100)  {  sendChutMsg("Save now homeboy");  return; }

  if (value == 105)  { sendChutMsg("Get out of there Maverick!"); return; }

  if (value == 110) {   sendChutMsg("See you next crime...");  return; }

  if (value == 300) {   sendChutMsg("It was nice knowing you");  return; }

  if (value ==  330) { sendChutMsg("I see wetness in your future"); return; }
  if (value == 350) {   sendChutMsg("Come on in, the water is fine");  return; }

    nextChutMsg();


  //showMsg("Phone message"); 
//    sendChutMsg("MESSAGE FROM CHUTULU");


}//gotused



void
xPhone::onPush(float ax, float ay, float az)
{
  pos.setValue(ax,ay,az);
  cx=ax;cy=ay;cz=az;

  putInGrid();
}///onpush

void 
xPhone::onYawPush(float yp)
{

}//onyawpush



void 
xPhone::render(void)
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


