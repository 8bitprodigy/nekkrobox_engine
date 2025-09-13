
#pragma once 



//todo -- use seperate linetest for use and shoot


class xScreenAct : public xActor
{
public:
  xScreen screen;
  int lastHeld;
  float scrw, scrh; //screen size in world
public:
  void setExtra(xSaveInfo * xs);

public:
  xScreenAct(void);

  void gotHit(float d) ;
  void update(void);
  void render(void);
  void gotUsed(int uid) ;
  void advUsed(int useHold);
  bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh);
  void init(void);
//  void mapStart(void); //todo -- rename to onMapStart
  //void onMapStart(void); //todo -- rename to onMapStart

  void linkToActor(xActor * a);

public:
  virtual void screenTest(int holdDown, bool draw, float rx, float ry);
  virtual void screenTestAdv(int holdDown, bool draw);
public:
  void setScreenSize(float aw, float ah);

};//xscreenact

REG_ACT_FOR_LOAD(xScreenAct)


  void 
  xScreenAct::setExtra(xSaveInfo * xs) 
  {
    xs->setScreen("screen" , screen);
    xs->setInt("lastHeld", lastHeld);
    xs->setFloat("scrw", scrw);
    xs->setFloat("scrh", scrh);
  }//setextra

  xScreenAct::xScreenAct(void)
  { 
    //drawPass = 1; //PASS_SCREEN; 
    drawPass = 2;

    gx = 64;  gy = 48;
    scrw = 64.0f; scrh = 48.0f;
    //mx = 128; my = 96;
    na = 512.0f; //fade distance //8192 or above for no fade
    na = 2048.0f;
    //also its invisible above 8192 distance
    xrad = yrad = zrad =  64.0f;
    lastHeld = 0;

    specType = ST_SCREEN;
    //todo -- update comments -- or add fading 
  }//ctor

  //todo -- check if invincible? (just set non shootable?)
   
  void 
  xScreenAct::gotHit(float d) 
  { 

  //  if (hp<=0.0f) { return; } hp = -1.0f;
    //flags = 0;
  }//gothit

  void 
  xScreenAct::update(void)
  {
    
    if (ownerid > 0)
    {
      xActor * a; xColOb * ob;
      a = getAct(ownerid); if (a==0){return;}
       ob = a->getColob();  if (ob == 0) { return; }    

       //no matter what i do we seem 1 frame late

      gamex::xVec3f tmp;   
      //gamex::xQuat wori;
      tmp = mpos;
       //tmp.setValue(cx,cy,cz);
        ob->ori.mulVec3(tmp);
          cx = ob->pos.x + tmp.x;
          cy = ob->pos.y + tmp.y;
          cz = ob->pos.z + tmp.z;

          
          //why is this part broken now??
          //update: was pushed by the mover
        ori = ob->ori;
        ori.mul(mori);
        ori.normalise();
       

        //breaks the linetest .. argh..

          screen.ori = ori;
          screen.pos.setValue(cx,cy,cz);
          pos.setValue(cx,cy,cz);

       //bugfix:
       //important (pos has changed)
          putInGrid();
    }//endif
    
  
  }//update


void 
xScreenAct::linkToActor(xActor * a) 
{
  if (a==0){ return; }

  xColOb * ob;    

    ob = a->getColob();  if (ob == 0) { return; }    

    ownerid = a->id; 
  
    mpos.setValue(cx, cy, cz);
    ob->getLocalPos(cx,cy,cz, &mpos);

    gamex::xQuat tmp;
    tmp = ob->ori;
    tmp.invert();
    mori = ori;
    mori.premul(tmp);
    mori.normalise();

}//linktoactor

