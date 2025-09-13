

#pragma once


//nah use different class for each of these 
// cmd 0  bullet
// cmd 1  rocket
// cmd 2  no wall fx
// cmd 3 bounce


//todo -- make this more generic
//just a base for the various bullets


class xBull : public xActor
{
public:
  xMdx4 * mesh;
  int inWater;
  int decSkin;
  bool dontGib;


  //now what.. 
  int partId; //particle parent id (not saved)
  int moverHit; //replacement of partid

  bool invHit; //invincible got hit (not saved)
public:
  void setExtra(xSaveInfo * xs);

public:
  xBull(void);
  void init(void);
  void update(void);
  void render(void);
  //bool handCol(xActor * a);
  virtual void onWallHit(void);
  virtual void wallHitFx(void);
  virtual void onMaxDist(void) {} //maxdist

public:
  //NEW -- manipulate all decals with this (size, texture, angle etc)
  virtual void setDecalVal(xActor * a);
  virtual void onSplash(float ax, float ay, float az);


    //im not sure if i still use it
  //so far used for melee only
  virtual void sndHit(int m);
  
public:
  void onKilled(void);
  bool onActHit(xActor * a, xHitInfo * xh);
  //void addWallDecal(void);

public:
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);

};//xbull

REG_ACT_FOR_LOAD(xBull)

xBull::xBull(void)
{
   hp = 50;
   xrad=yrad=zrad=24;
   wait = 1;
   drawPass = 2;
   mesh = 0;
//   crad = 3;
   crad = 1.0f;

   punchx = 1.0f;
   punchy = 0.0f;

   flags |= FR_NOMOVE;

   //reused for decal
   skin = 24;
   decSkin = 24;
   na = 16.0f; //decal radius
//   matter = 0; //used to check what to spawn on hit -1 is default
   matter = -1;
   inWater = 0;

   partId = -1; //particle parent id (not saved)
   dontGib = false;

   moverHit = 0;
   invHit = 0;
}//ctor

void xBull::init(void)
{
  xrad = getMag3(vx,vy,vz);
  yrad=zrad=xrad;
  if (isWaterAt(cx,cy,cz)){ inWater = 1; }
  //decSkin = skin;
}//init

void 
xBull::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  xs->setInt("inWater", inWater);
  xs->setInt("decSkin", decSkin);
  xs->setBool("dontGib", dontGib);

  xs->setInt("moverHit", moverHit);

}//setextra



/*
void
xBull::addWallDecal(void)
{
  xActor * a;
  a = new xHole();
    a->cx = cx; a->cy=cy; a->cz = cz;
    a->vx = vx; a->vy =vy; a->vz=vz;
  addAct(a);
  holeList.addId(a->id);

   xPart * p;
    p = wpart.addPart(getAnim("smoke"),cx,cy,cz,0,0,0);
    p->vy =  0.1f;
    p->animSpeed*=0.5;
    p->scale=0.25f; //+mrand.getRand2()*0.1f;
    p->ang = mrand.getRand()*6.28f;
    p->spin = 0.01f;
    p->rgba[0]=0.55f;
    p->rgba[1]=0.55f;
    p->rgba[2]=0.55f;
    p->rgba[3]=0.5f;
    p->fade=0.01f;
 
}//walldecal

*/



void  getLocalPos(gamex::xVec3f * pos, gamex::xQuat * ori, float scale,
                    float ax, float ay, float az, 
                    float * retx, float *rety, float *retz)
{
  if (retx == 0){ return;}

  float raw[16];   float rx, ry, rz;
  float invscale;

  ori->setMatrix(raw);
  raw[12] = pos->x;
  raw[13] = pos->y;
  raw[14] = pos->z;  

  raw[0] *= scale;    raw[1] *= scale;     raw[2] *=  scale;        
  raw[4] *= scale;    raw[5] *= scale;     raw[6] *=  scale;
  raw[8] *= scale;    raw[9] *= scale;     raw[10] *= scale;

  rx = ax - raw[12];  ry = ay - raw[13];  rz = az - raw[14];

  ax = raw[0] * rx + raw[1] * ry + raw[2] * rz;
  ay = raw[4] * rx + raw[5] * ry + raw[6] * rz;
  az = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  invscale = 1.0f / (scale*scale);  
  ax *= invscale;    ay *= invscale;    az *= invscale;

  *retx = ax;
  *rety = ay;
  *retz = az;

}//getlocal


