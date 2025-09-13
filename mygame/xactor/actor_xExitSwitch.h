

#pragma once



class xExitSwitch : public xSwitch
{
public:

public:
  void onUsed(void);


};//xExitSwitch

REG_ACT_FOR_LOAD(xExitSwitch)



void 
xExitSwitch::onUsed(void)
{ 
  printf("%d exit switch used \n", gt);
 
  nextMap();


}//onused
  