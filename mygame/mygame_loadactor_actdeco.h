

#pragma once





void loadActor_ActDeco(xZone * xz)
{
  xActor * a;

  
    a = 0;
   if (xz->type.find("door")!=-1)   {  a = new xAnimDoor(); }

   if (xz->type == "standtorch")   {  a = new xStandTorch(); }

   if (xz->type == "pot")   {  a = new xPot(); }

   if (xz->type == "seccam") { a = new xSecCam(); }

   if (xz->type == "switch") {  a = new xSwitch(); }
   if (xz->type == "button") {  a = new xSwitch(); }
   if (xz->type == "exitswitch") {  a = new xExitSwitch(); }

   if (xz->type == "redkey")
   {  a = new xKeyCard(); xz->rgb.setValue(1, 0, 0); a->specType = ST_REDKEY; }


   if (a == 0) { a = new xActDeco(); }
      setActPos(a, xz);  
       a->wname = xz->type;
        a->rgba[0] = xz->rgb.x;
        a->rgba[1] = xz->rgb.y;
        a->rgba[2] = xz->rgb.z;
   addAct(a);
   addLink(a->id, xz->linkName);
   //setActName(xz->name, a->id); 
   return;


}//loadactor