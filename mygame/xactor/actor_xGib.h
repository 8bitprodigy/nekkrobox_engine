

#pragma once





class xGib : public xBlob // xTrash
{
public:
  xGib(void);
  void update(void);
  void gotUsed(int uid);
  void advHit(float d, int aid, int mid);
  void gotImp(float ax, float ay, float az);
  void onKilled(void);
    


};//xGib

REG_ACT_FOR_LOAD(xGib)


xGib::xGib(void)
{
 wstr = "gib";

 flags |= FR_HELDABLE;
 flags |= FR_USEABLE;
 

  //  walk.adot=1.5f;
    walk.adot = 1.8f;
}//ctor
  
void 
xGib::gotImp(float ax, float ay, float az)
{
//  if (ay >= 0.0f) { ay = 2.5f; }
  if (ay < 0.0f) { ay  = 0.0f;}
  vx+=ax;
  vy+=ay;
  vz+=az;
  asleep = false; 
}//gotimp


void 
xGib::advHit(float d, int aid, int mid)
{
  if (walk.onGround == false) { return; }
  if (d > 30.0f) { return; }
  xBlob::advHit(d,aid,mid);
}//advhit


void 
xGib::gotUsed(int uid)
{ if (uid<0){  dead=true; } }


void 
xGib::onKilled(void)
{

  gameSound3Name("squish",cx,cy,cz, 0.5f);

    xActor * a;
    a = addDecal(cx,cy,cz, cx,cy-64.0f,cz, 90.0f+mrand.getRand()*90.0f*scale, true);
    if (a != 0) {
      a->skin = 20; 
        getBloodColor(this, a->rgba);
       a->rgba[3] = mrand.getRand()*0.5f + 0.5f;
    }//endif


  xChunk * xc;
  float ms;
  int i;

      ms = 8;
      for (i=0;i<15;i+=1)
      {
        xc  = addGlobChunkShell(pos.x,pos.y,pos.z);
         setChunkSpr(xc, getSpr("blood"));
          xc->curAnim = -1;
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*15;
     //   xc->curAnim = 3;
       // getLmapRgba(xc->pos, xc->rgba);
        getBloodColor(this, xc->rgba);
 //       xc->rgba[0] *= 0.6f;
   //     xc->rgba[1] *= 1.0f;
    //    xc->rgba[2] *= 0.0f;
        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;
        //xc->fade = 0.01f;
        xc->hp = 500;
        xc->fade = 0.003f + fxrand.getRand()*0.01f;
       // xc->size *= fxrand.getRand()+1.0f;
        xc->size *= 0.5f;
        xc->rad = xc->size*0.5f;
      }//nexti

}//onkilled



void 
xGib::update(void)
{

  if( (gt+id)%5 ==0 ) {  inWater = (isWaterAt(cx,cy,cz)) ? 1 : 0; }

  if (inWater==1) { float ms; ms=0.93f; vx*=ms; vy*=ms; vz*=ms; }

 float py;
 py = vy;

  xBlob::update();
     ori.ballRot(vx, vz, crad * 2.0f);

  //feels better if they dont rotate
   //  ori.ballRot(vx, vz, crad * 3.0f);
  //  ori.normalise();

  if (walk.wallHit)
  {
    if (walk.hasGroundFlag(SF_LAVA))
    {
      xChunk * xc;
       xc = addGlobChunkExplo(cx,cy,cz);
       xc->size=64.0f;
    
      dead=true;
      return;
    }//endif3

 
    if (py < -11.0f && vy > 1.0f)
    {
      //printf("biogib fall %d %d %0.2f \n",gt,id, py);
      kill(); 
    }//endif

  }//endif

 // printf("cy %0.2f walk miny %0.2f \n", cy, walk.miny); 
 // if (  cy - 32.0f > walk.miny )  //not set for ballupdate
//  if (walk.onGround == false)

  reload += 1;
  if (vy<0.1&&vy>-0.1) { reload += 30; } 
  if (reload < 100 && ((gt+id)%2==0))
  {
   xChunk * xc; 
    xc = smallBloodFx(pos);
    xc->gy = -0.05f;
    xc->vel.setValue(vx,vy,vz);
    xc->dec = 0.98f;
    xc->vel *= 0.5f;
    xc->pos.x += fxrand.getRand2()*64*scale;
    xc->pos.y += fxrand.getRand2()*64*scale;
    xc->pos.z += fxrand.getRand2()*64*scale;
  }//endif

  if (walk.wallHit && dmgTime < gt)
  {
    wallhit += 1;

    //advHit(5, -1,-1);


    dmgTime = gt + 30;
    //walk.wallHit = false;
   
    xActor * a;
    a = addDecal(cx,cy,cz, cx+vx*-8.0f,cy+vy*-8.0f,cz+vz*-8.0f, 90.0f+mrand.getRand()*90.0f*scale, true);
    if (a != 0) {
      a->skin = SKIN_BLOODSPLAT; 
        getBloodColor(this, a->rgba);
//      setBloodColor(a->rgba);
       //a->rgba[0] = rgba[0]*0.85;
       //a->rgba[1] = rgba[1]*0.85;
       //a->rgba[2] = rgba[2]*0.85;
       a->rgba[3] = mrand.getRand()*0.5f + 0.5f;
 
       //looks stupid
       //scale -= 0.1f;if (scale<=0.1f) {kill(); return; }
       scale *= 0.98f;
       if (reload > 100)
       { hp -= 1; if (hp<=0){kill(); return;} }
      }//endif3

    //printf("%d %d gib decal hit %d \n", gt,id, int(hp));


  }//endif
}//update
 





