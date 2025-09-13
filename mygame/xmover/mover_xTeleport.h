

#pragma once



class xTeleport : public xMover
{
public:
  xTeleport(void);
  void init(void);
  void gotUsed(int uid);
  void render(void);

  void onStandAdv(int uid);

};//xTeleport

REG_ACT_FOR_LOAD(xTeleport)

xTeleport::xTeleport(void)
{
  asleep = true;
  hp = 9000000;
  specType = ST_TELEPORT;

  flags |= FR_NODECAL;

}//ctor


void
xTeleport::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  updateColor();
  update();
}//init



void 
xTeleport::gotUsed(int uid)
{
  printf("%d gotused teleport %d \n",gt, uid);

}//gotused
  
void 
xTeleport::onStandAdv(int uid)
{
 printf("%d teleport onstand %d \n",gt, uid);


 xActor * a;
 a = getAct(uid);
 if (a == 0) { return; }
  
  if (a->overWarp > gt){  a->overWarp = gt + 10; return; }
  a->overWarp = gt + 10;

 //teleport on top of harddeco
     xActor * dm;
     dm = getActByTag(dtag, FR_MOVER, id);
     if (dm == 0) { return; }

     gamex::xVec3f p;

     p.x = dm->pos.x;
     p.z = dm->pos.z;
     p.y = dm->pos.y + (a->pos.y - pos.y);

     teleFx(a->pos);
      a->setPos(p.x,p.y,p.z);
     teleFx(a->pos);

     if (a->id == playerId)
     { 
       waterWarp = 1.0f;
       teleTime = 10;
     }

}//onstand


void 
xTeleport::render(void)
{
  xMover::render();
}//render

