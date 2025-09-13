

#pragma once



//mover that is actually decoration 


class xPathDeco : public xPathBackForth
{
public:
public:
  xPathDeco(void);
  void render(void);
  void checkCol(void);
};//xPathDeco

REG_ACT_FOR_LOAD(xPathDeco)

xPathDeco::xPathDeco(void)
{
  flags = 0;

  drawPass = DP_BLEND;
 

}//ctor

//disabled
void xPathDeco::checkCol(void)
{ return; }


void 
xPathDeco::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }

  updateColor();

  xMover::render();



}//render



