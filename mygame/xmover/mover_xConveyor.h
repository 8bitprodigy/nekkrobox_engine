

#pragma once


//mover that only starts moving after got hit
//or got a significant hp lost 
//also start all other movers with same wtag 

class xConveyor : public xMover
{
public:
  xConveyor(void);
  void init(void);
  void gotUsed(int uid);
  void onKilled(void);
  void gotCmd(std::string str);
  void render(void);
  //void rockExplo(void);

};//xConveyor

REG_ACT_FOR_LOAD(xConveyor)

xConveyor::xConveyor(void)
{

}//ctor


void
xConveyor::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  updateColor();
  update();

  convSpeed = ori.getFront() * 3.0f;

}//init

void 
xConveyor::onKilled(void)
{
  xMover::onKilled();

    sendTagMsg(wtag, id, "open");


}//onkilled







void 
xConveyor::gotCmd(std::string str)
{

  //todo -- dont auto kill on command (make this toggleable somehow?)
 // if (str == "open") { wtag = "none"; kill(); return; }
//  if (hasFlag(FR_TRIGABLE)==false) { return; }

  //if (str == "open")  { goFrame(FRAME_OPEN);  open = 1;  reload= 5; return; }
}//gotcmd

void 
xConveyor::gotUsed(int uid)
{

}//gotused

void 
xConveyor::render(void)
{
  xMover::render();


}//render

