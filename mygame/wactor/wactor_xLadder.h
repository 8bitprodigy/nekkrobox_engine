

#pragma once



class xLadder : public xActor
{
public:

public:
  xLadder(void);
  void init(void);
  void render(void);
  void gotCmd(std::string str);
};//xLadder

REG_ACT_FOR_LOAD(xLadder)

xLadder::xLadder(void)
{
  skin = 0;
  flags |= FR_TRIGABLE;
  specType = ST_LADDER;

  //visible = false;
}//ctor

void 
xLadder::init(void)
{

  if (wtag != 0) { specType = 0; } //need to activate ladder

  pos.setValue(cx,cy,cz);

  if (bDebug == false) { visible = false; }

  putInGrid();

    
}//init

void 
xLadder::gotCmd(std::string str)
{

  if (str == "open") { wtag = 0;  specType = ST_LADDER; return; }

}//gotcmd


void xLadder::render(void)
{

  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); glColor3f(1,1,1);
  xDraw::drawCube3(cx,cy,cz,16,16,16);
  xDraw::drawCube3(cx+ori.getFrontX()*8,cy+ori.getFrontY()*8, cz+ori.getFrontZ()*8,4,4,4);
  xDraw::drawCube3(cx+ori.getFrontX()*16,cy+ori.getFrontY()*16, cz+ori.getFrontZ()*16,4,4,4);
  xDraw::drawCube3(cx+ori.getFrontX()*32,cy+ori.getFrontY()*32, cz+ori.getFrontZ()*32,4,4,4);

  setSkin(skin); glColor3f(rgba[0],rgba[1],rgba[2]);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
}//render