//raycast through all actors
//todo -- need to check if you hit wall first

extern xMultiGrid mgrid;

extern xActor * getActLine(float ax, float ay, float az, 
      float bx, float by, float bz, float r, 
      int notId, int notOwner, int notTeam, int gotFlag, 
      xHitInfo * xh);



//movers use small radius in this one
//note -- noteam was never used and instead changed to bullteam
xActor * getActLineBull(float ax, float ay, float az, 
      float bx, float by, float bz, float r, 
      int notId, int notOwner, int bullTeam, int gotFlag, 
      xHitInfo * xh)
  {
 
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 
  xHitInfo temph;
  xActor * ret;
  float u;
  xMultiGrid * m; m = &mgrid;
  
  if (xh == 0) { return 0; } //todo warning

  x0 = ax < bx ? ax : bx;
  x1 = ax > bx ? ax : bx;
  z0 = az < bz ? az : bz;
  z1 = az > bz ? az : bz;
  y0 = ay < by ? ay : by;
  y1 = ay > by ? ay : by;
  
  x0 -= r; z0 -= r; y0 -= r;
  x1 += r; z1 += r; y1 += r;

  //add extra radius for the aabb check
  float d; d = 128.0f;
  x0 -= d; z0 -= d; y0 -= d;
  x1 += d; z1 += d; y1 += d;

  
  num = m->rectQuery(x0, z0, x1-x0, z1-z0);


  ret = 0; u = 999.0f;

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a->dead) { continue; }
      if (notId>0&&a->id == notId) { continue; }   
//      if (notOwner>0 && a->puppetId == notOwner) { continue; }
      if (notOwner>0 && a->ownerid == notOwner) { continue; }   
//      if (notTeam>0 && a->team == notTeam) { continue; }
      if (gotFlag !=0 && (a->flags & gotFlag)==0){continue;} //FR_SHOOTABLE
        if (a->cx + a->xrad < x0) { continue; }        if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
        temph.t = 999.0f;
 
        //hack for movers -- test with small radius first
        //todo seperate radius for mover and actor?
        if ((a->flags&FR_MOVER)>0)
        {
          if (a->lineTest(ax,ay,az, bx,by,bz, 2.0f, &temph) == false)
          {
           if (a->lineTest(ax,ay,az, bx,by,bz, r, &temph) == false)
           {continue;}
          }//endif3
        }
        else 
        { 
          //hack -- use half of radius if same team
          if (a->lineTest(ax,ay,az, bx,by,bz, a->team==bullTeam?r*0.5f:r, &temph) == false) {continue;} 
        }//endif3

        if (temph.t > u) { continue; }
         u = temph.t;
         ret = a;
         xh->t = temph.t;
         xh->mesh = temph.mesh;
         xh->hitPos = temph.hitPos;
         xh->lastNorm = temph.lastNorm;
                
  }}//nextki

  return ret;
}//actlinetestxz


void 
xBull::sndHit(int m)
{
 // playSound3Name("pop1", cx,cy,cz, 1.0f);
}//sndhit



