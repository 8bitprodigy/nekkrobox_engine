

#pragma once


//mover that only starts moving after got hit
//or got a significant hp lost 
//also start all other movers with same wtag 

class xWarpMove : public xMover
{
public:
  xWarpMove(void);
  void init(void);

  //void rockExplo(void);
  void onActNear(xActor * a);
 
};//xWarpMove

REG_ACT_FOR_LOAD(xWarpMove)

xWarpMove::xWarpMove(void)
{
  //asleep = true;
  
  flags |= FR_NODECAL;

}//ctor


void
xWarpMove::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  updateColor();
  update();
}//init


void 
xWarpMove::onActNear(xActor * a)
{

    if (a->onMoverId == id)
    {
   //   printf("onactnear %d  %d %d \n",gt, id, a->id);

      //already in warpact
     // if (a->overWarp > gt){  a->overWarp = gt + 30; return; }
      //a->overWarp = gt + 30;  

      //warpAct(a, id, wtag); 
    }//endif
  
}//onactnear 

 


