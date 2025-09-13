

#pragma once

//green energy door

class xReactDoor : public xMover
{
public:
  xReactDoor(void);
  void init(void);
  void render(void);
  void onKilled(void);
  void updateColor(void);
  void gotUsed(int uid);
  void gotCmd(std::string str);
  void advHit(float d, int aid, int mid);

  void onBumpAdv(int aid);

public:
  bool handCol(xActor * a);
  xColOb * getColob(void);
  bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh);

};//xReactDoor

REG_ACT_FOR_LOAD(xReactDoor)

xReactDoor::xReactDoor(void)
{
  hp = 5000; //non destructable
  flags |= FR_NODECAL;
  flags |= FR_TRIGABLE;
  flags |= FR_NOLIGHT;

//  specFlag =  SF_ENERGY;

  drawPass = DP_ADD;
  specType = ST_REACTDOOR;

  this->forceSamp = true;

  rgba[0]=0.1;
  rgba[1]=0.7;
  rgba[2]=0.1;
  rgba[3]=0.33;

  wtag = 0; //"reactor";

  cmd = 0;
}//ctor


void 
xReactDoor::onKilled(void)
{

}//onkilled

void 
xReactDoor::gotUsed(int uid)
{
  kill();
}//gotused


void
xReactDoor::init(void)
{
  xMover::init();


  if (cmd == 1)
  { rgba[3] = 0.0f; }

 // printf("energydoor owner %d \n", colob.ownerid);


  //this->colob.bTwoSided = true;

//  if (wtag == "none") { wtag = "reactor";  } 

  //generate an auto second side?
  //.. for now lets figure that
  //out during map making

  //problem is additive
  //is already rendered 2 sided

  // lets hack in the colob
  // to force 2 sided check
  // also need to save that

  //update 
  // new editor supports making 2 sided stuff easily
  // no need for tricks anymore

}//init

void 
xReactDoor::gotCmd(std::string str)
{

  if (str == "open")  {  visible = false; }
  if (str == "close") {  visible = true; }

  if (str == "togg") {  visible = !visible; }


  if (visible)
  {
    flags |= FR_MOVER; 
    flags |= FR_SHOOTABLE;
    remFlag(FR_NOMOVE);
  }
  else
  {
    remFlag(FR_MOVER); 
    remFlag(FR_SHOOTABLE);
    flags |= FR_NOMOVE; 
  }

}//gotcmd
  
void 
xReactDoor::advHit(float d, int aid, int mid)
{
  na = 1.0f;

}//advhit


bool 
xReactDoor::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
{
 if (visible == false) { return false; }

 return xMover::lineTest(x0,y0,z0, x1,y1,z1, r, xh);
}//linetest

xColOb * 
xReactDoor::getColob(void)
{
  if (visible == false) { return 0; }

  return xMover::getColob();
}//getcolob

bool 
xReactDoor::handCol(xActor * a) 
{
  if (visible == false) { return false; }
  return xMover::handCol(a);
}//handcol


void 
xReactDoor::onBumpAdv(int aid)
{
  if (na<0.5f){na=0.5f;}
}//onbump


void
xReactDoor::updateColor(void)
{
  //ignore for this mover
}//updatecolor

void 
xReactDoor::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }


  if (cmd == 1 && na <= 0.0f ) { return; }

  if (meshPtr != 0)
  {
    glMatrixMode(GL_TEXTURE);    
    glLoadIdentity();
      glTranslatef((gt+id)*0.01f,(gt+id)*0.01f,0);
    glMatrixMode(GL_MODELVIEW);    

    setSkin(waveSkin);
    //setSkin(skin); 
    if (na > 0.0f)
    { 
      float ax,ay,az;
      float aw;
      float t;
      t = na * 0.3f;
      ax = rgba[0] + (1.0f - rgba[0]) * t;
      ay = rgba[1] + (1.0f - rgba[1]) * t;
      az = rgba[2] + (1.0f - rgba[2]) * t;
      aw = rgba[3] + (1.0f - rgba[3]) * t;
      //only visual fx, safe to update here
      na -= 0.03f; if (na<=0.0f){na=0.0f;}
     // printf("ma %0.2f \n", ma);
      glColor4f(ax,ay,az, aw);
    }
    else { glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]); }
    drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
 
    glMatrixMode(GL_TEXTURE);    
     glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);    
  }//endif


}//render