bool xBull::onActHit(xActor * a, xHitInfo * xh)
{
  if (a==0){return false;}
  if (xh==0){return false;}

  //exploable -- not damaged by bullets
  if (a->hasFlag(FR_EXPLOABLE))
  { dmg = 0.0f; }

  //damage less if on same team
  if (a->team == team) { if ( a->group == group) { if(group>0){ dmg = 0.0f; } } else { dmg *= 0.5f; } } 
  //hack -- kicked glass shatter instantly
  if (specType == ST_KICK && a->matter == MATTER_GLASS)   { dmg = a->hp + 1.0f;  }
  if (specType == ST_PIPEHIT  && a->matter == MATTER_GLASS)
  { dmg *= 3.0f; decSkin = 24; skin = 24;  na = 32.0f; remFlag(FR_NODECAL); }

  //sndHit(a->matter);
     
  nx=0;ny=0;nz=0;
   matter = a->matter; 
   targid = a->id;
  
   a->targHit(ownerid, group);

   //todo -- do i need target info elsewhere ?
   if (a->hasFlag(FR_MOVER)) { partId = targid; }
 
  float ms; //ms = 3; ms = 1.0f; //todo -- parameter
  //ms = 5.0f;
  ms = punchx;
  //gotimp needs to be called before advhit
  a->gotImp(ori.getFrontX()*ms, ori.getFrontY()*ms+punchy, ori.getFrontZ()*ms );
  //a->advHit(dmg, ownerid, -1); //skeleton is hit with other params


  if (a->hasFlag(FR_MOVER)) 
  {
    moverHit = a->id; 
    if (a->hp >= 1000) { invHit = true; }
  }//endif

  {
    xSkel * xs; xs = a->getSkel();
    if (xs==0||cmd==3) 
    { if (dontGib && a->hp<dmg){dmg=a->hp+0.01f; if(dmg<0){dmg=0;} } 
     // if (dontGib == false && a->matter == MATTER_WOOD) { dmg *=0.33f; } //hack -- bullets do less damage to wood
      //a->advHit(dmg, ownerid, -1);    
      a->advHit(dmg, ownerid, xh->mesh);    
    }//endif
  }
 // if (a->id == playerId) { return false; } // hack

  //you can shoot yourself
  // if (a->id == playerId){ printf("%d -- hit actor %d \n", playerId, a->id); }

    cx += vx*xh->t;    cy += vy*xh->t;    cz += vz*xh->t;
   // printf("%d bullet hit t %0.2f \n",gt, xh->t);

    if ( a->hasFlag(FR_NODECAL) || this->hasFlag(FR_NODECAL) )
    { 
   
        partId = a->id;
  
        //matter = a->matter;
        //need to fill in normal data still 
        nx = xh->lastNorm.x;
        ny = xh->lastNorm.y;
        nz = xh->lastNorm.z;

        // printf("%d bullet pos nodecal %0.2f %0.2f %0.2f \n",gt,cx,cy,cz);
        // printf("%d bullet normal nodecal %0.2f %0.2f %0.2f \n",gt,mx,my,mz);

        matter = a->matter;

        //flags |= FR_NODECAl; // tell the bullet it hit a nodecal thing..?




        if (a->hp>9000){ kill(); return false;} 

          xSkel * xs; xBone * xb;
          xs = a->getSkel();
          if (xs!=0)
          { 
            xb = xs->getBone(xh->mesh); 
            if (xb !=0 && xb->matter>-1) { matter=xb->matter; }
           
          }//endif3

        float tmp; tmp = a->hp;
         a->advHit(dmg, ownerid, xh->mesh);   
         if (a->hp >= tmp) { invHit = true;  }

        kill();    
      return false; 
    }//endif

    if (cmd == 1) { if (a->getColob()==0){  kill(); return false; } } //rocket -- explode
    if (cmd == 3) { kill(); return false; } //laser -- no marks

    xSkel * xs; xBone * xb;
    
    
    na *= scale;  //decalsize * scale  (todo dont use ma for this)
    
    //obj anim 
    //xs !=0  mesh == 0 
    xs = a->getSkel();
    if (xs!=0 && a->getMesh()==0)
    {
      xb = xs->getBone(xh->mesh); 
      gamex::xVec3f ret;
      xb->getLocalPos(cx,cy,cz, &ret);
  
        matter = a->matter;
        if (xb->matter>-1) { matter=xb->matter; }

        xActor * b;
           b = new xObjDecal();
            b->ori = ori;
            b->cx = cx;
            b->cy = cy;
            b->cz = cz;
            b->mtag = xh->mesh;
            b->ownerid = a->id;
              b->gx = ret.x;
              b->gy = ret.y;
              b->gz = ret.z;
              b->nx = xh->hitPos.x;
              b->ny = xh->hitPos.y;
              b->nz = xh->hitPos.z;
              b->ang = mrand.getRand()*6.28f;
               if (decSkin == 21) { b->skin = 21;  b->na = na; } //hack for rocket
              else if (matter == MATTER_FLESH)
              { b->skin = 51; na*=2.0f; b->na = na + mrand.getRand2()*8; getBloodColor(a, b->rgba); }
              else if (matter == MATTER_ROBOT)
              { na*=1.5f; b->na = na; }
              //else if (decSkin!=24){b->skin=decSkin; b->ma=ma*0.7f;}
           addAct(b);
           decalList.addId(b->id);

           //get normal from objdecal ori
           nx = b->ori.getFrontX() * -1.0f;
           ny = b->ori.getFrontY() * -1.0f;
           nz = b->ori.getFrontZ() * -1.0f;

           if (this->hasFlag(FR_NODECAL)) { b->dead=true;}

         a->advHit(dmg, ownerid, xh->mesh);   
         kill();
        return false;
    }//endif
    
    
    
    
    
    
    //skeleton anim 
    xs = a->getSkel();
    if (xs!=0)
    { 
      xb = xs->getBone(xh->mesh); 
     // if (xb->wscale <= 0.0f) { return true; } 
      if (xb->wscale.x <=0.0f||xb->wscale.y <=0.0f||xb->wscale.z <=0.0f)  { return true; } 

      //cx = cx+vx*xh->t; cy = cy+vy*xh->t;cz = cz+vz*xh->t;
      gamex::xVec3f ret;
      xb->getLocalPos(cx,cy,cz, &ret);

        matter = a->matter;
        if (xb->matter>-1) { matter=xb->matter; }

        /*
        //sample on how to do meshes attached on contact
          xActor * w;
          w = new xHat();
           w->wstr = "spikebull";
           w->ownerid = a->id;
           w->mtag = xh->mesh;
           w->mpos = ret;
             w->mori = xb->wori;
             w->mori.invert();
             w->mori.mul(ori);
             w->specType = ST_SKELDECAL; //transfer to stiff
          addAct(w);
          */

        xActor * b;
         b = new xSkelDecal();
          b->ori = ori;
          b->cx = cx;
          b->cy = cy;
          b->cz = cz;
          b->mtag = xh->mesh;
          b->ownerid = a->id;
            b->gx = ret.x;
            b->gy = ret.y;
            b->gz = ret.z;
            b->nx = xh->hitPos.x;
            b->ny = xh->hitPos.y;
            b->nz = xh->hitPos.z;
             if (decSkin == 21) { b->skin = 21;  b->na = na; } //hack for rocket
            else if (matter == MATTER_FLESH)
           { b->skin = 51; na*=2.0f; b->na = na + mrand.getRand2()*8; getBloodColor(a,b->rgba); }
           else if (matter == MATTER_ROBOT)
            { na*=1.5f; b->na = na; }

            //b->ma *=0.5f;
            b->na *= 0.75f; //less is more .. but not that less

           // if (decSkin!=24){b->skin=decSkin; b->ma=ma*0.7f;}
             setDecalVal(b);
         addAct(b);
         //of course -- there was less decals on shotgunners
         //because shotguns made more wall decals
         //decalList.addId(b->id);
         skelDecalList.addId(b->id);

         b->vx =  a->cx;
         b->vy =  a->cy;
         b->vz =  a->cz;
 
         if (dontGib && a->hp<dmg){dmg=a->hp+0.01f;if(dmg<0){dmg=0.0f;}} 
         //a->advHit(dmg, ownerid, xb->id);
         a->advHit(dmg, ownerid, xh->mesh);

        dead = true; 
        

        //printf("%d bullet normal skeleton %0.2f %0.2f %0.2f \n",gt,mx,my,mz);


        wallHitFx();
      return  false;
    }//endif

    

    xColOb * ob;
    ob = a->getColob();

    //hack for animdoor
    if (a->getMesh()!=0) { ob = 0; }

    if (ob != 0)
    {

      if (decSkin>=0)
      {
        xActor * b;
        b = new xDecalMover();
         b->cx = cx;      b->cy = cy;      b->cz = cz;
         //b->vx = -vx;      b->vy = -vy;      b->vz = -vz;
         b->vx = xh->lastNorm.x;
         b->vy = xh->lastNorm.y;
         b->vz = xh->lastNorm.z;
        
         b->ori.lookAtXYZ(0,0,0, vx,vy,vz);
         b->ownerid = a->id;
          
         if (a->matter == MATTER_GLASS)
         { decSkin = 23;  b->targid = 1; b->drawPass=3; }
         else if (matter == MATTER_FLESH)
         { decSkin = 51; getBloodColor(a,b->rgba);  }

         //glass decals should be twosided
         //but lets overlook that for now
          b->skin = decSkin;
          b->xrad = na;

          setDecalVal(b);

        addAct(b);
        //stickyList.addId(b->id);
        decalList.addId(b->id);
      }//endif

      //mover got destroyed -- dont parent explosion or other fx
      if (a->hp <= 0.0f) { partId = -1; }

      nx = xh->lastNorm.x;
      ny = xh->lastNorm.y;
      nz = xh->lastNorm.z;
        //printf("%d bullet normal colob %0.2f %0.2f %0.2f \n",gt,mx,my,mz);
      moverHit = a->id;
      //if (cmd == 1) { kill(); return false; }
      dead = true;
      //onWallHit();

      matter = a->matter;
      wallHitFx();
      kill();
      return false;
    }//endif

    //no skeleton -- only mesh 
    if (ob == 0 && skin > 0)
    {
      xActor * b;
        b = new xSticky();
         b->ownerid = a->id;
          //ob->getLocalPos(cx,cy,cz, &pos);
         b->gx = cx - a->cx;
         b->gy = cy - a->cy;
         b->gz = cz - a->cz;
         b->scale = a->scale;
         if (a->hasFlag(FR_VERTANIM))
         { b->flags |= FR_VERTANIM; }
         b->ang = mrand.getRand() * 6.28f;
         b->ori.lookAtXYZ(0,0,0, vx,vy,vz);
         //if (decSkin!=24){b->skin=decSkin; b->ma = ma*0.7f;}
           if (decSkin == 21) { b->skin = 21;  b->na = na; } //hack for rocket
          else if (a->matter == MATTER_FLESH)
          { b->skin = 51; na*=2.0f; b->na = na + mrand.getRand2()*8; getBloodColor(a,b->rgba); }
          getLocalPos(&a->pos, &a->ori, 1.0f, cx,cy,cz, &b->gx, &b->gy, &b->gz);
          setDecalVal(b);

        addAct(b);
        stickyList.addId(b->id);

        // printf("%d bullet normal sticky %0.2f %0.2f %0.2f \n",gt,mx,my,mz);

        nx=0;ny=0;nz=0;
        matter = a->matter;
        wallHitFx();
    }//endif

  //  a->gotHit(dmg);
   
    //dead = true; 
    kill();
   return  false;
}//onhit


