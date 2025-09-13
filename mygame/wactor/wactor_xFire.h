

#pragma once




class xFire : public xActor
{
public:
  xFire(void);
  void update(void);
  void think(void);
};//xFire

REG_ACT_FOR_LOAD(xFire)


xFire::xFire(void)
{
  
  hp = 350.0f;
  
  dmg = 1.0f;
  
}//ctor 


void
xFire::think(void)
{
  xActor * a;
  a = getAct(ownerid);
  if (a == 0) {return; }
  
  //printf("burning act %d %d %0.2f \n",gt, a->id, a->hp);
  float ms;
  ms = 0.08f;
  if (a->hp > 160.0f) { ms = 0.0f; }

  a->rgba[0] -= ms;
  a->rgba[1] -= ms;
  a->rgba[2] -= ms;

  if (a->rgba[0] <= 0.1f) { a->rgba[0] = 0.1f; }
  if (a->rgba[1] <= 0.1f) { a->rgba[1] = 0.1f; }
  if (a->rgba[2] <= 0.1f) { a->rgba[2] = 0.1f; }

  if (isWaterAt(a->cx,a->cy,a->cz))
  {
    a->onFireId = 0;
    dead = true;
  }

}//think


void
xFire::update(void)
{
  xActor * a;
   a = getAct(ownerid);
  if (a == 0) { dead = true; return; }
  

  hp -= 1.0f;
  if (hp <= 0.0f) {dead=true;return;}

  a->hp -= dmg;

  if (a->hp <= 0.0f)
  { a->kill(); return; }

  /*
  xChunk * xc;
   xc = addGlobChunkExplo(pos.x,pos.y,pos.z);
   xc->size=64.0f;
   xc->vel.y = 1.0f;
  //printf("%d make fire %d \n",gt,id); //debug
   */

  if (hp<100.0f && (id+gt)%3 != 0){return;}
  pos = a->getRandVert();

  if (isVisible(pos.x,pos.y,pos.z, 256.0f)==false){return;}

  xChunk * xc;

  xc = addGlobChunkFire(pos.x,pos.y,pos.z);
  xc->size = 32.0f + fxrand.getRand() * 64.0f;
  xc->vel.y = 1.0f + fxrand.getRand()*3.0f;
  xc->pos.x += fxrand.getRand2() * 32.0f;
  xc->pos.z += fxrand.getRand2() * 32.0f;
  xc->grow = -1.0f;


/*
  xc = addGlobChunkExplo(pos.x,pos.y,pos.z);
    xc->size = 32.0f + fxrand.getRand() * 32.0f;
    xc->vel.y = 1.0f + fxrand.getRand()*1.0f;
    xc->pos.x += fxrand.getRand2() * 32.0f;
    xc->pos.z += fxrand.getRand2() * 32.0f;
    xc->alpha = 0.5f;
*/

}//update 


void moveFireToAct(int fireid, int owner)
{
  xActor * a; xActor * b;
  a = getAct(fireid);
  if (a==0){return;}
  a->ownerid = owner;

  b = getAct(owner);
  if (b==0){return;}
  b->onFireId = fireid;

  //dont kill stiff from fire
  if (b->specType == ST_STIFF || b->specType == ST_BODY)
  { a->dmg = 0.0f;  }

}//movefire

void setOnFire(xActor * m, float d)
{
  if (m == 0) { return; }

  if (m->onFireId < 0) { return; }

  if (isWaterAt(m->cx,m->cy,m->cz)) { return; }

  xActor * a;
  a = getAct(m->onFireId);
  if (a == 0)
  {
    a = new xFire();
     a->ownerid = m->id;
    addAct(a);

    m->onFireId = a->id;
  }//endif


  if (m->specType == ST_STIFF || m->specType == ST_BODY)
  {    
    a->dmg = 0.0f;
  }


  if (a->hp < d)
  { a->hp = d; }

}//setonfire

