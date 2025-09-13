

#pragma once



class xShareDeco : public xMover
{
public:
  xShareDeco(void);
  void init(void);
  void gotUsed(int uid);
  void onKilled(void);
  void gotCmd(std::string str);
  void render(void);
  //void rockExplo(void);

};//xShareDeco

REG_ACT_FOR_LOAD(xShareDeco)

xShareDeco::xShareDeco(void)
{
  asleep = true;
  flags |= FR_TRIGABLE;
  flags |= FR_BLOCKVIEW;

  bDrawVertColor = false;
}//ctor


void
xShareDeco::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  //updateColor();
  update();
}//init

void 
xShareDeco::onKilled(void)
{



  xMover::onKilled();

    sendTagMsg(wtag, id, "open");


}//onkilled







void 
xShareDeco::gotCmd(std::string str)
{

}//gotcmd

void 
xShareDeco::gotUsed(int uid)
{
  printf("%d gotused deco %d \n",gt, id);
  
  kill();

}//gotused

void 
xShareDeco::render(void)
{
  //printf("sharedeco skin %d \n", skin);
  xMover::render();

}//render

