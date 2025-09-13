

#pragma once

#include "../actor/xActLib.h"


#include "xDecalList.h"

 //set max in ctor?
 xDecalList::xDecalList(int i)
 {
   maxId = i;
   if (maxId > HARD_MAXDECAL) { maxId = HARD_MAXDECAL; }
   it = 0;
 }//ctor 
   
 void 
 xDecalList::reset(void)
 {
   it = 0;
   int i; 
   for (i=0;i<HARD_MAXDECAL;i+=1) { vecId[i] = 0; }
 }//reset

 /*
 void 
 xDecalList::setSave(xSaveInfo * xs)
 {
  //xs->setVecInt("vecMiniDec", vecMiniDec, MINIDECAL);
   xs->setInt("maxId", maxId); 
   xs->setInt("it", it); 
   if (maxId > HARD_MAXDECAL) { maxId = HARD_MAXDECAL; }
   xs->setVecInt("vecId", vecId, maxId);

 }//setsave
 */


void  
xDecalList::incIt(int i)
{
  it += i;
  if (it>=maxId){it=0;}
  if (it < 0) { it = 0; }

}//incit


 void 
 xDecalList::addId(int id)
 {
  it +=1; if (it >= maxId) { it = 0; }
  int i; xActor * a;
  i = vecId[it]; 
  vecId[it] = id;  

  //indicate to decal to fade out 
  a = getAct(i);
  if (a != 0) 
  { a->gotHit(0.0f); a->gotUsed(-1); }

 }//addid 
 
 
 