

#pragma once


//mover that goes to open or closed 
//if selected mover is at specified frame 

//todo -- needs rewrite


class xPathOnFrame : public xPathTogg
{
public:
   int watchFrame;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathOnFrame(void);
  void init(void);

  void think(void);
  
};//xPathOnFrame

REG_ACT_FOR_LOAD(xPathOnFrame)

xPathOnFrame::xPathOnFrame(void)
{
  watchFrame = -1;

}//ctor

void 
xPathOnFrame::init(void)
{
  xPathTogg::init();

  watchFrame = atoi(wstr.c_str());

}//init



void 
xPathOnFrame::setExtra(xSaveInfo * xs)
{
  xPathTogg::setExtra(xs);
  xs->setInt("watchFrame", watchFrame);

}//setextra


void 
xPathOnFrame::think(void)
{

  /*
  xActor * a;
  a = getActByName(wtag);
  if (a == 0) { return; }

  int prevOpen;
  prevOpen = open;

  //if (int(a->startFrame) == watchFrame) //why this doesnt work
  //update not all movers set the startframe
  //printf("%d watched frame cur %d  start %d \n", int(a->curFrame), int(a->startFrame));

  open = 0;
  if (int(a->curFrame) == watchFrame) { open = 1; } 
  if (a->wait > gt ) { open = 0; }

  if (prevOpen != open) { animDone = false; }
  */
}//pathonframe

  

