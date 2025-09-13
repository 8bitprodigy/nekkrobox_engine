

#pragma once

struct xEnding
{
 public:
  int xt;
  int haty;
  int funy;
  float manAlpha;
  float gramAlpha;
  float monstAlpha;
  
public:
  xEnding(void);
  void reset(void);  
  void drawEnding(void);
  
};//xending

xEnding ending;


 xEnding::xEnding(void)
 { reset(); }
 
 
void 
xEnding::reset(void)
{
  xt = 0;
  haty = 0;
  funy = 300;
  manAlpha = 1.0f;
  gramAlpha = 0.0f;
  monstAlpha = 0.0f;
  
}//reset 
 
void drawEndText(float ax, float ay,  std::string str, float size)
{

  glColor4f(0,0,0,1);
  bigFont.writeStr(ax+2,ay+2, str, size); 
  glColor4f(1,1,1,1);
  bigFont.writeStr(ax,ay, str, size); 

}//drawentext


void 
xEnding::drawEnding(void)
{
    


  float ax,ay;
  int i;  int num;


    num = 1;
    if (bDebug && isKeyDown(KEY_U))
    { num = 8; }

    for (i=0;i<num;i+=1)
    {
      xt += 1;

      if (xt > 100)
      { haty -= 1; }

      if (xt > 300)
      {
        funy -= 1;
        if (funy<0){funy=0;}
      }

      if (xt > 800)
      {
        manAlpha -= 0.01f;
        if (manAlpha < 0.0f) { manAlpha = 0.0f; }
      }

      if (xt > 930)
      {
        gramAlpha += 0.005f;
        if (gramAlpha > 1.0f) { gramAlpha = 1.0f; }
      }

      if (xt > 1130)
      {
        monstAlpha += 0.005f;
        if (monstAlpha > 1.0f) { monstAlpha = 1.0f; }
      }
    }//nexti


    setSkin(0); glColor4f(0,0,0,1); 
     xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 

    if (xt > 100 && xt < 600)
    {
      glColor4f(1,1,1,1);
      setSkin(bigFont.skinid);
      bigFont.alignMode = 1;
      drawEndText(320,380, "In the end you went insane.", 16);
      bigFont.alignMode = 0;
    }


    glColor4f(1*manAlpha,1*manAlpha,1*manAlpha,1);
    if (xt<=650||xt>=680)
    { drawSprAdv(getSpr("endman1"), 320, 240); }

    if (xt > 650 && xt < 680)
    { drawSprAdv(getSpr("endman2"), 320, 240+1); }


    drawSprAdv(getSpr("endhat"), 320-10, 240-80+haty);
    drawSprAdv(getSpr("endfunnel"), 320-10, 240-120-funy);


      int f;
      f = (xt / 5) % 14;
      glColor4f(1,1,1,monstAlpha);
      drawSpr(getSpr(makeStr("biterend%d",f)), 100, 480-128);

      f = (xt / 3) % 20;
  
      glColor4f(1,1,1,gramAlpha);
      drawSpr(getSpr(makeStr("gramo%d",f)), 640-100, 480-128);




      glColor4f(1,1,1,1);
      setSkin(bigFont.skinid);
      bigFont.alignMode = 1;

      float ah = 19;
      int pt; pt = 100;
      int kt; kt = 1000;
      ax = 320; ay = 20;
      if (xt > kt ) {  drawEndText(ax,ay, "Nekkrobox", 16);  }kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "the long distance call of Chutulu (sic)", 16);  } kt += pt+50; ay+=ah;
      ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "created by Mutantleg", 16);  } kt += pt+50; ay+=ah;
      ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "for the itch.io Bad Lovecraft Games jam", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "in 2020", 16);  } kt += pt+50; ay+=ah;
      ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "Intro music \"Industrial chasm\" by timbeek.com", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "Ingame music \"lights out\" by memoraphile", 16);  } kt += pt+50; ay+=ah;
  //    if (xt > kt ) {  drawEndText(ax,ay, "(both were free on gamedevmarket.net)", 8);  } kt += pt+50; ay+=ah;
      ay+=ah;     
      if (xt > kt ) {  drawEndText(ax,ay, "Ending music ", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "\"You Know What I Mean\" by Al Bernard ", 16);  } kt += pt+50; ay+=ah;
  //    if (xt > kt ) {  drawEndText(ax,ay, "(which is in the Public Domain)", 8);  } kt += pt+50; ay+=ah;
      ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "Dedicated to H. P. Lovecraft", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "who inspired (and provided material)", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "for generations of game developers", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "comic artists, writers, video makers", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "(probably till the end of time)", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "and one day we will do it justice", 16);  } kt += pt+50; ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "just not today", 16);  } kt += pt+50; ay+=ah;
      ay+=ah;
      if (xt > kt ) {  drawEndText(ax,ay, "Thanks for playing!", 16);  } kt += pt+50; ay+=ah;

      
    
      bigFont.alignMode = 0;
     

   // drawLabel(8,8, 16, makeStr("xt %d \n", xt) ); 
  
}//drawending