//just put found actors in a list 
//and do an actline test for possible blockers


void explodeCheck(float ax, float ay, float az, float r, float pow, float dmg, int ownerid, int team)
{

  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 
  xMultiGrid * m; float d; float t;
  float nx,ny,nz;
  m = &mgrid;

  d = getMag3(camPos.x-ax, camPos.y-ay,camPos.z-az) ;

  if (d < 1024.0f)
  { quakeTime += 55; quakePow = 1.0f; }
  else if (d < 2048.0f)
  { quakeTime += 25; quakePow = 0.5f; }
  else if (d < 4096.0f)
  { quakeTime += 11; quakePow = 0.25f; }

  quakeTime *= 0.5f;



  int exploflag;
  exploflag = FR_SHOOTABLE | FR_EXPLOABLE;

  if (r <=0 ){ return; }

  x0 = ax - r;  x1 = ax + r; 
  z0 = az - r;  z1 = az + r;
  y0 = ay - r;  y1 = ay + r;
  num = m->rectQuery(x0, z0, r+r, r+r);

 // if (bDebug)
 // { a = new xExploHelper(); a->cx=ax;a->cy=ay;a->cz=az;a->xrad=r; addAct(a); }


  #define MAX_EXPLOHIT 64
  xActor * vecHit[MAX_EXPLOHIT];
  int numHit = 0;


  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
        if (a->dead) { continue; }
        if ((a->flags & exploflag)==0) { continue; }
        if ((a->flags & FR_NOEXPLO) > 0) { continue; }
        if (a->cx + a->xrad < x0) { continue; }        if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 

        nx = a->cx-ax;  ny = a->cy-ay;  nz = a->cz-az;
        d = getMag3(nx,ny,nz);
        if (d > r) { continue; }

        //need a better check to see if explosion went through wall
        //for now only check for player (and shield it from explosions)
       // if (a->id == playerId)
        //todo -- need to check hardglass for raycast
        { if (rayCast(ax,ay,az, a->cx,a->cy,a->cz) == false) { continue; } }
  
         vecHit[numHit] = a;
         numHit += 1;
         if (numHit >= MAX_EXPLOHIT) { i=num+1; break; }

  }}//nextki


  xActor * b;
  for (i=0;i<numHit;i+=1)
  {
    a = vecHit[i];

    if (a->hasFlag(FR_MOVER) == false)
    {
      /*
      xActor * getActLine(float ax, float ay, float az, 
      float bx, float by, float bz, float r, 
      int notId, int notOwner, int notTeam, int gotFlag, 
      xHitInfo * xh)
      */
       b = getActLine(ax,ay,az, a->cx,a->cy,a->cz, 2.0f, -1, -1, -1, FR_MOVER, 0);
      //if (b!= 0) { printf("%d mover in way %d \n",gt, a->id); continue; }
       if (b!=0) { continue; }
    }//endif

      nx = a->cx-ax;  ny = a->cy-ay;  nz = a->cz-az;
      d = getMag3(nx,ny,nz);

      if (d<0.1) { d = 0.1; }
         nx/=d; ny/=d; nz/=d;
         
         //be more strict with distance
         //t = 1.0f - ( d / r);         
         if (d > (r*0.5f)) { t = 0.5f; }
         else {  t = 1.0f; }

         if (t > 1) {t  = 1; }
         

         d = dmg * t;
 

         if (t < 0.25) { t = 0.25; }
         t *= 5.0f;
         nx*=t*pow; ny*=t*pow; nz*=t*pow;
         ny+=2;

         //hack -- player should hurt less from  own explosions
         //and hurt more from barrel
         //and dont get hurt more than 50hp per own explosion
           //if (a->id == playerId && team == 13) {  d *= 2.0f; }
           if (ownerid == a->id) { d *= 0.50f; if(d>50.0f){d=50.0f;}  }
           if (ownerid == a->id && a->id == playerId )
           { if ((a->hp-d) < 10.0f) d = 0.0f; }

         //if (team == a->team) { d *= 0.5f; }
         a->gotImp(nx,ny,nz);
         a->advHit(d, ownerid, -1);
  
  }//nexti


}//explocheck




