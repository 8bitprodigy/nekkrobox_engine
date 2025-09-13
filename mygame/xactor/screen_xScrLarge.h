

#pragma once



class xScrLarge : public xScreenAct
{
public: 
  xScrLarge(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
  void render(void);

  void update(void);
  bool handCol(xActor * a);

};//xScrLarge

REG_ACT_FOR_LOAD(xScrLarge)

xScrLarge::xScrLarge(void)
{
  skin = 0;

  drawPass = 0;


    screen.screenw = 196;
    screen.screenh = 256;
    //rendersize
    nx = 196;
    ny = 256;
    na = 9000; //dont fade
    // wstr = "----";  //wstr is used for link
    // wname is used for function

    drawPass = 0;

     xrad = yrad = zrad =  128.0f;
   

}//ctor

void 
xScrLarge::render(void)
{
  xScreenAct::render();

   gamex::xVec3f bmin, bmax;
   bmin.x = screen.screenw * -0.5f;
   bmin.y = screen.screenh * -0.5f;
   bmin.z = -64.0f;

   bmax.x = screen.screenw * 0.5f;
   bmax.y = screen.screenh * 0.5f;

     setSkin(0); glColor4f(1,1,0,1);
    drawObb(1.0f, screen.pos, screen.ori, bmin, bmax);  
}//render


//gamex::xVec3f pointObbDist(gamex::xVec3f * p,  float scale, gamex::xVec3f * bpos, gamex::xQuat * bori)

//extern void warpFx(float ax, float ay, float az);

void
xScrLarge::update(void)
{
  xScreenAct::update();
  checkCol();

  //for now only teleport player
  xActor * a;
  a = getAct(playerId);
  if (a==0){return;}
  gamex::xVec3f v, p;
  v = pointObbDist(&a->pos,1.0f,  &screen.pos, &screen.ori);
//  printf("%d pointobbdist %d  -  [%0.2f][%0.2f][%0.2f] \n", gt, id, v.x,v.y,v.z);
  v.x = abs(v.x);
  v.y = abs(v.y);

  //p = a->pos; p.x+=a->vx; p.y+=a->vy; p.z+=a->vz;
  //p = pointObbDist(&p, 1.0f, &screen.pos, &screen.ori);

  //need to be close enough to warp but need to place in front of other screen
  //or you will get into its obb and also set overwarp
  //ideal would be to see if the movement goes through the plane
     //but its still bugged if you go backwards

  //going backwards causes problems anyway
  //so only let teleporting go to markers

/*
  if (v.x < screen.screenw*0.5f && v.y < screen.screenh*0.5f && v.z < 32 && v.z > -32)
//  if (v.x < screen.screenw*0.5f && v.y < screen.screenh*0.5f && p.z < 0.0f)
  {
    printf("%d inside scrlarge \n", gt); 
  
    //setting it too large will ignore the warp in too large speeds
    if (a->overWarp > gt) { a->overWarp=gt+10; return;}


      
     xActor * b;
      b = getActByName(wtag);
      if (b==0){printf("xscrlarge not found wtag [%d]\n", wtag);}
      if (b!= 0)
      {
        if (b->specType==ST_SCREEN)
        { printf(" **** [%s]: dont warp into another screen! *** \n", this->wname.c_str()); return;}

        warpFx(a->pos.x, a->pos.y, a->pos.z);


       gamex::xVec3f pb;
       gamex::xQuat q; q= b->ori; 

       //prob .. only do this if the target is another screen
       if (b->specType==ST_SCREEN) { q.rotYaw(3.1415f); }

       a->setOri(q);
       float ms; ms=16;
       a->vx = q.getFrontX()*ms;
       a->vy = q.getFrontY()*ms;
       a->vz = q.getFrontZ()*ms;

        pb = b->pos;
        pb += q.getFront()*8.0f;
//       a->setPos(b->pos.x, b->pos.y, b->pos.z);
        a->setPos(pb.x, pb.y, pb.z);
        a->overWarp=gt+10;

      }//endif
  }//endif

*/

}//update


bool 
xScrLarge::handCol(xActor * a) 
{
  if (a->hasFlag(FR_MOVER)) { return true;  }
  if (a->hasFlag(FR_NOMOVE)) { return true;  }

    
  
  return true;
}//handcol


void 
xScrLarge::screenTest(int holdDown, bool draw, float rx, float ry) 
{
   if (draw)
   {
     setSkin(waveSkin);
      glColor4f(1,1,1,1); 
     screen.drawRect(0,0,screen.screenw, screen.screenh);
   }//endif
}//screentest

