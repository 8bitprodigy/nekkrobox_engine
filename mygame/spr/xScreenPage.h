

#pragma once


#define PC_NONE 0
#define PC_LIFTUP 10
#define PC_LIFTDOWN 20
#define PC_LIFTCALL 30

struct xScrButton
{
  std::string name;
  int spec;
  int cmd;
  float cx, cy;
  float cw, ch;
};//scrbutton

#define MAXSCRBTN 16

struct xScrPage
{
  xScrButton vecBtn[MAXSCRBTN];
  int numBtn;
  int skin;
  float sw, sh;

  xScrPage(void);

  void resetPage(void);
  void setSize(float aw, float ah);

  //default grey button with text
  xScrButton * addBtn(std::string name, int cmd,
    float cx, float cy, float cw, float ch);

  //sprite (rectangle) as button without text
  xScrButton * addSprBtn(std::string sprName, int cmd,
     float cx, float cy, float cw, float ch);
};//scrpage

xScrPage::xScrPage(void)
{ 
  numBtn = 0; 
  skin = 0;
  skin = 89;
  sw = 640.0f;
  sh = 480.0f;
}//ctor

void 
xScrPage::resetPage(void)
{ 
  numBtn = 0;
}//resetpage

void 
xScrPage::setSize(float aw, float ah)
{
  sw = aw;
  sh = ah;
};//setsize


xScrButton * 
xScrPage::addBtn(std::string name, int cmd,
                 float cx, float cy, float cw, float ch)
{
  xScrButton * a;
  a = &vecBtn[numBtn];
  numBtn += 1;
  if (numBtn >= MAXSCRBTN) { numBtn = MAXSCRBTN - 1; }
  a->name = name;
  a->cx = cx;
  a->cy = cy;
  a->cw = cw;
  a->ch = ch;
  a->spec = 0;
  a->cmd = cmd;

  return a;
}//addbtn

xScrButton * 
xScrPage::addSprBtn(std::string sprName, int cmd,
     float cx, float cy, float cw, float ch)
{
 xScrButton * a;
 a = addBtn(sprName, cmd, cx,cy,cw,ch);
 a->spec = 1;

 return a;
}//addsprbtn

static int pushidx = -1;
  
   



static inline bool drawButton(xScreen & screen, int idx, bool draw, bool down, float rx, float ry,
               std::string str, xScrButton * btn)
{
  float ax, ay, aw, ah;
  ax = btn->cx;
  ay = btn->cy;
  aw = btn->cw;
  ah = btn->ch;

  bool over;
  over = (rx<ax||rx>ax+aw||ry<ay||ry>ay+ah) == false;

  if (draw)
  {
  
    if (btn->spec == 0)
    {
      //todo -- soft edged rectangle skin
      setSkin(0);
      
      if (over) { glColor4f(0.63f,0.63f,0.63f,1.0f); }
      else { glColor4f(0.38f, 0.38f, 0.38f, 1.0f); }

      screen.drawRect(ax,ay,aw, ah);
    //todo -- align in center
    setSkin(myFont.skinid); glColor4f(1,1,1,1);
      screen.writeStr(&myFont, ax+8,ay+ah*0.25f, str, 16.0f); 
    }
    else if (btn->spec == 1)
    {
      xSprite * xs;
      xs = getSpr(btn->name);
      
      if (over) { glColor4f(0.99f,0.99f,0.99f,1.0f); }
      else { glColor4f(0.68f, 0.68f, 0.68f, 1.0f); }

      if (xs != 0)
      {
        setSkin(xs->skin);
        screen.drawRect(ax,ay,aw,ah, xs->u0, xs->v0, xs->u1, xs->v1);
      }


    }//endif
  

  }//endif

  if (over && down) { pushidx = idx; return true;}

  return false;
}//drawbutton

void sendPathFrame(xActor * a, int f)
{ 
  std::string str;
  str = makeStr("frame%d",f);
  if (a->asleep == false ) { return; }
  a->gotCmd(str);
}//sendpathframe

void callPathFrame(xActor * a, int id)
{ 
  std::string str;
  str = makeStr("toact%d", id);
  if (a->asleep == false ) { return; }
  a->gotCmd(str);
}//sendpathframe

void procPageCmd(xActor * m, int cmd)
{
  xActor * a;
  std::string str;
  int k;

  if (cmd == PC_LIFTCALL)
  {
    //a = getActByName(
    //this might return other caller..
    //argh
    a = getActByTag(m->wtag, FR_MOVER, m->id);
    if (a==0){return;}
    //now its ridiculous
    callPathFrame(a, m->id);
    return;
  }//endif





    a = getAct(m->ownerid);
    if (a == 0) { return; }
    k = a->startFrame;

  if (cmd == PC_LIFTUP)
  {
    //this is getting ridiculous
    sendPathFrame(a, k+20);
    return;
  }
  
  if (cmd == PC_LIFTDOWN)
  {
    sendPathFrame(a, k-20);
    return;
  } 

}//procpagecmd



void drawPage(xActor * m, xScreen & screen, xScrPage &page, float rx, float ry, bool draw, bool down)
{
  pushidx = -1;

  setSkin(0); glColor4f(1,1,1,0.5f);
  screen.drawRect(0,0, 640, 480);

  int i; xScrButton * xb;
  for (i=0;i<page.numBtn;i+=1)
  {
    xb = &page.vecBtn[i];
    drawButton(screen, i+1, draw, down, rx,ry, 
      xb->name, xb);
    
    if (pushidx == i+1)
    {
      printf("%d button pushed %d \n",gt,pushidx);

      if (draw == false)
      { procPageCmd(m, xb->cmd); }

    }//endif

  }//nexti

}//drawpage


void makeVatorPage(xScrPage &page)
{
  xScrButton * xb;
  page.resetPage();
  page.setSize(256, 256);

  xb = page.addSprBtn("vatorbtn_up", PC_LIFTUP, 0,0, 256,128); 
  xb = page.addSprBtn("vatorbtn_down", PC_LIFTDOWN, 0,128, 256,128); 

}//makevatorpage


void makeCallPage(xScrPage &page)
{
  xScrButton * xb;
  page.resetPage();
  page.setSize(256, 256);

  xb = page.addSprBtn("vatorbtn_down", PC_LIFTCALL, 0,0, 256,256); 

}//makevatorpage