void 
xBull::onSplash(float ax, float ay, float az)
{
  waterFx(ax,ay,az);
}//onsplash

void 
xBull::onPush(float ax, float ay, float az)
{
//important: set pos for this to work
//movers use pos instead of cx cy cz
//.. in fact this func should set pos as well?
  cx = ax; cy = ay; cz = az;
}//onpush

void 
xBull::onYawPush(float yp)
{
 

 //.. rotate vx vy vz?
  //there must be a simpler one
  //after all its only yaw rotation
  /*
  gamex::xQuat q;
  q.lookAtXYZ(0,0,0, vx,vy,vz);
  float d;
  d = getMag3(vx,vy,vz);
  q.rotYaw(-yp);
  vx = q.getFrontX() * d; 
  vy = q.getFrontY() * d; 
  vz = q.getFrontZ() * d; 
  */

  float nx, nz; float rx, rz;
    nx = cosf(yp); nz = sinf(yp);
    rx = vx * nx + vz * -nz;
    rz = vx * nz + vz * nx;
    vx = rx;
    vz = rz;

  //ori is seperate for bullets 
  //some us it for speed some not
 // ori.rotYaw(-yp);
  gamex::xQuat q;
  q.rotYaw(-yp);
  ori.premul(q);
  ori.normalise();
}//onyawpush


