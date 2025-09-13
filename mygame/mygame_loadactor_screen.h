

#pragma once

#include "spr\xScreenPage.h"

#include "xactor\screen_xKeyPad.h"
#include "xactor\screen_xLiftUd.h"
#include "xactor\screen_xVendor.h"
#include "xactor\screen_xScrButton.h"
#include "xactor\screen_xScrLarge.h"
#include "xactor\screen_xScrCustom.h"
#include "xactor\screen_dump.h"

inline static void setScreenPos(xActor * a, xZone * xz)
{
   // a->wstr = xz->linkName;
    a->wname = xz->name;
    a->wtag = xz->wtag;
    a->cx = xz->pos.x;
    a->cy = xz->pos.y;
    a->cz = xz->pos.z;
    a->ori = xz->ori;

    //screen size hacked into these values
    a->gx = xz->min.x;
    a->gy = xz->min.y;
    if (xz->extra == "plane")
    { 
      a->gz = 100.0f; 
      a->ori.rotPitch(-1.57f);
    }//endif

}//setscreenpos


void loadActor_Screen(xZone * xz)
{
  xActor * a;




//  if (xz->type == "liftud")  {    a = new xLiftUd(); setScreenPos(a, xz); addAct(a); return; }
  if (xz->type == "keypad")  {    a = new xKeyPad(); setScreenPos(a, xz); addAct(a); addLink(a->id, xz->linkName); return; }
  if (xz->type == "vendor")  {    a = new xVendor(); setScreenPos(a, xz); addAct(a); addLink(a->id, xz->linkName); return; }
  //if (xz->type == "button")  {    a = new xScrButton(); setScreenPos(a, xz); addAct(a); return; }
  if (xz->type == "screenlarge")  {    a = new xScrLarge(); setScreenPos(a, xz); addAct(a); setActName(xz->name, a->id); addLink(a->id, xz->linkName); return; }

  if (xz->type == "testscreen")  {    a = new xTestScreen(); setScreenPos(a, xz); addAct(a);  addLink(a->id, xz->linkName);return; }

  xScrCustom * sc;
  if (xz->type == "liftud")
  { sc = new xScrCustom(); sc->pageName = "liftud"; setScreenPos(sc, xz); addAct(sc); addLink(sc->id, xz->linkName); return; }
  if (xz->type == "liftcall")
  { sc = new xScrCustom(); sc->pageName = "liftcall"; setScreenPos(sc, xz); addAct(sc);  addLink(sc->id, xz->linkName); return; }


  printf("\n screen type not defined: [%s][%s] \n", xz->spec.c_str(), xz->type.c_str());

 // a = new xScreenAct(); setScreenPos(a, xz); addAct(a); return;
 
  //a = new xVendor(); setScreenPos(a, xz); addAct(a); return;
 // a = new xTestScreen();  setScreenPos(a, xz); addAct(a); return;

  a = new xScrCustom();  setScreenPos(a, xz); addAct(a); addLink(a->id, xz->linkName); return;


      
}//loadactor_screen