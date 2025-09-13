

#pragma once

//pickups handled
//handled in game_pickup

//remember -- pickup pivot
//is expected to be on the ground



//todo -- put this somewhere
class xPickup : public xTrash
{
public:
  xPickup(void);
  void init(void);
  void update(void);
  void advHit(float d, int aid, int mid);
  void gotImp(float ax, float ay, float az);
  void updateLmapColor(void);

};//xpickup

REG_ACT_FOR_LOAD(xPickup)

xPickup::xPickup(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  flags |= FR_SHOOTABLE;
  //problem is shotguns
  //flying at you get in the way
//  flags |= FR_USEABLE; 

  xrad=yrad=zrad=64.0f;
  walk.standHeight = 20.0f;
  walk.clampGround = true;
  rgba[3] = 0.5f; //for shadow
  drawOffy = -20.0f;

  walk.useDoor = false;
  walk.useVator = false;

}//ctor
  
void
xPickup::advHit(float d, int aid, int mid) {}

void 
xPickup::gotImp(float ax, float ay, float az)
{
  asleep = false;
 vx+=ax;vy+=ay; vz+=az;
  
}//gotimp


void
xPickup::updateLmapColor(void)
{
  if (walk.onMoverId > 0)
  {
    xActor * a;
    a = getAct(walk.onMoverId);
    if (a!=0)
    {
        rgbax[0] = a->rgba[0];
        rgbax[1] = a->rgba[1];
        rgbax[2] = a->rgba[2];
        rgbax[3] = a->rgba[3];  
      return;
    }//endif3
  }//endif

  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);
  
}//updatelmapcolor

void 
xPickup::init(void)
{
  cy+=20.0f;
  xTrash::init();
  update();
  if (walk.onGround==false){ asleep=false;}


  updateLmapColor();
  rgba[0] *= rgbax[0];
  rgba[1] *= rgbax[1];
  rgba[2] *= rgbax[2];

}//init


void 
xPickup::update(void)
{
 

  vx *= 0.999f;  vy *= 0.999f;  vz *= 0.999f;

  if (walk.onGround){ vx*=0.9f; vz*=0.9f; }


  walk.vx= vx; walk.vy= vy; walk.vz=vz;
    walk.fall(0.25f);
     walk.limitSpeed();
     walk.update();
   onMoverId = walk.onMoverId;
 
  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  pos = walk.pos;
  pos.y += drawOffy;

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

  if (vy <= 0.0f) {   flags |= FR_USEABLE;  }

  if (cy < wmap.min.y - 128.0f) { dead = true; return; } //fallen off map 

 float d;
  d = getMagx3(vx,vy,vz);
  if (walk.onGround && d <0.36f)  
  { wait += 1; if (wait > 30){wait=0;asleep=true; }  }

}//update
