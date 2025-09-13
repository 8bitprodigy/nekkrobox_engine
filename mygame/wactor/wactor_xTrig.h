

#pragma once



class xTrig : public xActor
{
public:

public:
  xTrig(void);
  void init(void);
  void render(void);

  void gotUsed(int uid);
  bool handCol(xActor * a);
};//xTrig

REG_ACT_FOR_LOAD(xTrig)

xTrig::xTrig(void)
{
  skin = 0;
  flags = FR_NOMOVE;
  specType = ST_TRIG;
  //visible = false;
  wtag = 0; //"over";
  dtag = 0;
  asleep = true;
}//ctor

//position of zonebox changes to ~(0,-8,0)
//.. but how and where??

void 
xTrig::init(void)
{
  

  if (bDebug == false) { visible = false; }

  putInGrid();
    
}//init


void xTrig::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  xDraw::drawCube3(cx+1,cy,cz+1, xrad,yrad,zrad);
  xDraw::drawCube3(cx-1,cy-1,cz, xrad,yrad,zrad);

}//render
  



void xTrig::gotUsed(int uid)
{
  printf("%d triggered %d  dtag:%d  -- %d uid \n", gt,id, dtag , uid);
 



  ownerid = uid;

  if (specType == ST_TRIGOVER) { checkCol();  return; } 
  if (dtag == 0) {   checkCol();  return; }

  //end of game tag
  if (dtag == 999)
  {
    if (uid != playerId) { return; }
    gameState = -25;
    return;
  }

   sendTagMsg(dtag, id, "open");


  /*
  int i; int num; xActor * a;
  num = vecAct.size();
  for(i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a==this){continue;}
   // printf("%d %d trig skip %d [%s]\n",gt,i, a->id, (a->wname.c_str()) );
    if (a->hasFlag(FR_TRIGABLE) == false) { continue; }
    if (a->wtag != dtag) { continue; }
    //todo -- have a gottrigged instead?
    a->gotUsed(id);
  }//nexti
  */

  dead = true;
}//gotused

bool 
xTrig::handCol(xActor * a)
{
  if (a->hasFlag(FR_TRIGABLE))
  { a->gotUsed(ownerid); }

  return true;
}//handcol


