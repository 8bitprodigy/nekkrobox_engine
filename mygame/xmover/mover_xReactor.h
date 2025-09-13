

#pragma once


class xReactor : public xMover
{
public:
  xReactor(void);
  void init(void);
  void onKilled(void);
};//xReactor

REG_ACT_FOR_LOAD(xReactor)

xReactor::xReactor(void)
{
  hp = 50;
  flags |= FR_NODECAL;

}//ctor



void 
xReactor::onKilled(void)
{

  printf("******************* \n");
  printf("REACTOR DESTROYED \n");
  printf("******************* \n");

  int i; int num; xActor * a;
  num = vecAct.size();
  for (i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a->specType == ST_REACTDOOR)
    { a->dead = true; }
  }//nexti

  
}//onkilled


void
xReactor::init(void)
{
  xMover::init();


}//init



