

#pragma once


//mover that goes to open or closed 
//but in path 
// and this one self toggles

class xPathBackForth : public xPathTogg
{
public:
 
  void init(void);
  void updateColor(void);

  void updateFrame(void);

  void gotCmd(std::string str);


};//xPathBackForth

REG_ACT_FOR_LOAD(xPathBackForth)





void
xPathBackForth::init(void)
{
  xPathMover::init();

  if (wtag > 0) {  asleep=true; flags |= FR_TRIGABLE; }

  animDone = false;

  //if (wtag != "none"){ asleep=true; flags |= FR_TRIGABLE; }

  updateColor();
  update();
}//init

void
xPathBackForth::updateColor(void)
{
  //xMover::updateColor();
    //lineTestLmapRgb(cx,cy,cz, cx,cy-2048, cz, this->rgba);
    
  //todo -- option for unlit

  //check ceil and floor (but in middle pos only)
  getLmapRgba(pos, this->rgba);

  //ignore for this mover
}//updatecolor


void 
xPathBackForth::gotCmd(std::string str)
{
  asleep = false;
}



void
xPathBackForth::updateFrame(void)
{
  if (path.numNode<=0){return;}
  if (animDone) { return; } 
  if (wait > gt) { return; }

  if (open == 0) 
  { curFrame -= speed;
    if (curFrame <= 0.0f) { curFrame = 0.0f; open = 1;}
  }
  else if (open == 1)
  {
   curFrame +=  speed;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; open = 0; }
  }//endif

}//updateframe

