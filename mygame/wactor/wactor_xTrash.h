

#pragma once


//need a better name for these 


class xTrash : public xActor
{
public:
  xMdx4 * mesh;
  xWalk5 walk;
  int inWater;
public:
  void setExtra(xSaveInfo * xs);
public:
  xTrash(void);
  void init(void);
  void update(void);
  void render(void);
  bool handCol(xActor * a);
public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);


};//xTrash

REG_ACT_FOR_LOAD(xTrash)


void 
xTrash::onYawPush(float yp)
{
  ori.rotYaw(-yp);
}//onyawpush


void 
xTrash::onPush(float ax, float ay, float az)
{

  walk.pos.setValue(ax,ay-drawOffy,az);

  asleep = false;

}//onpush



xTrash::xTrash(void)
{
 // wstr ="soda"; 
//    flags |= FR_SHOOTABLE;
  flags |= FR_MINIBLOCK;
//  flags |= FR_SHOOTABLE;
//  flags |= FR_USEABLE;
 // specType = ST_ITEM;
 
 wstr = "sphere";

 forceSamp = true;


   crad = 16.0f;
   //yrad=zrad= xrad = crad * 2;
   
   yrad=zrad= xrad = 64.0f;

   hp = 60.0f;

    onMoverId =-999;   
  
    matter = 1; //flesh
    matter = 3;
    
    //cant make sense of this
    //update
    //it seems its the mover that is trapping them
    //if the crad is too small
    //its too close to the mover and moved before bounced
    crad = 9; //the smaller the bounce works?
//    walk.rad = crad; 
    walk.rad = 24;
     crad=walk.rad*0.5f;

     walk.adot = 2.0f;
    walk.standHeight = walk.rad;
    walk.crouchHeight = walk.rad;
    walk.feetRad = walk.rad;
    walk.clampGround = false;

    mesh = 0;

}//ctor
  
void
xTrash::init(void)
 {
   pos.setValue(cx,cy,cz);
   walk.pos = pos;

   //requestmesh guaranteed to give back a pointer
   mesh = requestMesh(wstr);
   skin = mesh->skin;

    putInGrid();
 }//init

void 
xTrash::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  xs->setInt("inWater", inWater);
  xs->setWalk5("walk", walk);
}//setextra



void 
xTrash::update(void)
{
  //just go to sleep if havent moved in a while
  
  vx *= 0.999f;  vy *= 0.999f;  vz *= 0.999f;

  if (walk.onGround)
  { vx*=0.9f; vz*=0.9f; }


  walk.vx= vx; walk.vy= vy; walk.vz=vz;
   walk.fall(0.35f); 
   walk.limitSpeed();
     //walk.ballUpdate();
     walk.update();
   onMoverId = walk.onMoverId;

   if (walk.vy >= 0.0f && vy < -0.5f)
   {
     walk.vy = vy * -0.5f;
   }

 
  vx=walk.vx; vy=walk.vy; vz=walk.vz;


  pos = walk.pos;
  pos.y += drawOffy;
//  pos = walk.drawPos; //still not good with elevators

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

  if (cy < wmap.min.y-128.0f) { dead = true; return; } //fallen off map 

 
     hp -= 0.01f; 

    if (hp < 1.0f)
    { rgba[3] = hp; drawPass = 2; if (hp<=0.0f){dead=true;} }


}//update

 bool 
 xTrash::handCol(xActor * a) 
 {
   if (a->hasFlag(FR_BLOCK|FR_MINIBLOCK)==false) { return true; }
   if (a->id == ownerid) { return true; }

    if (a->hp<=0.0f){return true;}
    float nx, nz, ny; float dot;
    gamex::xVec3f p;
    p = a->pos;
    nx = pos.x - p.x;
    ny = pos.y - p.y;
    nz = pos.z - p.z;
    float d;  d = getMag3(nx,ny,nz);
    if (d > (crad+a->crad)) { return true; }
    if (d==0.0f) { return true; }
    nx/=d; ny/=d; nz/=d;  
    dot = nx*vx + nz*vz + ny * vy;
    dot *= 2.0f;
    if (dot < 0.0f) 
    { 
      //only push other cans
      if (a->hasFlag(FR_MINIBLOCK))
      { a->vx += vx*0.5f;      a->vy += vy*0.5f;      a->vz += vz*0.5f;
        a->asleep = false;  
      }//endif2

      vx -= nx * dot;  vz -= nz * dot;  vy -= ny * dot; 
    }//endif
    

   return true;
 }//handcol

  

 void 
 xTrash::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  if (bDebug && isKeyDown(KEY_G))
  {
    setSkin(0); glColor4f(1,0,0,1);
      xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
      xDraw::drawCube(walk.pos.x-4,walk.pos.y,walk.pos.z-4,8,-walk.standHeight,8);
  }//endif


 //  if (asleep == false && walk.onGround == false)
 //   { addShadow(id, cx,cy+8.0f,cz, 8.0f, 32.0f, 0, rgba[3], 512.0f );  }

    setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    if (nightView == 1) { glColor4f(0,0,0,1); }
    enableLight();
     drawMesh(mesh, cx,cy,cz, &ori, scale);
    disableLight();

 }//render

