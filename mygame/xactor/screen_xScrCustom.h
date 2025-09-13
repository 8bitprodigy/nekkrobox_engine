

#pragma once





class xScrCustom : public xScreenAct
{
public:
  xScrPage page;
  std::string pageName;
public:
  void setExtra(xSaveInfo * xs);
public:
  xScrCustom(void);
  void init(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);

  virtual void initPage(void);

};//xScrCustom

REG_ACT_FOR_LOAD(xScrCustom)

xScrCustom::xScrCustom(void)
{
  skin = 0;



}//ctor


void 
xScrCustom::setExtra(xSaveInfo * xs)
{
  xScreenAct::setExtra(xs);
  xs->setStr("pageName", pageName);

  if (xs->isLoadMode())
  { initPage(); }
}//setextra


void 
xScrCustom::initPage(void)
{

  if (pageName == "liftud")  
  { makeVatorPage(page); setScreenSize(page.sw,page.sh); return; }
  if (pageName == "liftcall")  
  { makeCallPage(page); setScreenSize(page.sw,page.sh); return; }

  
  setScreenSize(256.0f, 256.0f);

  page.setSize(256.0f, 256.0f);
   page.resetPage();

  //  ma = 9000; //dont fade
   page.addBtn("test1",0, 16,16, 64,64);
   page.addBtn("longtext",0, 16,80, 128,32);
   page.addBtn("morelongtext\nwithspace",0, 16,160, 128,40);
 
}//initpage


void 
xScrCustom::init(void)
{
  xScreenAct::init();

  //need to setup in ctor .. 
  //or set up in extra as well

  initPage();

}//init



void 
xScrCustom::screenTest(int holdDown, bool draw, float rx, float ry) 
{
  bool down;
  down = (holdDown == 1);


  //using screenpage.h for now 
 // drawPage(xScreen & screen, xScrPage &page, float rx, float ry, bool draw, bool down)

  drawPage(this, screen, page, rx, ry, draw, down);
   
}//screentest
 