/*
  //todo-- use new link .. ?
  void 
  xScreenAct::onMapStart(void)
  {
    //todo -- is mapstart a good name?
    //only called on mapLoad.. (and on it load from save)

     xActor * a;   
//     a = getMoverByName(wstr);
     a = getActByName(wstr);
     if (a != 0)  { linkToActor(a);  }

  }//mapstart
*/

  void 
  xScreenAct::init(void)
  {
    //init
    skin = getSurfSkin("broken");

    ori.normalise();
    screen.ori = ori;
    screen.pos.setValue(cx,cy,cz);
    pos.setValue(cx,cy,cz);

    flags |= FR_SHOOTABLE;
    flags |= FR_USEABLE;
    flags |= FR_NOMOVE;
    flags |= FR_NODECAL;

    hp = 1.0f;
    putInGrid();


    //hack -- screen size from map data
    if (gz > 1.0f)
    {
      scrw = gx;
      scrh = gy;
    }

  }//init


  void 
  xScreenAct::setScreenSize(float aw, float ah)
  {

     screen.screenw = aw; 
     screen.screenh = ah;
   
     screen.scalex = scrw / aw;
     screen.scaley = scrh / ah;


     float r;
     r = scrw > scrh ? scrw : scrh;
     r *= 0.5f;
     xrad = yrad = zrad = r;
     

  }//setscreensize


 bool 
 xScreenAct::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
  {
    bool hit; float t;
    hit = screen.lineTest(x0,y0,z0,  x1,y1,z1, r, &t);

     //  printf("%d linetest %d \n",gt, id);

    //need to return hit t to work with other usable actors
    if (xh!=0){xh->t = t;}

    if (hit) { reload = gt + 3; }
    //xh was only used for debug
    return hit;
  }//linetest

 /*
 bool 
 xScreenAct::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
  {
     float vx, vy, vz; float kx, ky, kz;    float nx,ny,nz;
     float u; float v;
        
     vx = x1 - x0;    vy = y1 - y0;   vz = z1 - z0;
     //nx = -ori.getFrontX();     ny = -ori.getFrontY();     nz = -ori.getFrontZ();  //ori is now local ori
     nx = -screen.ori.getFrontX();     ny = -screen.ori.getFrontY();     nz = -screen.ori.getFrontZ(); 
     u = (nx * (screen.pos.x - x0))  +   (ny * (screen.pos.y - y0))   +  (nz * (screen.pos.z - z0));
     if (u > 0.0f) { return false; }
     if (u == 0.0f) { return false; } 
     u /= (nx*vx + ny*vy + nz*vz);
      
      if (u < 0.0f || u > 1.0f) { return false; }
      kx = x0 + vx * u;      ky = y0 + vy * u;      kz = z0 + vz * u;
        gx=kx; gy=ky; gz=kz;

     // if (xh!=0) {  xh->t = u; }
       // cheat and return a shorter ray for screens
      if (xh!=0) {  xh->t = u;  xh->t -=0.33f; if (xh->t<0.0f){ xh->t =0.0f; }  }
     // if (xh!=0) {  xh->t = u;  xh->t -= 0.11f; if (xh->t<0.0f){ xh->t =0.0f; }  }

     // kx-=cx; ky-=cy; kz-=cz;        
      kx -= screen.pos.x;
      ky -= screen.pos.y; 
      kz -= screen.pos.z;
      u = (screen.ori.getSideX() * kx) + (screen.ori.getSideY() * ky) + (screen.ori.getSideZ() * kz);
      v = (screen.ori.getUpX()   * kx) + (screen.ori.getUpY()   * ky) + (screen.ori.getUpZ()   * kz);  

      float ax, ay;
     // ax = screen.cmaxx - screen.cminx;
     // ay = screen.cmaxy - screen.cminy;
      ax = screen.screenw * screen.scrscale;
      ay = screen.screenh * screen.scrscale;
      v = ay - (v+(ay*0.5));      u = (u+(ax*0.5));        
      u /= screen.scrscale;       v /= screen.scrscale;
      //printf("v %0.2f   u %0.2f \n", v, u);

      //if (u<0.0f) { return false; } else if (u > screen.screenw) { return false; }
      //if (v<0.0f) { return false; } else if (v > screen.screenh) { return false; }
      if (u<screen.cminx) { return false; } else if (u > screen.cmaxx) { return false; }
      if (v<screen.cminy) { return false; } else if (v > screen.cmaxy) { return false; }

      screen.ratx = u;      screen.raty = v;

        reload = gt + 3;

        //if (bDebug && xh != 0) { printf("xht %0.2f \n", xh->t); }

      return true;
  }//linetest 
  */

  void 
  xScreenAct::gotUsed(int uid) 
  {}

  void 
  xScreenAct::advUsed(int useHold)
  {
    //printf("screenact gotused \n");
    //todo -- how to makes buttons the same as in render
    //use fixed number? e.g. buttons[12] or something?
    //targid = uid;
    screenTestAdv(useHold, false);
  }//gotused


 void 
 xScreenAct::screenTestAdv(int holdDown, bool draw)
  {

    float rx, ry;
    rx= -99; ry=-99;
    //ignore linetest by bullets
    //ignore if player too far
    if (reload >= gt && focusId == id)
    {   rx = screen.ratx; ry = screen.raty; }

    if (holdDown > 0) { lastHeld = gt + 3; }

    //if (down) { printf("screentestadv %d %d -- %0.2f %0.2f \n", gt,  id, rx, ry); }
    //ignores virtual call for screentest??
     //update: created two screens on top of each other
    screenTest(holdDown, draw, rx, ry); 

    
    if (draw && bDebug && isKeyDown(KEY_G)) //debug mouse
    {  setSkin(0); glColor4f(1,0.2,0.2,0.75f); screen.drawRect(rx-4,ry-4, 8,8); }
  }//screentestadv

 void 
 xScreenAct::screenTest(int holdDown, bool draw, float rx, float ry) 
  {
    bool down;
    down = holdDown == 1;
     if (down) { printf("screentest down %d  %d \n",gt, id ); }
    if (draw == false) { return; }
      
    
      glColor4f(1,1,1,0.5f); setSkin(0);
      screen.drawRect(0,0, 640, 480);


      glColor4f(1,1,1,1);
      //screen.drawSprRot(getSprite("bubble"), screen.ratx, screen.raty, float(gt)*0.1f, 1.0f);
      //screen.drawSprRot(getSprite("bubble"), rx, ry, float(gt)*0.1f, 1.0f);
      screen.drawSprRot(getSprite("bubble"), rx, ry, float(gt)*0.1f, lastHeld>=gt?2:1.0f);
      //screen.drawRect(
  }//screentest
  
 



  void
  xScreenAct::render(void)
  {  
    if (isVisible(cx, cy, cz, xrad)==false) { return; }

    screenTestAdv(0, true);

    if (bDebug && isKeyDown(KEY_G))
    {
      drawQuat(screen.pos.x, screen.pos.y, screen.pos.z, screen.ori);
      setSkin(0); glColor3f(1,1,1);  
       xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
    }//endif
  }//render







