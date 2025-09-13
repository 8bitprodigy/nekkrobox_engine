

#pragma once



class xThing : public xSkelMan
{
public:
  
public:
  void setExtra(xSaveInfo * xs);
public:
  xThing(void);
  void init(void);
  void update(void);
};//xthing

xThing::xThing(void)
{
  skin = 0;
}//ctor

void 
xThing::setExtra(xSaveInfo * xs)
{
  xSkelMan::setExtra(xs);
}//setextra

void 
xThing::init(void)
{
  xSkelMan::init();
}//init
  
void 
xThing::update(void)
{

  putInGrid();
  updateSkel();
}//update

