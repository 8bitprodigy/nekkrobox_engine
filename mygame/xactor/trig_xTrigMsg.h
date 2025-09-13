

#pragma once



class xTrigMsg : public xActor
{
public:

public:
  xTrigMsg(void);
  void init(void);
  void render(void);

  void gotUsed(int uid);
  bool handCol(xActor * a);
};//xTrigMsg

REG_ACT_FOR_LOAD(xTrigMsg)

xTrigMsg::xTrigMsg(void)
{
  skin = 0;
  flags = FR_NOMOVE;
  specType = ST_TRIG;
//  specType = ST_TRIGOVER;
  //visible = false;
  wtag = 0;
  asleep = true;
}//ctor

//position of zonebox changes to ~(0,-8,0)
//.. but how and where??

void 
xTrigMsg::init(void)
{
  

  if (bDebug == false) { visible = false; }

  putInGrid();
    
}//init


void xTrigMsg::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  xDraw::drawCube3(cx+1,cy,cz+1, xrad,yrad,zrad);
  xDraw::drawCube3(cx-1,cy-1,cz, xrad,yrad,zrad);

}//render
  



void xTrigMsg::gotUsed(int uid)
{
  printf("%d trigmsg triggered %d  wstr:%s \n", gt,id, wstr.c_str() );
  ownerid = uid;
  if (specType == ST_TRIGOVER) { checkCol();  return; } 
  if (wtag == 0) {   checkCol();  return; }

  int i; int num; xActor * a;
  num = vecAct.size();
  for(i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a==this){continue;}
   // printf("%d %d trig skip %d [%s]\n",gt,i, a->id, (a->wname.c_str()) );
    if (a->hasFlag(FR_TRIGABLE) == false) { continue; }
    if (a->wtag != wtag) { continue; }
    //todo -- have a gottrigged instead?
    //a->gotUsed(id);
    a->gotCmd(wstr);
  }//nexti

}//gotused

bool 
xTrigMsg::handCol(xActor * a)
{
  if (a->hasFlag(FR_TRIGABLE))
  { a->gotCmd(wstr); }

  return true;
}//handcol


