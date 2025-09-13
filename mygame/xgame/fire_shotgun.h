

#pragma once

void fireShotgun(xActor * m)
{

  float ms;  xActor * a;
  int i, k;
  gamex::xVec3f apos;
  gamex::xQuat aori;

  apos = m->pos;
  aori = m->ori;
  apos = m->getFirePos();


//  hudSmoke = 20;

//      wItem.ammoShell -= 1;
      playSoundName("pump_fire",0.8f);
      gamex::xVec3f kpos;
      gamex::xQuat kori;
        m->reload = gt + 30; //+ 59 + 9 + 6;
        selWait = 59 + 9;

 
 
      for (i=0;i<8;i+=1)
      {
        kpos = apos;
        kori = aori;
        kori.rotYaw(mrand.getRand2()*0.1f);
        kori.rotPitch(mrand.getRand2()*0.03f);
       // ms=512;
        ms = 400 + mrand.getRand() * 312;
         a = new xFastBull();
           
           a->dmg= 10;
           //add punch to hit actor
           //a->punchx=3.0f;  a->punchy=1.0f;
           //a->punchx=1.5f;  a->punchy=0.35f;
           a->punchx=2.5f;  a->punchy=0.85f;

           a->cx = kpos.x;       
           a->cy = kpos.y;       
           a->cz = kpos.z;
           a->vx = kori.getFrontX()*ms;
           a->vy = kori.getFrontY()*ms;
           a->vz = kori.getFrontZ()*ms;
           a->team = m->team;
            a->ori = aori;
           a->ownerid = m->id;
           a->visible = true;
  
           float us;
           us = - 32.0f;
           ms = 32.0f;           
               a->nx += aori.getUpX() * us; 
               a->ny += aori.getUpY() * us; 
               a->nz += aori.getUpZ() * us; 
               a->nx += aori.getSideX() * ms; 
               a->ny += aori.getSideY() * ms; 
               a->nz += aori.getSideZ() * ms; 

        addAct(a);
//        justFired(m, a);

         for (k=0;k<2;k+=1)
         { a->update(); if (a->dead){ break; }}
      }//nexti
    

    //position is hacked into shell
//    a = new xShell();
 //   addAct(a);


}//fireshotgun

