

#pragma once



class xTimed : public xActor
{
public:

public:
  xTimed(void);
  void update(void);
  void gotUsed(int uid);
};//xTimed

REG_ACT_FOR_LOAD(xTimed)

xTimed::xTimed(void)
{
  asleep = true;
  visible = false;
  reload = 10;
  flags = FR_TRIGABLE;
}//ctor 

void 
xTimed::gotUsed(int uid)
{
  asleep = false;
}//gotused

void xTimed::update(void)
{
  reload -= 1;
  if (reload <= 0) 
  {
    printf("timed trig %d %d \n",gt,id);
    dead = true;
    return;
  }
}//update 

