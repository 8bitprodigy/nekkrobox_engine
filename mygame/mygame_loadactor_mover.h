

#pragma once




inline static void setPathMoverDefault(xMover * a, xZone * xz)
{
  //mover gets model from wname 
  //use wstr for something else 
   // a->wstr = xz->name;
    a->wname = xz->name;
    a->wtag = xz->wtag;
    a->dtag = xz->dtag;

    a->value = xz->value;

   a->cx = xz->pos.x;
   a->cy = xz->pos.y;
   a->cz = xz->pos.z;
   a->ori = xz->ori;
   a->skin = getSurfSkin(xz->skinName);  
   a->nz = xz->speed; //still used by older movers

   a->speed = xz->speed;

   if (xz->hp > 0.0f) { a->hp = xz->hp; }
   if (xz->armor > 0.0f) { a->armor = xz->armor; } 

   if (xz->extra.find("norot")!=-1)
   { a->flags |= FR_NOROTINHERIT; }

   if (xz->extra.find("crush")!=-1)
   {
     a->flags |= FR_CRUSHER; 
     a->dmg = 50.0f;
     if (xz->extra.find("soft")!=-1)
     { a->flags |= FR_SOFTCRUSHER; a->dmg = 5.0f; }
   } //endif
   if (xz->extra.find("gib")!=-1)
   {  a->flags |= FR_CRUSHER;  a->remFlag(FR_SOFTCRUSHER); a->dmg = 9999.0f; }

   if (xz->extra.find("noblock")!=-1)
   { a->remFlag(FR_BLOCKVIEW); }

   /*
   if (xz->extra.find("rail")!=-1)  
   {
     //printf("xz rail flag [%s] \n", (xz->name.c_str()) );
     a->specFlag |= SF_RAIL; 
   }
   */
             
   if (xz->extra.find("door")!=-1)
    { a->flags |= FR_BLOCKAIM; }

   if (xz->extra.find("light") != -1)
   { a->bDrawLight = true; }

   if (xz->extra.find("vert") != -1)
   { a->bDrawVertColor = true; }

   if (xz->matter.find("grate")!=-1)  { a->matter = MATTER_GRATE; }
   else if (xz->matter.find("rock")!=-1)  { a->matter = MATTER_ROCK; }
   else if (xz->matter.find("glass")!=-1) { a->matter = MATTER_GLASS; }
   else if (xz->matter.find("wood")!=-1)  { a->matter = MATTER_WOOD; }

   if (xz->extra.find("exfin")!=-1) { a->bExploFinish = true; }

      if (xz->extra.find("notravel")!=-1) { a->flags |= FR_NOTRAVEL;  }

  if (xz->skinName == "notfound")
  { a->bDrawVertColor = true; } 

}//setactpos


void addMover(xActor * a, xZone * xz)
{
  addAct(a);
  addLink(a->id, xz->linkName);
  setActName(xz->name, a->id);
}//addmover



