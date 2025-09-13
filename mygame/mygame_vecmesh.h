

#pragma once


//they are also connected through the mdx4
//this is to help internal loading (for now)
//todo -- temporary meshes are not solved yet
//for now we dont use enough memory for it to be a problem
//also problem hardened by the use of savemesh
//easiest is to assume all mesh is temp
//and clear up on load (set nummesh to default)

/*
struct xAnimObj
{
  xMdx4  mesh;
  xSkel  skel;
  xBoneAnim anim;
  xAnimMesh obj;
};//xanimobj
*/


//std::string dataDir = "data/";
extern std::string dataDir;


#define MAXSKELVERT 4096  //2048
static gamex::xVec3f tempVert[MAXSKELVERT];
static gamex::xVec3f tempNorm[MAXSKELVERT];


#define MAXMESH 1024
xAnimObj vecMesh[MAXMESH];

//int numMesh = 1;
#define MESHSKINSTART 1024
std::map <std::string, int> mapMesh;


void resetMesh(void)
{
  int i;
  //start at 2 -- dont clear out sphere (vecMesh[1]  vecMesh[0] is not found)
  //update -- just requesst perm for these meshes 

  //clear all names
  mapMesh.clear();

  for (i=1;i<MAXMESH;i+=1)
  { 
    //put back permanent mesh to map 
    if (vecMesh[i].perm) { mapMesh[vecMesh[i].mesh.name] = i;  continue; }

    if (vecMesh[i].mesh.numFace <= 0) {continue; }
    
    //remove name from mapmesh 
   // mapMesh.erase( vecMesh[i].mesh.name );
    
    if (vecMesh[i].mesh.skin > MESHSKINSTART) { clearSkin(vecMesh[i].mesh.skin); }
    vecMesh[i].clear();
    vecMesh[i].perm = false;
    vecMesh[i].mesh.name = "_cleared_";
    //nah -- indicate no mesh with numface 0
    //if (i > 0) { vecMesh[i].mesh.initBox(64); } //still found by name  ?
  } //nexti

  


//  mapMesh.clear();

  //printf("resetmesh [%d] \n", mapMesh["obtest3"] );
}//resetmesh


int getFreeMeshSlot(void)
{
  int i; //xAnimObj * a;
  for (i=1;i<MAXMESH;i+=1)
  {
    if (vecMesh[i].mesh.numFace == 0) 
    {  return i; }  
    //{ printf("retslot %d \n", i); return i; }  
  }//nexti
  return (MAXMESH-1);
}//getfreemeshslot


//needs a different name for this ?
xMdx4 * getMesh(int i)
{ if (i<0||i>=MAXMESH){return 0;} return &vecMesh[i].mesh; }

xAnimObj * getAnimObj(int i)
{ if (i<0||i>=MAXMESH){return 0;} return &vecMesh[i]; }


//always return something 
xMdx4 * getMeshByName(std::string name)
{
  int i;
  i = mapMesh[name];
  if(i<0||i>=MAXMESH){i=0;}
  return &vecMesh[i].mesh;
}//getmesh


xAnimObj * getAnimObjByName(std::string name)
{
  int i;
  i = mapMesh[name];
  if(i<0||i>=MAXMESH){i=0;}
  return &vecMesh[i];
}//getmesh


int getMeshSkin(std::string name)
{
  xMdx4 * a;
  a = getMeshByName(name);
  if (a==0) { return 0; }
  return a->skin;
}//getmeshskin


void genLump(std::string meshName)
{
  xMdx4 * m;
  m = getMeshByName(meshName);
  if (m->mbox != 0) { return; } //clear instead?
  m->mbox = new xLumpMesh();  genLumpMesh(m->mbox, m);
}//genlump

void requestLump(std::string meshName)
{ genLump(meshName); }




void genColMesh(std::string meshName)
{
  xMdx4 * m;
  m = getMeshByName(meshName);
  if (m->cmesh != 0) { return; } //clear instead?
//  m->mbox = new xLumpMesh();  genLumpMesh(m->mbox, m);
  xColMesh * cmesh;
  cmesh = new xColMesh();
  cmesh->initMesh(m);
  m->cmesh = cmesh;
  if (m->wcmesh==0)
  { m->wcmesh = cmesh; }
}//getcolmesh

//todo -- generate cratecolmesh
//generates cyilinder
void genWalkColCyl(std::string meshName, float r, float h, float ay)
{
  xMdx4 * m;
  m = getMeshByName(meshName);
  if (m->wcmesh != 0) { return; } //clear instead?
  xColMesh * cmesh; xMdx4 temp;
  temp.initCylinder(r, h);
  temp.moveMesh(0, ay, 0);
  temp.calcMinMax();
  cmesh = new xColMesh();
  cmesh->initMesh(&temp, 0, 0);
  m->wcmesh = cmesh;
}//genwalkcolmesh

