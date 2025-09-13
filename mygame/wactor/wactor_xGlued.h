

#pragma once

//regular actor glued to a mover

class xGlued : public xActor
{
public:
  xGlued(void);
  void update(void);  
  void render(void);
  void attachUpdate(int aid);
  //void mapStart(void);
  void linkToActor(xActor * a) ; //establish link

  virtual void onDetach(void);

};//xglued

REG_ACT_FOR_LOAD(xGlued)

xGlued::xGlued(void)
{
  asleep = true;
  flags |= FR_NOMOVE; //not affected by mover push -- dont let other movers steal this thing
}//ctor


  
 
void 
xGlued::onDetach(void)
{
 dead = true;
}//ondetach



void 
xGlued::update(void)
{
  if (ownerid<=0){return;}
  attachUpdate(ownerid);
  cx=pos.x; cy=pos.y; cz=pos.z;
}//update

void 
xGlued::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) ==false) {return;}
  setSkin(0);
   drawQuat(pos.x,pos.y,pos.z, ori);
  glColor4f(rgba[0],rgba[1],rgba[2], rgba[3]);
   xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);
}//render


void 
xGlued::attachUpdate(int aid)
{
  xActor * a; xColOb * ob;
  a = getAct(aid);  if (a==0){ onDetach();  return;}
   ob = a->getColob();  
   if (ob == 0)
   { 
     pos = a->pos; 
     ori = a->ori;
     return;
   }//endif    

  gamex::xVec3f tmp;   
  tmp = mpos;

    ob->ori.mulVec3(tmp);
      pos.x = ob->pos.x + tmp.x;
      pos.y = ob->pos.y + tmp.y;
      pos.z = ob->pos.z + tmp.z;

    ori = ob->ori;
    ori.mul(mori);
    ori.normalise();
    
}//attachud


void 
//xGlued::mapStart(void)
xGlued::linkToActor(xActor * a) 
{
   //xActor * a;
   xColOb * ob;      
     //a = getActByName(wstr);
     if (a != 0) 
     { 
        ownerid = a->id; 
        ob = a->getColob();  if (ob == 0) { return; }    
        mpos.setValue(cx, cy, cz);
        ob->getLocalPos(cx,cy,cz, &mpos);

        gamex::xQuat tmp;
          tmp = ob->ori;
          tmp.invert();
           mori = ori;
           mori.premul(tmp);
           mori.normalise();

        asleep = false;

        /*
        gamex::xQuat tmp;
        tmp = ob->ori;        tmp.invert();
        mori.mul(tmp);
        mori.normalise();
*/
     }//endif
}//mapstart



