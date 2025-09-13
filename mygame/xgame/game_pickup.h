

#pragma once


//todo -- redkey to be part of xgame dir only 


extern void selectGunWithAnim(int i);

extern int playerId;
extern int useWait;
extern bool hasRedKey;
extern int ammoTime;
extern int armorTime;
extern int hpTime;

void handGameItem(xActor * a)
{
  if (a==0){return;}

  xActor * pa;
  pa = getAct(playerId);
  if (pa == 0) { return; }

  //todo -- different pickup fx 
  //when picked by hand

  printf("%d %d pickup [%s] \n",gt, a->id, a->wstr.c_str());

  if (a->wstr == "redkey")      { hasRedKey = true;   a->gotUsed(pa->id); return; }
  if (a->wstr == "item_hp")     { pa->hp += 20;       a->gotUsed(pa->id);  return; }
  if (a->wstr == "item_armor")  { pa->armor += 5;     a->gotUsed(pa->id);  return; }

  if (a->wstr == "phone")      { a->gotUsed(pa->id); return; }

  if (a->wstr == "bottle")     { pa->hp += 20;     hpTime = 20;   a->gotUsed(pa->id);  return; }

  if (a->wstr == "bulletbox")    { revAmmo+=25; ammoTime = 20; a->gotUsed(pa->id); return; }
  if (a->wstr == "outofbulletbox")    { revAmmo+=25; ammoTime = 20; a->gotUsed(pa->id); return; }

  if (a->wstr == "item_vest") 
  { 
    if (pa->armor<100) { pa->armor = 100;  a->gotUsed(pa->id);  return; }
    else { return; }
  }
  
  


  /*
  //man this is getting convoluted
  if (a->matter == MATTER_PORTAL)
  { a->kill(); return; }
  */ 
  //update -- now its in actor_Warp.h
  /*
  if (useWait > 0)
  { itemFx(a->cx, a->cy, a->cz);  }
  else
  { itemFx(a->cx, a->cy+48, a->cz); }
*/

  
    


  printf("WARNING unknown pickup: [%s] \n", a->wstr.c_str() );



}//handitem 






