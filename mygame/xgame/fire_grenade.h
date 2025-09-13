

#pragma once


void fireGrenade(xActor * m)
{

  float ms;  xActor * a;
  int i, k;
  gamex::xVec3f apos;
  gamex::xQuat aori;

  apos = m->pos;
  aori = m->ori;
  apos = m->getFirePos();

  m->reload=gt+38;
        ms = 32.0f;

   //wItem.ammoRocket -= 1;
  //playSoundName("rocket", 0.25f);

    a = new xGrenade();
         //apos.y -= 5.0f;
        //m->reload=gt+30;
        a->remFlag(FR_SHOOTABLE); //dont let player rockets be shoot on accident

        a->cmd = 13; //explode on contact

       a->cx = apos.x;       
       a->cy = apos.y;       
       a->cz = apos.z;
       a->vx = aori.getFrontX()*ms;
       a->vy = aori.getFrontY()*ms;
       a->vz = aori.getFrontZ()*ms;
       a->team = m->team;
        a->ori = aori;
        a->ownerid = m->id;
      addAct(a);
//        justFired(m, a);

        float us; float fs;
         us = -24; ms = 4; 
         ms = 10;
         fs = 0.0f;
         a->nx += aori.getUpX() * us; 
         a->ny += aori.getUpY() * us; 
         a->nz += aori.getUpZ() * us; 
         a->nx += aori.getSideX() * ms; 
         a->ny += aori.getSideY() * ms; 
         a->nz += aori.getSideZ() * ms; 
         a->nx += aori.getFrontX() * fs; 
         a->ny += aori.getFrontY() * fs; 
         a->nz += aori.getFrontZ() * fs; 



       xActor * b; 
          b = new xLight();
              b->ownerid = a->id;
           //   b->rgba[0] = 0.3f;
          //    b->rgba[1] = 0.3f;
           //   b->rgba[2] = 0.9f;
//              if (curGun==rocketgunId)
              { b->rgba[0] = 0.9f; b->rgba[1] = 0.23f; b->rgba[2] = 0.23f;}
              b->xrad=128;
            addAct(b);

  /*
         b = new xTrail();
          b->ownerid = a->id;
          b->ori = aori;
         addAct(b);
        */ 
     for (k=0;k<2;k+=1)
      {
         a->update();
       //  b->update(); //trail
 
      }//nextk

}//firerocket


