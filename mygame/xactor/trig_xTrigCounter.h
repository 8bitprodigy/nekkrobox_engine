

#pragma once



class xTrigCounter : public xActor
{
public:

public:
  xTrigCounter(void);

  void onMapStart(void);

  void gotUsed(int uid);
  
  void gotCmd(std::string str);

};//xTrigCounter


REG_ACT_FOR_LOAD(xTrigCounter)

xTrigCounter::xTrigCounter(void)
{
  asleep = true;
  visible = false;
  flags = FR_TRIGABLE;
  
}//ctor 

  
void 
xTrigCounter::onMapStart(void)
{
  if (value != 0) { return; }

  //auto count tags on map start
  //if not set in editor

  int i; int num;
  num = vecAct.size();
  for (i=0;i<num;i+=1)
  {
    if (vecAct[i] == this) { continue; }

    if (vecAct[i]->dtag == wtag)
    {
      value += 1;
    }

  }//nexti

  printf("trigcounter %d map start count %d \n",id,value);

}//onmapstart



void 
xTrigCounter::gotUsed(int uid)
{
  value -= 1;
  printf("%d trig counter %d \n ", gt, value);

  // need to reset -- or cannot be triggered
  // more than once a frame
    lastTrig = 0; 

  if (dead) { return; }
  if (value <= 0)
  {
    dead = true;
    sendTagMsg(dtag, id, "open");
    if (cmd == 0) { showMsg("Sequence complete"); }
    return;
  }//endif

  if (cmd == 0) { showMsg(makeStr(" %d more to go", value)); }

}//gotused

void 
xTrigCounter::gotCmd(std::string str)
{

  if (str == "open") { gotUsed(-1); return; }

}//gotcmd

