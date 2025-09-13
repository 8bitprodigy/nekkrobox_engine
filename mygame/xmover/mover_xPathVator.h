

#pragma once


//mover that goes to selected frame //startframe
// but this one waits for doors to be opened and closed 

class xPathVator : public xPathMover
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathVator(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);
  
  void gotUsed(int uid);
  void gotCmd(std::string str);

  void think(void);
public:
  void updateDoorClose(void);
  void updateDoorOpen(void);

};//xPathVator

REG_ACT_FOR_LOAD(xPathVator)

xPathVator::xPathVator(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
  flags |= FR_TRIGABLE;

  //prevent crushing player
  specType = ST_LIFT;
  
  startFrame = 0.0f;

}//ctor


void 
xPathVator::onKilled(void)
{

}//onkilled

void 
xPathVator::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

}//setextra


void
xPathVator::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathVator::updateColor(void)
{
  //ignore for this mover
}//updatecolor

/*
void 
xPathVator::onMapStart(void)
{
 
}//mapstart
*/


void 
xPathVator::think(void)
{
  if (asleep)
  { 
   // printf("pathvator think %d %d \n",gt,reload);
     reload += 1; 
    if (reload == 7)
    { updateDoorClose();  }
  }//endif
  

}//thnk

void 
xPathVator::updateDoorOpen(void)
{
  /*
  std::string wt;
  wt = makeStr("%s%d",wtag.c_str(),int(startFrame) );
  sendTagMsg(wt, id, "open");

  wt = wtag+"door";
  sendTagMsg(wt, id, "open");
*/
}//updatedooropen

void 
xPathVator::updateDoorClose(void)
{
  /*
  std::string wt;
  wt = makeStr("%s%d",wtag.c_str(),int(startFrame) );

  sendTagMsg(wt, id, "close");

  wt = wtag+"door";
  sendTagMsg(wt, id, "close");
*/
}//updatedoor


void 
xPathVator::gotCmd(std::string str)
{
  printf("%d %d got yer message: %s \n",gt,id, str.c_str() );

  //e.g.  frame50  makes it go to frame50 

  
  int k;
  k = -1;

  //call to actor position
  k = str.find("toact");
  if (k!=-1)
  {
    k = atoi( str.substr(5).c_str() ); 
    xActor * a;
    a = getAct(k);
    if (a==0) { return; }

    //find closest point on path
    //.. but floors are every 20th frame
    int i; float d; float rd;
    gamex::xVec3f p;
    k = -1;
    rd = 999999.0f;
    for (i=0;i<path.numNode;i+=20)
    {
      p = path.vecPnt[i];
      d = (p-a->pos).getMag();
      if (d > rd) { continue; }
      k = i;
      rd = d;
    }//nexti
    if (k==-1){return;}
  }//endif


  if (k == -1)
  {
    k = str.find("frame");
    if (k == -1) { return; }
    k = atoi( str.substr(5).c_str() );  
  //  if (int(startFrame) == k) { return; }

      if (k < 0) { return; }
      if (k > path.numNode) 
      { 
        printf("xpathvator max frame [%d] [%d] \n",k, path.numNode);
        return; 
      }//endif
  }//endif

  if (int(startFrame) == k)
  { 
    if ( int(curFrame) == k)
    {
      reload = 0;
      updateDoorOpen();
    }
    
    return;
  }//endif
  

  updateDoorClose();

  reload = 30;

  startFrame = float(k);
  asleep = false;
  
}//gtocmd

void xPathVator::gotUsed(int uid)
{ asleep = false; }

void 
xPathVator::onMove(void)
{

  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init


  if (wallhit > gt) { return; }

  //mz is used for speed 

  if (reload > 0)
  {
    reload -= 1;
    return;  
  }//endif
 
  if (curFrame < startFrame)
  {
    curFrame += speed;
    if (curFrame >= startFrame)
    { 
     // printf("pathvator end1 %d \n",gt);
      updateDoorOpen();
      curFrame = startFrame;      
      asleep = true;
    }//endif3
  }
  else if (curFrame > startFrame)
  {
    curFrame -= speed;
    if (curFrame <= startFrame)
    { 
    //  printf("pathvator end2 %d \n",gt);
      updateDoorOpen();
      curFrame = startFrame; 
      asleep = true;
    }//endif3
  }//endif


/*
  if (open == 1) 
  { curFrame -= 0.25f * mz;  
    if (curFrame <= 0.0f) { curFrame = 0.0f; asleep = true;}
  }
  else // if (open == 0)
  {
   curFrame += 0.25f * mz;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; asleep = true; }
  }//endif
  */

  int f0, f1;
  f0 = floorf(curFrame);
  f1 = (f0 + 1) ;
  if (f1 >= path.numNode){f1 = path.numNode - 1;}
  float u;
  u = curFrame - float(f0);

  gamex::xVec3f p0,p1;
  gamex::xQuat q0,q1;

  path.getFrame(f0, p0, q0);
  path.getFrame(f1, p1, q1);

  colob.npos = p0 + (p1-p0) * u;
  colob.nori.nlerp(q0, q1, u); colob.nori.normalise();



}//onmove



