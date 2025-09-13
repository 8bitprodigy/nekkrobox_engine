

#pragma once


//pickup that normally stays in air 
//shoot it to make it fall down 


//todo -- move these by boxmover


class xBonus : public xActor
{
public:
  xBonus(void);
  void init(void);
  void render(void);

public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
};//xBonus

REG_ACT_FOR_LOAD(xBonus)

xBonus::xBonus(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  asleep = true;

  dmg = 5.0f; //amount to add
  wstr = "armor";


  xrad=yrad=zrad=64.0f;

}//ctor
  

void
xBonus::onPush(float ax, float ay, float az)
{
  pos.setValue(ax,ay,az);
  cx=ax;cy=ay;cz=az;

  putInGrid();
}///onpush

void 
xBonus::onYawPush(float yp)
{

}//onyawpush

void 
xBonus::init(void)
{
 pos.setValue(cx,cy,cz);

 reload = mrand.getRand()*128;

 putInGrid();
}//init


void 
xBonus::render(void)
{
if (isVisible(cx,cy,cz, yrad)==false) { return; }

  float ay;
  ay = sinf(float(gt+reload)*0.05f)*13.0f;

  xSolid * xs;
  xMdx4 * mesh;
  mesh = requestMesh("bonus");
  xs = addSolidAdd(mesh);
//  xs = addSolidMesh(mesh);
   xs->skin = 92;
   xs->pos = pos;
   xs->pos.y += ay;
   xs->ori.reset();
   xs->ori.rotYaw((gt*0.03f));
   xs->ori.rotRoll( sinf((gt*0.1f))*0.35f );
   xs->rgba[3] = 0.25f;

//  setSkin(0); glColor4f(0,0,1,1);
  //xDraw::fillCube3(pos.x,pos.y+ay,pos.z, 16,16,16);


}//render


