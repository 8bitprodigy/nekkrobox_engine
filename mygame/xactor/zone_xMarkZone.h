

#pragma once


class xMarkZone : public xActor
{
public:
  xMarkZone(void);
  void gotUsed(int uid);

  void render(void);
  bool handCol(xActor * a);

};//xMarkZone

REG_ACT_FOR_LOAD(xMarkZone)


xMarkZone::xMarkZone(void) 
{ 
  flags = FR_TRIGABLE;
  asleep = true;
}//ctor

void xMarkZone::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);

}//render

void 
xMarkZone::gotUsed(int uid) 
{ 
  asleep = false;
   //remember to set tag
  printf("%d markzone  used  %d  \n",gt, id ); 
  
  checkCol();
  dead=true;

}//gotused


bool xMarkZone::handCol(xActor * a)
{
  if (a->hasFlag(FR_TARGET)==false){return true;} //ignore movers
  
   //a->wakeUp();
    a->asleep =  false;
   

  return true;
}//handcol