void genWalkColBox(std::string meshName, float r, float ay)
{
  xMdx4 * m;
  m = getMeshByName(meshName);
  if (m->wcmesh != 0) { return; } //clear instead?
  xColMesh * cmesh; xMdx4 temp;
  temp.initBox(r*2.0f);
  temp.moveMesh(0, ay, 0);
  temp.calcMinMax();
  cmesh = new xColMesh();
  cmesh->initMesh(&temp, 0, 0);
  m->wcmesh = cmesh;
}//genwalkcolmesh


//returns dirname if exist
bool isMeshExist(std::string meshName, std::string &dirName)
{
  dirName = dataDir;

  //now.. how to clean this up ?
  if (isDataExist(mapDir+"/"+meshName+".mdx4")) {  dirName = mapDir+"/";}
  else if (isDataExist(dataDir+"mesh/"+meshName+".mdx4")) { dirName = dataDir+"mesh/";  }
  else if (isDataExist(dataDir+"meshdeco/"+meshName+".mdx4")) { dirName = dataDir+"meshdeco/";  }
  else if (isDataExist(dataDir+"mesh/"+meshName+"/"+meshName+".mdx4")) {  dirName = dataDir+"mesh/"+meshName+"/";}
  else if (isDataExist(dataDir+"gun/"+meshName+".mdx4")) {  dirName = dataDir+"gun/";}
  else if (isDataExist(dataDir+"gun/"+meshName+"/"+meshName+".mdx4")) {  dirName = dataDir+"gun/"+meshName+"/";}
  else if (isDataExist(dataDir+"testmesh/"+meshName+".mdx4")) { dirName = dataDir+"testmesh/";  }
  else if (isDataExist(dataDir+"testmesh/"+meshName+"/"+meshName+".mdx4")) { dirName = dataDir+"testmesh/"+meshName+"/";  }
  else if (isDataExist(dataDir+"testgun/"+meshName+".mdx4")) {  dirName = dataDir+"testgun/";}
  else if (isDataExist(dataDir+"testgun/"+meshName+"/"+meshName+".mdx4")) { dirName = dataDir+"testgun/"+meshName+"/";  }
  else if (isDataExist(dataDir+""+meshName+"/"+meshName+".mdx4")) { dirName = dataDir+""+meshName+"/"; }
  else if (isDataExist(dataDir+""+meshName+".mdx4")) { dirName = dataDir+""; }
  else { return false; } 

  return true;
}//ismeshexist
 
//void setMesh(int i, std::string meshName, int skin, float scale = 1.0f, std::string altName="xxx")
void setMesh(int i, std::string meshName, int skin, float scale, std::string altName="xxx")
{
  if (i==0){ return;}
  if (i>=MAXMESH) { printf("WARNING max mesh is %d  -- %d was used WARNING \n\n",MAXMESH, i); i = MAXMESH-1;}
  
  xAnimObj * xa;
  xMdx4 * mesh;
  xa = getAnimObj(i);
//  mesh = getMesh(i);
  mesh = &(xa->mesh);
  if (mesh==0){return;}
  
  std::string dirName;
  dirName = dataDir;

  
  //also sets dirname
  if (isMeshExist(meshName, dirName) == false) { return; }
  


  loadMesh(mesh, dirName+meshName+".mdx4");  //makeStr("%s%s.mdx4",dirName.c_str(), meshName.c_str()) );
  if (getSkinId(skin)==0 && isDataExist(dirName+meshName+"_skin.png") )
  {  setVecSkin(skin,  loadSkin(dirName+meshName+"_skin.png",true,2) ); }   //makeStr("%s%s_skin.png",dirName.c_str(), meshName.c_str()),true,2)); }
  else { skin = 0; } //skin not found  -- use full white
  mesh->skin = skin;
  mesh->name = meshName; //fix
  if (altName != "xxx") { mesh->name = altName; }
//  if (scale != 1.0f)  { mesh->scaleMesh(scale, scale, scale); }
  if (scale != 1.00f)  { mesh->scaleMesh(scale,scale,scale); mesh->calcMinMax(); }


  //animation should be optional
  if (isDataExist(dirName+meshName+".xskb")) // || isDataExist(dirName+meshName+"_anim.xska"))
  {
    xSkel * skel; xBoneAnim * ba;
      std::string str;
      skel = &(xa->skel);
      ba = &(xa->anim);
      loadSkel(skel,  dirName+meshName+".xskb"); // //makeStr(dataDir+"%s.xskb",meshName.c_str()) );
      loadBoneAnim(ba,  dirName+meshName+"_anim.xska"); //makeStr(dataDir+"%s_anim.xska",meshName.c_str()) );
      if (skel->numBone<=0){return;}
      if (ba->numFrame <=0){return;}
      mesh->skel = skel;
      mesh->anim = ba;

      if (scale != 1.00f) { 
      //printf("** scale %0.2f **  [%s] \n", scale, meshName.c_str() );
        //mesh->scaleMesh(scale,scale,scale);
        skel->applyScale(scale);
        ba->applyScale(scale);
      }//endif
  }//endif

  if (isDataExist(dirName+meshName+".obj4"))
  {
    loadAnimMesh(&(xa->obj), dirName+meshName+".obj4");
    mesh->aobj = &xa->obj;
  }//endif



  //need to put in "database" before running script
  
  if (mesh->numFace > 0) { mapMesh[meshName] = i; }


  //load animation names
    runScriptFile(dirName+meshName+"_anim.script");

}//setmesh



