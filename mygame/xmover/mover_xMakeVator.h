

#pragma once


//pathmover that keeps cloning itself 


class xMakeVator : public xMover
{
public:
  xMakeVator(void);
  void init(void);
  void update(void);

};//xMakeVator

REG_ACT_FOR_LOAD(xMakeVator)

xMakeVator::xMakeVator(void)
{
  flags = 0; 
  specType = 0;
 
}//ctor


void
xMakeVator::init(void)
{
  xMover::init();

  reload = id % 60;
}//init

void 
xMakeVator::update(void)
{
  reload += 1;

  if (reload >= 60)
  { reload = 0; }  else { return; }
  
  xActor * a;
  
   a = new xPathTemp();
     a->wname = wname;
     a->cx = cx;
     a->cy = cy;
     a->cz = cz;
     a->ori = ori;
     a->skin = skin;
   addAct(a);

}//update