extern xColOb wob;

void 
xBull::update(void)
{
  xHitInfo  xh;
  xActor * a;



  int i;
  for (i=0;i<wait;i+=1)
  {

    //its buggy with multiple water tops 
     //todo -- check for special waterplanes to test against only
     //get watertopheight?

    
    //left to the sky
    if (inWater == -10) {  cx+=vx; cy+=vy; cz+=vz; continue; }


//    a = getActLineBull(cx,cy,cz, cx+vx,cy+vy,cz+vz, crad, ownerid, ownerid, -1, FR_SHOOTABLE, &xh);
    a = getActLineBull(cx,cy,cz, cx+vx,cy+vy,cz+vz, crad, ownerid, ownerid, team, FR_SHOOTABLE, &xh);
    //what notowner was used for??
      //its for the attached armor actors 

    gamex::xVec3f v0,v1;
     v0.setValue(cx,cy,cz);
     v1.setValue(cx+vx,cy+vy,cz+vz);
      //wob.lineTest(&v0,&v1, 2.0f, true, -1, false);
      wob.lineTest(&v0,&v1, 2.0f, true, SF_NOBUL, false);

      
         inWater = (isWaterAt(cx,cy,cz)|| isWaterAt(cx+vx,cy+vy,cz+vz)) ? 1 : 0;
     
        if ( inWater == 1  || wob.bHit)
        { 
            float t;
            t = getWaterLineTest(cx,cy,cz, cx+vx,cy+vy,cz+vz);

            //hit mover before water
            if (a !=0 && xh.t < t) { t = 999.0f ; } 

             //hit water -- hit floor before water?
             if (t>=0.0f && t <=1.0f)
             {
               if (wob.bHit && t > wob.t) 
               { 
                 t = wob.t;
                 inWater = isWaterAt(cx+vx*t,cy+vy*t,cz+vz*t)? 1 : 0;
                 t = 999.0f; 
               }
             }//endif5

            if (t>=0.0f && t <=1.0f)
            { onSplash(cx+vx*t,cy+vy*t,cz+vz*t);}
        }//endif3

    //check if hit actor and if hit before hit level
    if (a != 0)
    {
      if (wob.bHit==false || wob.t > xh.t)
      { matter = 0; onActHit(a, &xh); dead=true; return;  }
    }//endif


    //hit level (world, map)
      if (wob.bHit)
      {
        //printf("%d %d last spec %d \n",gt,id, wob.lastSpec);
       matter = MATTER_WORLD; 

       //special wall hit  
       if ( (wob.lastSpec & SF_REMBULL) > 0) { dead=true; return; }
       else if ( (wob.lastSpec & SF_SKYBULL) > 0) { if (hp>30){hp=30;} inWater=-10; return; } //went off into infinity
       
       //hit a transparent surface -- handled as invincible wall
       if ((wob.lastSpec & SF_GLASS) > 0) { invHit = true; }

       if ((wob.lastSpec & SF_LAVA) > 0) { matter = MATTER_LAVA; }

      //  if ( (wob.lastSpec & SF_SKYBULL) > 0) { dead=true; return; } //need to set to ignore collision for this
      
      //printf("%d %d \n", id ,gt);
       float t;
        t = wob.t;
         cx += vx * t;
         cy += vy * t;
         cz += vz * t;
         cx = wob.colPos.x;
         cy = wob.colPos.y;
         cz = wob.colPos.z;
         nx = wob.lastNorm.x;
         ny = wob.lastNorm.y;
         nz = wob.lastNorm.z;


         //todo -- read matter from tri? or world?
   
        //printf("%d bull hit %d  %0.2f \n",gt,  id, t);
         onWallHit();
          dead = true;
        return;
      }//endif


    if (dead){return;}



  


    cx+=vx; cy+=vy; cz+=vz;
  }//nexti
  
  pos.setValue(cx,cy,cz);

  hp -= 1; if (hp<=0){ onMaxDist(); dead=true; return;}

}//update



