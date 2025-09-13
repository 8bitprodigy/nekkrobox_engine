

#pragma once


//mover that is a box on the floor
//and if you stand on it you can use it 


class xStandUse : public xMover
{
public:
   int open;
public:
  void setExtra(xSaveInfo * xs);
public:
  xStandUse(void);
  void gotUsed(int uid);
  void updateColor(void);
};//xStandUse

REG_ACT_FOR_LOAD(xStandUse)

xStandUse::xStandUse(void)
{
  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
//  asleep = true;
//  flags |= FR_TRIGABLE;
  flags |= FR_USEABLE;
  specType = ST_STANDUSE;

  open = 1;

}//ctor


void 
xStandUse::setExtra(xSaveInfo * xs)
{
  xMover::setExtra(xs);
  xs->setInt("open", open);
}//setextra

void
xStandUse::updateColor(void)
{
  //ignore for this mover
}//updatecolor

void xStandUse::gotUsed(int uid)
{ 
  //if (wallhit >= 0) { if (wallhit==1) { return; } wallhit=1; remFlag(FR_USEABLE); }
  open = (open == 1) ? 0 : 1; asleep = false; cmd = 0;
  sendTagMsg(wtag, id, (open==0)?"open":"close");
}//gotused