xAnimObj * doRequestObj(std::string meshName, float scale)
{
  xAnimObj * ret;
//  ret = getMeshByName(meshName);



  int i;
  i = mapMesh[meshName];

  
 // if (meshName == "pants")
 // { printf("pantload %d \n", i); }


  if (i==0) { ret = 0; }
  else { ret = &vecMesh[i]; }


  if (ret == 0)
  {
    //setMesh(numMesh, meshName, MESHSKINSTART + numMesh);
    i = getFreeMeshSlot();
    setMesh(i, meshName, MESHSKINSTART + i, scale);    
    ret = &vecMesh[i];    
    if (ret->mesh.numFace<=0){ i = 1; } //return sphere if not found?
    
    mapMesh[meshName] = i;
    ret = &vecMesh[i];
    //numMesh += 1;
    //if (numMesh >= MAXMESH){numMesh = MAXMESH - 1;}
    //if (meshName == "akimboskin")
    //{ printf("akimboskin %d \n", i); }
  }//endif

  return ret;
}//requestobj


xAnimObj * requestObj(std::string meshName)
{
  return doRequestObj(meshName, 1.0f);
}//requestobj

xMdx4 * requestMesh(std::string meshName)
{
  xAnimObj * ret;
  ret = requestObj(meshName);
  return &(ret->mesh);
}//requestmesh


extern void genCacheBody(std::string mname);

xAnimObj * requestPermObj(std::string meshName, float scale)
{
  xAnimObj * ret;
  ret = doRequestObj(meshName, scale);
  ret->perm = true;

   genCacheBody(meshName);
   requestLump(meshName);

  return ret;
}//reqperm



void genCacheMesh(std::string mname, float frame)
{
  xAnimObj * a;
  a = getAnimObjByName(mname);

  a->cacheBody.copyMesh(&a->mesh);
  a->anim.applyFrame(frame, &a->skel);
  a->skel.update();
  a->skel.applySkinMesh(&a->cacheBody,a->cacheBody.numVert);
  //note -- need to apply normals
  //which means applying to the normal vec
  //and converting the normals back to int 
   int num;
    num = a->skel.numVert;
    if (num>MAXSKELVERT) { num = MAXSKELVERT; } 
    a->skel.applyNorm(tempNorm, num);
  if (a->cacheBody.numVert < num) { return; } //just in case
  int nrm; int i;
  for(i=0;i<num;i+=1)
  {
    tempNorm[i].x *= 127.0f;
    tempNorm[i].y *= 127.0f;
    tempNorm[i].z *= 127.0f;
    nrm = (int(tempNorm[i].x)&0xFF) |
          ((int(tempNorm[i].y)&0xFF)<<8) |
          ((int(tempNorm[i].z)&0xFF)<<16); 

    a->cacheBody.vecVert[i].rgba = nrm;
  }//nexti

  //seems to be the same as the generated one
  //yea it was lack of normalise for scaled meshes
  //(why does it scale normals in the first place??)
  //a->cacheBody.saveFile("deb_"+mname+".mdx4");
}//gencachemesh

void genCacheBody(std::string mname)
{
  xAnimObj * a;
  a = getAnimObjByName(mname);
  xObjAnim * xo;
   xo = getObjAnim(mname+"_dland");
   if (xo->valid == false) { return; }
   genCacheMesh(mname, xo->endFrame);
}//gencachebody