void 
xBull::render(void)
{

  /*
  if (isVisible(cx,cy,cz, xrad)==false) { return; }

  setSkin(0); glColor4f(1,1,1, 0.5f);
  if (mesh != 0) {  drawMesh(mesh, cx,cy,cz, &ori, 1.0f, 0);  return; }

  drawLine5(cx,cy,cz,cx+vx*wait,cy+vy*wait,cz+vz*wait,0.5f);
*/
}//render


void
xBull::setDecalVal(xActor * a)
{
  if (matter == MATTER_FLESH) { return; }

  a->skin = decSkin;
  a->xrad = na * scale; // mrand.getRand()*5.0f;
  a->ang = mrand.getRand()*6.28f;
  a->rgba[3]=0.75f;
}//setdecalval

void
xBull::onWallHit(void)
{

  wallHitFx(); sndHit(0);
 
// return; 
 
  if (this->hasFlag(FR_NODECAL)){ return; }
  

  if (decSkin >= 0)
  {
    xActor * a;
    a = new xDecal();
      a->cx = cx; a->cy = cy; a->cz = cz;
    //  a->vx = -vx; a->vy = -vy; a->vz = -vz; // i prefer this one actually
      a->vx = nx; a->vy = ny; a->vz= nz;
    //  a->xrad = ma * scale;
     // a->xrad = 200;
      //a->xrad = 64.0f;
      

      //this sets the size and whatever
      setDecalVal(a);

    addAct(a);
    decalList.addId(a->id);
  }//endif


  //if (cmd == 1) { kill(); return; } //rocket -- explode
 

}//onwallhit













void 
xBull::onKilled(void)
{
  xPart * p; int i;



}//onkilled




extern xRand fxrand;

void
xBull::wallHitFx(void)
{


}//wallfx





