

#pragma once

//respawn pickup if it was picked up 


class xInfPickup : public xActor
{
public:

public:
  xInfPickup(void);
  void think(void);

};//xInfPickup

REG_ACT_FOR_LOAD(xInfPickup)

xInfPickup::xInfPickup(void)
{
  asleep = true;
  visible = false;
}//ctor

void 
xInfPickup::think(void)
{
  //printf("%d infpickup think %d \n",gt, reload);
  if(reload >0) { reload -= 1; return; }
  
  xActor * a;

  if (ownerid > 0)
  {
   a = getAct(ownerid);
   if (a == 0) { ownerid = 0; reload = 4; return; }
   return;
  }//endif 

  //todo -- create any possible item available

  a = new xPickup();
    a->cx=cx;a->cy=cy;a->cz=cz;
    a->pos = pos;
    a->ori = ori;
    a->vy=7;
    a->flags |= FR_USEABLE; 
    a->asleep = false;
    a->wstr = wstr;
  addAct(a);
  ownerid = a->id;
  
}//init

