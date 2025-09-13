
extern bool isFileExist(std::string fname);

extern void initAnimSkin(void); //game_animskin.h

//command line map path
std::string mapHack;

extern bool mapLoaded;

void loadMap(void)
{
  int i;


//  drawLoadScreen();
  drawMapLoadScreen();

 //reset data (before determining if can load map)
 //also need to reset things that dont normally reset
 //.. wahtever
    resetSurf();
    resetZone();
    vecMover.clear();
    vecPath.clear();

    if (mapHack.size() > 4)
    { 
      printf("********MAP TEST MODE ************ \n");
      if (isDataExist(mapHack+"/map.mdx4")) { mapDir  = mapHack; }  
      else if (isDataExist(mapHack+"map.mdx4")) { mapDir = mapHack.substr(0,mapHack.size()-1); }  
      mapHack = "maph";      
      printf("USING ABSOLUTE PATH FOR MAP [%s] \n", mapDir.c_str() );
      printf("********MAP TEST MODE ************ \n");
    }
    else 
    {
       mapDir = dataDir+"map_"+mapName;

       if (isDataExist(dataDir+"map/map_"+mapName+"/map.mdx4")) 
       { mapDir = dataDir+"map/map_"+mapName; }
    }//endif


     if (isDataExist(mapDir+"/map.mdx4")==false){ 
       printf("*****\n unable to load map [%s] \n ****** \n", mapName.c_str());     
       numZone = 0; //no actors to load
       gameState = -9; //not found mode
       mapLoaded = false;
       return;
     }//endif




  //load skybox
   loadSky();

 //load raw mesh
    loadMesh(&wmap, mapDir+"/map.mdx4"); 
    wmap.makeVbo();


    //if the lmap png is missing the whole thing gets fucked up
    //update: seemingly fixed for now 

    //load lightmap
    if (isDataExist(mapDir+"/comb.png"))
    { 
      //setVecSkin(skinLight, loadSkin(mapDir+"/comb.png",false,0));
      loadRaw(&rawLmap, mapDir+"/comb.png");
    }
    else if (isDataExist(mapDir+"/lmap.png"))
    { 
      //setVecSkin(skinLight, loadSkin(mapDir+"/lmap.png",false,0));
     // setVecSkin(skinLight, loadSkin(mapDir+"/lmap.png",false,-1));
      loadRaw(&rawLmap, mapDir+"/lmap.png");
    }
    else 
    { 
      printf("*** cannot find [%s] using white lmap ***", (mapDir+"/lmap.png").c_str() );
      //generate full white lightmap
      unsigned char blank[4] = {0xFF,0xFF,0xFF,0xFF};
     // setVecSkin(skinLight, makeSkin(blank, 1,1, true,-1)); 
      rawLmap.clear();
      rawLmap.mw = 1; rawLmap.mh = 1;
      rawLmap.init();
      rawLmap.setPixel(0,0, 0xFFffFFff);
    }//endif

   // rawLmap.setOpaque();
    setVecSkin(skinLight, makeSkin(rawLmap.data, rawLmap.mw, rawLmap.mh, true, 0) );

    //need surface data to add collision data
    //todo -- empty lmap if missing ?

   //load movers (new)
     loadVecMesh(&vecMover, mapDir+"/moverData.mdv4");
     loadVecPath(&vecPath, mapDir+"/pathMover.pbin");


   for (i=0;i<vecMover.numMesh;i+=1)
   {
     //todo -- add special flags
     xColMesh * cmesh;
      cmesh = new xColMesh(); //deleted by mdx4 dtor
      cmesh->initMesh(&vecMover.vecMesh[i], 0, 0);
     vecMover.vecMesh[i].cmesh = cmesh;
     vecMover.vecMesh[i].calcMinMax();
   }//nexti
     

   //reset mesh data
    resetMesh();
    //preload often used meshes
    //todo -- dont preload here 
      requestMesh("sphere"); //load to mesh[1]


  //load surface and zone (entity) data

    resetSurf();
     loadSurf(mapDir+"/map.surf");

    resetZone();
     loadZone(mapDir+"/map.zone");

     if (isDataExist(mapDir+"/map.script")==false)
     { printf("*********** \n warning! map script not exist! \n ********** \n"); }

    //resetVal(); //only reset on game start
    resetSubScript();
     addSubFile(mapDir+"/mover.script"); //mover movements for old versions 
     addSubFile(mapDir+"/map.script");
     addSubFile(mapDir+"/game.script");


  //build visibilty connections 
    resetVis();
      xZone * vz; 
        for (i=0;i<numZone;i+=1)
        { 
          vz = getZone(i);
          if (vz->type=="vis") { addVis2(vz->min.x, vz->min.y, vz->min.z,  vz->max.x, vz->max.y, vz->max.z);   }
        }//nexti
     buildNextVisTable();


    //update: single vis zone replaced with hack 
  //float ms;
  //  ms = 512;
   // ms = 8192;
   // if (numVis <= 0) //no vis -> just a single vis size of the full map -> todo minimum size for inifinite small map
   // { addVis2(wmap.min.x-ms, wmap.min.y-ms-1024, wmap.min.z-ms,  wmap.max.x+ms, wmap.max.y+ms+8192, wmap.max.z+ms); }


  //add waterzones
    waterGrid.clear();
//    waterGrid.init(wmap.min.x, wmap.min.z, 128, 128, wmap.max.x-wmap.min.x, wmap.max.z-wmap.min.z);
    float ms;
    ms = 1024.0f; //grid to be bigger than map
    waterGrid.init(wmap.min.x-ms, wmap.min.z-ms, 256.0f, 256.0f, (wmap.max.x-wmap.min.x)+ms+ms, (wmap.max.z-wmap.min.z)+ms+ms); 

    float rgba[4];
    xBox * xb;
     rgba[0] = 0.7525f;
     rgba[1] = 0.7525f;
     rgba[2] = 1.0f;
     rgba[3] = 1.0f;

     //todo -- negative water zone ?
     //negate all water if in a box like that ?

    //setwater
    for (i=0;i<numZone;i+=1)
      { 
        vz = getZone(i);
        if (vz->type.find("water") != -1 || vz->type.find("acid") != -1 || vz->type.find("nograv") != -1)
        { 

          xb = waterGrid.addBox(vz->min.x, vz->min.y, vz->min.z,  vz->max.x-vz->min.x, vz->max.y-vz->min.y, vz->max.z-vz->min.z);
          
          if (vz->extra.find("youth") != -1)
          { xb->extra = 91; } 
          
          //turn top of zone shootable
          if (vz->type.find("flat") != -1) { xb->spec = 1;  }
          if (vz->type.find("top") != -1) { xb->spec = 1;  }

          if (vz->type.find("nograv") != -1)
          { xb->spec = 3; } 

          if (vz->type.find("acid") != -1 ) //|| vz->type == "topblendwater" )
          { 
            xb->rgba[0] = 0.15f;   
            xb->rgba[1] = 1.0f;    
            xb->rgba[2] = 0.15f;
            xb->dmg = 0.25f;
          }//endif

        }//endif
      }//nexti



  //add surfaces
    wcol.clear();
    wcol.initRect(wmap.min.x-64, wmap.min.z-64, wmap.max.x-wmap.min.x +128 , wmap.max.z-wmap.min.z +128, 128, 128);
   
    clearSurfSkin();

    //testmap -- no surface data
    if (numSurf<=0)
    { 
      numSurf = 1;
      xSurf * xs;
      xs=&vecSurf[0];
      xs->min=wmap.min;
      xs->max=wmap.max;
      xs->start=0;
      xs->num=wmap.numFace;
      xs->rgba[0]=1.0f;
      xs->rgba[1]=1.0f;
      xs->rgba[2]=1.0f;
      xs->rgba[3]=1.0f;
      xs->semi=false;
      xs->skin=0;
      //xs->skinName="tile3";
      xs->skinName="notfound";
      xs->spec=0;
      xs->unlit=false;
      xs->visible=true;
      xs->animSkin=0;
      xs->openSky = false; // true;
    }//endif

    xSurf * xs;
    for (i=0;i<numSurf;i+=1)
    {
      xs = &vecSurf[i];

      //note -- spec tag effects 
      // are added in xSurf.h

      //todo -- database with texture names
      //on the specialities 
      //(these are pretty much just test stuff)
      if (xs->skinName == "fullwhite" || xs->skinName == "fullblack")
      {
        xs->unlit = true;
        xs->spec |= SF_NODECAL;
      }//endif      
      else
      if (xs->skinName == "sky")
      { 
        xs->visible = false; 
        xs->openSky = true;  
        xs->spec |= SF_NODECAL; 
       // xs->spec |= SF_REMBULL;
        xs->spec |= SF_SKYBULL;
      }//nodecal
      else if (xs->skinName.find("lava")!=-1) //might be animated
      { 
        xs->spec |= SF_NODECAL; 
        xs->spec |= SF_LAVA;
      }//nodecal
      else if (xs->skinName == "slide")
      { 
        xs->spec |= SF_NODECAL; //decal or no? 
        xs->spec |= SF_SLIDE;
      }//nodecal
      else if (xs->skinName == "ice")
      { 
        xs->spec |= SF_NODECAL; //decal or no? 
        xs->spec |= SF_ICE;
        xs->spec |= SF_SLIDE;
      }//nodecal
      else if (xs->skinName == "mud")
      { 
        xs->spec |= SF_NODECAL; //decal or no? 
        xs->spec |= SF_MUD;
      }//nodecal

      //if light skin is not unlit it gets shadows..
      //but this means we need textures for all light colors possible
       if (xs->skinName.find("light") != -1) { xs->unlit = true; xs->spec |= SF_NODECAL; }
       if (xs->skinName.find("unlit") != -1) { xs->unlit = true; xs->spec |= SF_NODECAL; }

      //nobul should be unaffected by bullets -- for now just disable decals
      if (xs->spec == 16)  { xs->spec |= SF_NODECAL; }

      if (xs->semi && xs->blend == false) //semitransparent
      { xs->rgba[3] = 0.5f; xs->spec |= SF_NODECAL; }

      if (xs->blend)  { xs->spec |= SF_NODECAL; }

      //todo -- special nobul that only lets through bullets and no rockets or fireballs?
      if (xs->alphaTest)  { xs->spec |= SF_NODECAL; }

      if (xs->skinName.find("nocol")!=-1) 
      { xs->spec = -1; } //nocol

      if (xs->skinName == "none" ) { xs->skinName = "notfound"; }

      //load alpha tested skins wihtout mipmapping
      if (xs->alphaTest) { xs->skin = getSurfSkinAdv(xs->skinName, 0); }
      else { xs->skin = getSurfSkin(xs->skinName); } //todo -- trilinear is default


      wcol.addMesh(&wmap, xs->spec, i, xs->start, xs->start+xs->num);
    }//nexti

     wob.colMesh = &wcol;


    //initAnimSkin();

      //init lightgrid
      wlight.cw = 512.0f;
      wlight.ch = 512.0f;
      wlight.cx = wmap.min.x;
      wlight.cz = wmap.min.z;
      wlight.mw = ((wmap.max.x-wmap.min.x) / wlight.cw) + 1;
      wlight.mh = ((wmap.max.z-wmap.min.z) / wlight.ch) + 1;
      wlight.init();
        runScriptFile( mapDir+"/light.script");



}//loadmap 




     

     