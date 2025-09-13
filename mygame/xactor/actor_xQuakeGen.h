

#pragma once




class xQuakeGen : public xActor
{
public:
public:
  xQuakeGen(void);
  void init(void);
  void think(void);
  void gotCmd(std::string str);

};//xQuakeGen

REG_ACT_FOR_LOAD(xQuakeGen)



xQuakeGen::xQuakeGen(void)
{
  asleep = true;

  visible = false;
  
  flags = FR_TRIGABLE;

}//ctor


void
xQuakeGen::init(void)
 {

 
   pos.setValue(cx,cy,cz);


 }//init

 
void 
xQuakeGen::gotCmd(std::string str)
{
  asleep = false;

  //printf("%d quakegen got cmd  \n", gt);


}//gotcmd


void 
xQuakeGen::think(void)
{
    if (asleep) { return; }

 // printf("%d quakegen  \n", gt);

    if (getMag3(camPos.x-cx, camPos.y-cy, camPos.z-cz) > 1300)
    { return; }

    xChunk * xc;
    gamex::xVec3f p;

    p = pos;
    p.x += mrand.getRand2() * 1024;
    p.y += mrand.getRand2() * 256;
    p.z += mrand.getRand2() * 1024;

     xc = addGlobChunkExplo(p.x,p.y,p.z);
     xc->size *= 1.0f + mrand.getRand();
     
     quakeTime = 30;
     quakePow = 1.0f;

     gameSound3Name("explo",p.x,p.y,p.z, 1.0f);



}//think 




