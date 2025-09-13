

#pragma once


//mover that goes to open or closed 
//if selected mover is not asleep it closes

//used for doors on pathtogg


class xPathOnSleep : public xPathTogg
{
public:
  void update(void);
  void onMapStart(void);
public:
  void checkOpen(void);

};//xPathOnSleep

REG_ACT_FOR_LOAD(xPathOnSleep)



void 
xPathOnSleep::onMapStart(void)
{
  if (dtag == 0 ) { return; }

   xActor * a;
   a = getActByTag(dtag, FR_MOVER, -1);
   if (a!=0) { targid = a->id; }
}//onstart

void 
xPathOnSleep::update(void)
{
  xPathTogg::update();

  if ((gt+id)%5==0)
  { checkOpen(); }

}//pathonsleep

void 
xPathOnSleep::checkOpen(void)
{
  xActor * a;
  a = getAct(targid);
  //a = getActByName(wtag);
  //if (a == 0) { a = getActByName(dtag); }
  if (a == 0) { a = getAct(ownerid); }
  if (a == 0) { return; }

  int prevOpen;
  prevOpen = open;

  open = 0;
  //if (int(a->curFrame) == watchFrame) { open = 1; } 
  if (a->animDone) { open = 1; } 
  if (a->wait > gt ) { open = 0; }

  if (prevOpen != open) { animDone = false; }
  
}//pathonframe

  