void loadActor_Mover(xZone * xz)
{
//  xActor * a;
  xMover * a;
    
  
//have a mapskin called none.png to avoid white movers
if (xz->skinName == "none") { xz->skinName = "notfound"; }






  if (xz->type == "screendeco")
  {
      a = new xScreenDeco(); //sub of xmover
        a->wstr = xz->name;
        a->wname = xz->name;
        a->wtag = xz->wtag;
        a->cx = xz->pos.x;
        a->cy = xz->pos.y;
        a->cz = xz->pos.z;
        a->ori = xz->ori;
       // a->skin = WATERSKIN; // getSurfSkin(xz->skinName);   
        //a->hp = 5000;
        a->hp = 50.0f;
        a->flags |= FR_BLOCKVIEW;
      addAct(a);
      return;
  }//endif



//  if (xz->spec == "deco")

        //use own class instead?
       if (xz->type == "decal")
        {
          xActor * a;
          a = new xDecal();
            a->cmd = 1;
            a->wstr = xz->name; //mesh name
            a->cx = xz->pos.x;
            a->cy = xz->pos.y;
            a->cz = xz->pos.z;
            a->ori = xz->ori;
            a->skin = getSurfSkin(xz->skinName);   
             a->wname = xz->skinName;

          addAct(a);    
          return;
        }//endif


       if (xz->type == "crumble")  { a = new xCrumble();   setPathMoverDefault(a, xz);  a->hp= xz->hp;  addMover(a, xz);  return; }
   
       if (xz->type == "crate")
        {
            a = new xCrate();
             setPathMoverDefault(a, xz);
           addMover(a, xz);
          return;
        }//endif



      if (xz->type == "glass" || xz->type == "hardglass")
          {
            a = new xGlass();
 
            setPathMoverDefault(a, xz);

            //transparency
              a->rgba[3] = xz->alpha;

   
                if (xz->type == "hardglass")
                { 
                  a->hp = 9000; 
                  a->armor = 9000;
                  a->flags |= FR_NODECAL;   
                  a->flags |= FR_BLOCKVIEW;
                }//endif3

                if (xz->extra == "vent")
                {
                  a->matter = MATTER_VENT;
                  a->rgba[3] = 1.0f;
                }//vent

                //todo -- glass to change texture on broken
                //or add a broken texture on top
                //update: use a decent broken texture
            addMover(a, xz);
            return;
          }//endif
    

//todo -- use setpathmoverdefault for all deco

    if (xz->type == "deco") { xz->spec = "deco";  }
    else if (xz->type == "decowood") { xz->spec = "deco";  }
    else if (xz->type == "plank") { xz->spec = "deco";  }

//todo -- most of this could be thrown out
//but now kept for reference 

//bugs: doesnt seem read hp from attributes
//.. also matter is not exported

     if (xz->spec == "deco")
     {
      xMover * a;

       printf("\n default deco used for: [%s][%s] \n", xz->spec.c_str(), xz->type.c_str());
      
       //todo -- only need mover for linked stuff
       //or more like -- something like non animated movers to sleep and stay put 

        //a = new xDeco();
        //a = new xMover();
        a = new xDeco(); //sub of xmover
          setPathMoverDefault(a, xz);
          a->wstr = xz->name;

          a->flags |= FR_BLOCKVIEW;
        
          if (xz->type == "deco")
          {
             a->matter = MATTER_ROCK;
             a->hp = 80.0f;
             a->armor = 0;
          }
          else if (xz->type == "decowood")
          {
             a->matter = MATTER_WOOD;
             a->hp = 80.0f;
             a->armor = 0;
          }
          else  if (xz->type == "plank" || xz->type=="chair" || xz->type=="table" )
          {
            a->rgba[0] = 0.5f;
            if (xz->type == "plank") {   a->hp = 30.0f; }
            a->hp = 100.0f;
            a->matter = MATTER_WOOD;
            //a->flags &= ~FR_BLOCKVIEW;
          }
          else if (xz->type == "hidden")
          {
            a->visible = false;
            a->flags |= FR_NODECAL;
            a->flags |= FR_BLOCKVIEW;
            a->hp = 10000;
          }  
          else if (xz->type == "explowall")
          {
            a->flags |= FR_EXPLOABLE;
            a->hp = 1;
          }
          else if (xz->type == "nocol")
          {
            a->flags &= ~FR_MOVER;
            a->flags &= ~FR_BLOCKVIEW;
          }
          else if (xz->type == "nobul")
          {
            a->visible = false;
            a->flags &= ~FR_BLOCKVIEW;
            a->flags &= ~FR_SHOOTABLE;
            a->flags &= ~FR_EXPLOABLE;
            a->flags |= FR_NODECAL;
            a->hp = 99999.0f;

          }    
          else if (xz->type == "deskhack")
          {
            //so in HL1 you cannot climb up short desks
            //this hack is used for walls to replicate that
            //they need to face outwards and dont have a top
            a->visible = false;
            a->flags &= ~FR_BLOCKVIEW;
            a->flags &= ~FR_SHOOTABLE;
            a->flags &= ~FR_EXPLOABLE;
            a->flags |= FR_NODECAL;
            a->hp = 99999.0f;
            xColOb * ob; ob = a->getColob();
            if (ob!=0){ ob->bDeskHack=true; printf("deskhack enabled \n"); } //actually saved
          }
          else if (xz->type == "fence")
          {
            //a->visible = false;
            a->flags &= ~FR_BLOCKVIEW;
            a->flags &= ~FR_SHOOTABLE;
            a->flags |= FR_NODECAL;
            a->drawPass = 2;

          }      
          else if (xz->type == "screendeco")
          {
           // a->flags &= ~FR_BLOCKVIEW;
            //a->flags &= ~FR_SHOOTABLE;
            a->flags |= FR_NODECAL;
            //a->drawPass = 2;

          }
          else if (xz->type == "novis")
          {
            //printf("novis ****************\n**************\n");
            a->visible = false;
          // a->flags &= ~FR_SHOOTABLE;
            a->flags &= ~FR_BLOCKVIEW;
           // a->specType = ST_HIDDEN;
            a->hp = 10000;
            a->armor = 10000;
          }//endif

          if (xz->hp > 0.0f) { a->hp = xz->hp; }
          if (xz->armor > 0) { a->armor = xz->armor; }

          //dont crush player .. is this still used
          if (xz->extra.find("nopdmg")!= -1)
          { a->flags |= FR_NOPDMG; }

          //is this still used
          if (xz->extra.find("notrig")!=-1)
          { a->remFlag(FR_TRIGABLE); }

          if (xz->skinName == "notfound")  { a->bDrawVertColor = true; } 

        addMover(a, xz);
        return;
      }//ifspecdeco


  //setactname is needed for all movers 
  //that can use multiple skin
  //setActName(xz->name, a->id);

 // if (xz->spec == "mover")


        if (xz->type == "explowall")
        {  a = new xMover();
             setPathMoverDefault(a, xz); 
             a->matter = MATTER_ROCK;
             a->hp = 1;
             a->armor = 90;
           addMover(a, xz); 
          
          return; 
        }


        if (xz->type == "harddeco")
        {  a = new xMover(); setPathMoverDefault(a, xz);  addMover(a, xz); return; }

        if (xz->type == "teleport")
        {  a = new xTeleport(); setPathMoverDefault(a, xz);  addMover(a, xz); return; }

        /*
        if (xz->type == "trigvator")
        {
            a = new xTrigVator();
             setPathMoverDefault(a, xz);
           addMover(a, xz);
          return;
        }//endif
        */

 
        if (xz->type == "energydoor" ||xz->type == "energydoor_hidden"  )
        {
           a = new xReactDoor();
            setPathMoverDefault(a, xz);
            if (xz->type.find("hidden")!=-1)
            { a->cmd = 1; }
           addMover(a, xz);
          return;
        }//endif

       if (xz->type == "useswitch")
       { a = new xSwitchUse();  a->wait = 60;  setPathMoverDefault(a,xz); addMover(a, xz); return; }
 
       if (xz->type == "shootswitch")
       { a = new xSwitchShoot();  a->wait = 60; setPathMoverDefault(a,xz);  addMover(a, xz); return; }

       if (xz->type == "shootswitchonce")
       { a = new xSwitchShootOnce();  setPathMoverDefault(a,xz);   addMover(a, xz); return; }
             
         
      
        if (xz->type == "usedoor")
        { a = new xDoorUse();  a->wait = 120; setPathMoverDefault(a,xz); addMover(a, xz); return; }

        if (xz->type == "usedoorstay")
        {  a = new xDoorUseStay(); a->wait = xz->waitTime; setPathMoverDefault(a,xz); addMover(a, xz); return; }

        if (xz->type == "shootdoor")
        {   a = new xDoorShoot();   setPathMoverDefault(a,xz);  addMover(a, xz);  return; }
  

         if (xz->type == "trigdoor")
        {   a = new xDoorTrig();   setPathMoverDefault(a,xz);  addMover(a, xz);  return; }

         if (xz->type == "trigdoorstay")
        {   a = new xDoorTrigStay();   setPathMoverDefault(a,xz);  addMover(a, xz);  return; }

        if (xz->type == "vator")
        {
           a = new xVator();
              a->wait = 120;
              setPathMoverDefault(a,xz);
           addMover(a, xz);
           return;
        }//endif


        if (xz->type == "rotate")
        {   a = new xMoveRotate();  setPathMoverDefault(a, xz);     addMover(a, xz);     return; }


        if (xz->type == "trigspin")
        { a = new xTrigSpin();            setPathMoverDefault(a,xz);           addMover(a, xz);   return; }


        if (xz->type == "pathvator"
          || xz->type == "pathvator_noloop"
          )
        {
           a = new xPathMover();
              setPathMoverDefault(a,xz);
              if (xz->type == "pathvator_noloop")
              { a->canJump = true; }
           addMover(a, xz);
          return;
        }//endif

        if (xz->type == "destpathvator"
         || xz->type == "destpathvator_trig")
        {
           a = new xPathDest();
              setPathMoverDefault(a,xz);
              a->flags |= FR_BLOCKVIEW;
              a->hp = xz->hp;
              if (xz->type == "destpathvator_trig")
              { a->hp = 99000.0f;  } //only trig
           addMover(a, xz);
          return;
        }//endif

       if (xz->type == "destpathvator_stand")
        {
           a = new xPathDestStand();
              setPathMoverDefault(a,xz);
              a->flags |= FR_BLOCKVIEW;
              a->hp = xz->hp;
           addMover(a, xz);
          return;
        }//endif

       if (xz->type == "warpmove")
        {
           a = new xWarpMove();
              setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endif

       
       if (xz->type == "pathexplo")
        {
           a = new xPathExplo();
              setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endif


       if (xz->type == "standuse")
        {
           a = new xStandUse();
              setPathMoverDefault(a,xz);
              a->flags |= FR_BLOCKVIEW;
              a->specType= ST_STANDUSE;
           addMover(a, xz);
          return;
        }//endif

        if (xz->type == "boulder")
        {
           a = new xBoulder();
              setPathMoverDefault(a, xz);
              a->nz = xz->speed;
           addMover(a, xz);
          return;
        }//endif

        if (xz->type == "pathmonst")
        {
           a = new xPathMonst();
              //a->wstr = xz->name;
              a->wname = xz->name;
              a->wtag = xz->wtag;
              a->cx = xz->pos.x;
              a->cy = xz->pos.y;
              a->cz = xz->pos.z;
              a->ori = xz->ori;
              //a->skin = getSurfSkin(xz->skinName);  
              a->nz = xz->speed;
              //a->flags |= FR_BLOCKVIEW;
           addMover(a, xz);
          return;
        }//endif


        //todo -- speed from value?
      if (xz->type == "conveyor")
        {
           a = new xConveyor();
              a->flags |= FR_BLOCKVIEW;
              a->flags |= FR_TRIGABLE;
             setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifconveyor

       if (xz->type == "animconv")
        {
           a = new xAnimConveyor();
              a->flags |= FR_BLOCKVIEW;
              a->flags |= FR_TRIGABLE;
              a->flags |= FR_NODECAL;
             setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifconveyor

      if (xz->type == "pathvator_togg")
        {
           a = new xPathTogg();
              a->flags |= FR_BLOCKVIEW;
              a->flags |= FR_TRIGABLE;
             setPathMoverDefault(a,xz);
             //do this for all extra?
            // a->wstr = xz->extra;
             a->wait = xz->waitTime;
   
           addMover(a, xz);
          return;
        }//endifpathvator_togg


      if (xz->type == "makevator")
      {  a = new xMakeVator(); setPathMoverDefault(a,xz); addMover(a, xz); return;  }


      //is this still used?
      if (xz->type == "pathvator_onframe")
        {
           a = new xPathOnFrame();
              a->flags |= FR_BLOCKVIEW;
             setPathMoverDefault(a,xz);
              a->wstr = xz->extra;
           addMover(a, xz);
          return;
        }//endifpathvator_onframe

      if (xz->type == "pathvator_onsleep")
        {
           a = new xPathOnSleep();
              a->flags |= FR_BLOCKVIEW;
             setPathMoverDefault(a,xz);
              a->wstr = xz->extra;
           addMover(a, xz);
          return;
        }//endifpathvator_onsleep

      if (xz->type == "pathvator_pow")
        {
           a = new xPathPow();
              a->flags |= FR_BLOCKVIEW;
             setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifpathvator_pow


         if (xz->type == "pathvator_frame")
        {
           a = new xPathFrame();
              a->flags |= FR_BLOCKVIEW;
             setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifpathvator_frame

        if (xz->type == "pathvator_vator")
        {
           a = new xPathVator();
              a->flags |= FR_BLOCKVIEW;
             setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifpathvator_vator

      
        if (xz->type == "pathvator_backforth" )
        {
           a = new xPathBackForth();
              a->flags |= FR_BLOCKVIEW;
              setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifpathvator_backforth


        if (xz->type == "pathvator_deco" )
        {
           a = new xPathDeco();
              setPathMoverDefault(a,xz);
           addMover(a, xz);
          return;
        }//endifpathvator_deco




        if ( xz->type == "pathvator_use"
         || (xz->type == "pathvator_useonce") )
        {
           a = new xPathUse();
             setPathMoverDefault(a,xz);
             a->canJump = false;
           addMover(a, xz);
           if (xz->type == "pathvator_useonce")
           { a->canJump = true;  }

          return;
        }//endifpathvator_use

        if ( xz->type == "jumppad" )
        {  a = new xJumpPad();   setPathMoverDefault(a,xz); addMover(a, xz);  return; }

   
        if (xz->type == "rotdoor")
        {  a = new xImpDoor();  setPathMoverDefault(a,xz); addMover(a, xz);  return; }

        if (xz->type == "swingdoor")
        {
           a = new xWoodDoor();
              //a->wstr = xz->name;
              a->wname = xz->name;
              a->cx = xz->pos.x;
              a->cy = xz->pos.y;
              a->cz = xz->pos.z;
              a->ori = xz->ori;
              a->skin = getSurfSkin(xz->skinName);      
              a->flags |= FR_BLOCKAIM;
           addMover(a, xz);
          return;
        }//endif


        if (xz->type == "boxmover")
        {
           a = new xBoxMover();
              //a->wstr = xz->name;
              a->wname = xz->name;
              a->cx = xz->pos.x;
              a->cy = xz->pos.y;
              a->cz = xz->pos.z;
              a->ori = xz->ori;
           addMover(a, xz);
          return;
        }//endif

        /*
        //plane warp
        if (xz->type == "warp")
        {
           a = new xWarp();
              //a->wstr = xz->name;
              a->wname = xz->name;
              a->wtag = xz->wtag;
              a->cx = xz->pos.x;
              a->cy = xz->pos.y;
              a->cz = xz->pos.z;
              a->ori = xz->ori;
              a->skin = getSurfSkin(xz->skinName);            
          addAct(a);
          setActName(xz->name, a->id);
          return;
        }//endif
*/

        if (xz->type == "wooddoor")
        {
           a = new xWoodDoor();
              //a->wstr = xz->name;
              a->wname = xz->name;
              a->cx = xz->pos.x;
              a->cy = xz->pos.y;
              a->cz = xz->pos.z;
              a->ori = xz->ori;
              a->skin = getSurfSkin(xz->skinName);            
           addMover(a, xz);
          return;
        }//endif

        //replaced by just using any deco with same tag
        /*
        if (xz->type == "fusebox")
        {
          a = new xMover();
            //a->wstr = xz->name;
            a->wname = xz->name;
            a->wtag = xz->wtag;
            a->cx = xz->pos.x;
            a->cy = xz->pos.y;
            a->cz = xz->pos.z;
            a->ori = xz->ori;
            a->skin = getSurfSkin(xz->skinName);     
            a->flags |= FR_NODECAL;
            a->hp = 30;
           addAct(a);
          setActName(xz->name, a->id);
          int oid; oid = a->id;
          a = new xOnRemTrig();
            a->cx = xz->pos.x;
            a->cy = xz->pos.y;
            a->cz = xz->pos.z;
            a->ownerid = oid;
            a->wtag = "reactor";
          addAct(a);        
          return;
        }//endif
*/

       // a = new xDeco();
        a = new xMover();
          a->asleep = true;
          //a->wstr = xz->name;
          a->wname = xz->name;
          a->wtag = xz->wtag;

          a->cx = xz->pos.x;
          a->cy = xz->pos.y;
          a->cz = xz->pos.z;
          a->ori = xz->ori;
          a->skin = getSurfSkin(xz->skinName);     
       
           addMover(a, xz);
        return;

  
}//loadmover


