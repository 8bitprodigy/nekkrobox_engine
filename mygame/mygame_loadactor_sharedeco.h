

#pragma once





void loadActor_ShareDeco(xZone * xz)
{
  xActor * a;

  
   a = 0;
   if (xz->type == "crate")
   { a = new xShareCrate(); }


   if (a == 0) {  a = new xShareDeco(); }
      setActPos(a, xz);  
       a->wname = xz->type;
       a->skin = getSurfSkin(xz->type+"_skin");  
        a->rgba[0] = xz->rgb.x;
        a->rgba[1] = xz->rgb.y;
        a->rgba[2] = xz->rgb.z;
   addAct(a);
   addLink(a->id, xz->linkName);
   setActName(xz->name, a->id); 

   //todo -- commondeco to be based on glued
/*
    a = new xCommonDeco();
     setActPos(a, xz);  
      a->wstr = xz->type;
     addAct(a); 
     setActName(xz->name, a->id); 
*/
   return;


}//loadactor