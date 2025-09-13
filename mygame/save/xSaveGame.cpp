#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
#pragma warning (disable : 4482) //nonstandard extension (pugi enum)

#include <time.h> 

#include "../../gamex/pugixml/pugixml.hpp"

#include "../../gamex/zip/xCompData.h"

#include "../../gamex/xWin.h"

#include "../../gamex/xRand.h"

#include "../actor/xActLib.h"

#include "../spr/xSprite.h"
#include "../spr/xScreen.h"

#include "../fx/xDecalList.h"

#include "xSaveGame.h"

#include "xSaveExt.h"

#include "../mdx/xColMesh.h"

#include "../mdx/xAnimMesh.h"

#include "../xWalk5.h"

#include "../map/xPath.h"

extern bool bDebug;

//prob: need to know about all possible actor classes
//of course we already got something like that for loading maps
extern xActor * createAct(std::string type);

extern tdMapAct mapAct;
extern tdVecAct vecAct;
extern int curId;

extern int numSurf;

extern int gt;

extern std::string mapName;
extern std::string mapTitle;

extern void setMapName(xSaveInfo * xs);
extern void setGlob(xSaveInfo * xs);

//extern void loadMap(bool skipAct);
extern void loadGameMapWithoutActor(void);
extern void afterGameLoad(void);

//xziplib.h
extern void loadCompData(xCompData * comp,  std::string fname);
//{ comp->loadCompFile(fname);  }


static std::string getTime(void)
{
  time_t rawtime;
  time (&rawtime);
  return ctime(&rawtime);
}//gettime





/*
static void loadPath(tdVecPath & vpath, pugi::xml_node & node)
{
  pugi::xml_node subnode;
  pugi::xml_node vn;
  pugi::xml_attribute attr;
  std::string str;
  int i; int num; 
  gamex::xVec3f * a;

   vpath.clear();
   num = node.attribute("num").as_int(0);   
   if (num <= 0) { return; }
   vpath.resize(num);
   
   subnode = node.child("vecPath");
   vn = subnode.child("node");

    num = vpath.size();    
    for (i=0;i<num;i+=1)
    {
      a = &(vpath[i]);   
        a->x = vn.attribute("x").as_float(0.0f);
        a->y = vn.attribute("y").as_float(0.0f);
        a->z = vn.attribute("z").as_float(0.0f);
        vn = vn.next_sibling("node");
    }//nexti
  
}//loadpath


static void savePath(tdVecPath & vpath, pugi::xml_node & node)
{
  pugi::xml_node subnode;
  pugi::xml_node vn;
  pugi::xml_attribute attr;
  int i; int num; 
  gamex::xVec3f * a;

  num = vpath.size();
   attr = node.append_attribute("num").set_value(num); 
   subnode = node.append_child("vecPath");

    for (i=0;i<num;i+=1)
    {
      a = &(vpath[i]);
      vn = subnode.append_child("node");
        attr = vn.append_attribute("x").set_value(a->x);
        attr = vn.append_attribute("y").set_value(a->y);
        attr = vn.append_attribute("z").set_value(a->z);
    }//nexti

}//savepath
*/

#include "xSaveGame_setactdata.h"


static  pugi::xml_node * xsInfoNode = 0; //saveinfonode
static  bool xsSaveMode = true;

//saveinfo is used by actors that handle their own extra data

bool xSaveInfo::isSaveMode(void) { return xsSaveMode; }
bool xSaveInfo::isLoadMode(void) { return xsSaveMode == false; }

void xSaveInfo::setBool(std::string name, bool &v) 
{ 
  if (xsSaveMode) { xsInfoNode->append_attribute(name.c_str()).set_value(v ? 1 : 0); }
  else { v = xsInfoNode->attribute(name.c_str()).as_int(0) == 0 ? false : true;}
}//setbool

void xSaveInfo::setInt(std::string name, int &v) 
{
  if (xsSaveMode) { xsInfoNode->append_attribute(name.c_str()).set_value(v); }
  else { v = xsInfoNode->attribute(name.c_str()).as_int(-1); }
}//setint 

void xSaveInfo::setIntAdv(std::string name, int &v, int def)
{
  if (xsSaveMode) { xsInfoNode->append_attribute(name.c_str()).set_value(v); }
  else { v = xsInfoNode->attribute(name.c_str()).as_int(def); }
}//setintadv
 
void xSaveInfo::setFloat(std::string name, float &v)
{ 
  if (xsSaveMode) { xsInfoNode->append_attribute(name.c_str()).set_value(v); }
  else { v = xsInfoNode->attribute(name.c_str()).as_float(-1.0f); }
}//setfloat

void xSaveInfo::setStr(std::string name, std::string  &v)
{ 
  if (xsSaveMode) { xsInfoNode->append_attribute(name.c_str()).set_value(v.c_str()); }
  else { v = xsInfoNode->attribute(name.c_str()).as_string("error"); }
}//setstr

//extern xMdx4 * getMeshByName(std::string name);
extern xMdx4 * requestMesh(std::string meshName);

void xSaveInfo::setMdxPtr(std::string name, xMdx4 ** mdx)
{
  if (xsSaveMode)
  { xsInfoNode->append_attribute(name.c_str()).set_value((*mdx)==0? "none" : (*mdx)->name.c_str() ); }
  else
  {
    std::string str;
    str = xsInfoNode->attribute(name.c_str()).as_string("none");

    (*mdx) = requestMesh(str);
    /*
    if (str == "none") { (*mdx) = 0; }
    //else { (*mdx) = getMeshByName(str); }
    else { (*mdx) = requestMesh(str); }
    */
  }//endif

}//setmdxptr



extern xAnimObj * requestObj(std::string meshName);

void xSaveInfo::setAnimObjPtr(std::string name, xAnimObj ** obj)
{
  if (xsSaveMode)
  { xsInfoNode->append_attribute(name.c_str()).set_value((*obj)==0? "none" : (*obj)->mesh.name.c_str() ); }
  else
  {
    std::string str;
    str = xsInfoNode->attribute(name.c_str()).as_string("none");
    if (str == "none") { (*obj) = 0; }
    //else { (*mdx) = getMeshByName(str); }
    else { (*obj) = requestObj(str); }

  }//endif

}//setmdxptr

/*
extern xColMesh * getColMeshByName(std::string name);

void xSaveInfo::setColMeshPtr(std::string name, xColMesh ** cmesh)
{
  if (xsSaveMode)
  { xsInfoNode->append_attribute(name.c_str()).set_value((*cmesh)==0? "none" : (*cmesh)->name.c_str() ); }
  else
  {
    std::string str;
    str = xsInfoNode->attribute(name.c_str()).as_string("none");
    if (str == "none") { (*cmesh) = 0; }
    else { (*cmesh) = getColMeshByName(str); }
  }
}//setcolmeshptr
*/

void xSaveInfo::setVecOpt(std::string name, xVecOpt * vopt)
{
  int num;
  num = vopt->numOpt;
  setInt(name+"_num", num);
  if (xsSaveMode) { setVecInt(name+"_vec", vopt->vecOpt, num); }
  else
  {
    vopt->incSize(num);
    setVecInt(name+"_vec", vopt->vecOpt, num);
    vopt->numOpt = num;
  }//endif
}//setvecopt

void 
xSaveInfo::setDecalList(std::string name, xDecalList * a)
{
  int num;
  num = a->maxId;
  setInt(name+"_maxId", a->maxId);
  setInt(name+"_it", a->it);
  if (xsSaveMode) { setVecInt(name+"_vec", a->vecId, num); }
  else
  {
    if (a->maxId > HARD_MAXDECAL) { a->maxId = HARD_MAXDECAL; }
    setVecInt(name+"_vec", a->vecId, a->maxId); 
  }//endif
}//setdecal



/*
void xSaveInfo::setPath(std::string name, tdVecPath & path)
{
  pugi::xml_node pn;
  if (xsSaveMode)
  {  pn = xsInfoNode->append_child(name.c_str()); savePath(path, pn); }
  else
  {  pn = xsInfoNode->child(name.c_str()); loadPath(path, pn); }
}//setpath
*/



void xSaveInfo::setVecChunk(std::string name, xVecChunk * v)
{
  pugi::xml_node pn, vn;
  if (xsSaveMode)
  { 
     pn = xsInfoNode->append_child(name.c_str());
     //saveMapInt(map, pn);
     if (v->vecChunk == 0) { return; }
     saveVecChunk(v->vecChunk, v->maxChunk, pn);
  }
  else
  {  
     pn = xsInfoNode->child(name.c_str());
     if (v->vecChunk == 0) { return; }
     //loadMapInt(map, pn);
     loadVecChunk(v->vecChunk, v->maxChunk, pn);
  }//endif
}//setvecchunk


void xSaveInfo::setMapInt(std::string name, std::map <std::string, int> * map)
{
  pugi::xml_node pn, vn;
  if (xsSaveMode)
  { 
     pn = xsInfoNode->append_child(name.c_str());
     saveMapInt(map, pn);
  }
  else
  {  
     pn = xsInfoNode->child(name.c_str());
     loadMapInt(map, pn);
  }//endif
}//setmapint


void xSaveInfo::setVecInt(std::string name, int * vec, int num)
{
  pugi::xml_node pn, vn;
  if (xsSaveMode)
  {
    pn = xsInfoNode->append_child(name.c_str());
     vn = pn.append_child(pugi::xml_node_type::node_pcdata); 
      writeVecInt(vec, num, &vn);
  }
  else
  {
    // subnode = node.child("vecindex");
    // str = subnode.first_child().value();
    // readVecInt(str, mesh->vecIndex, mesh->numFace*3);
    std::string str;
    pn = xsInfoNode->child(name.c_str());
    str = pn.first_child().value();
      readVecInt(str, vec, num); 
  }//endif
}//setvecint


void xSaveInfo::setVecFloat(std::string name, float * vec, int num)
{
  pugi::xml_node pn, vn;
  if (xsSaveMode)
  {
    pn = xsInfoNode->append_child(name.c_str());
     vn = pn.append_child(pugi::xml_node_type::node_pcdata); 
      writeVecFloat(vec, num, &vn);
  }
  else
  {
    std::string str;
    pn = xsInfoNode->child(name.c_str());
    str = pn.first_child().value();
      readVecFloat(str, vec, num); 
  }//endif
}//setvecfloat


void xSaveInfo::setVec3f(std::string name, gamex::xVec3f & v)
{
  setFloat(name+"x", v.x);
  setFloat(name+"y", v.y);
  setFloat(name+"z", v.z);
}//setvec3f

void xSaveInfo::setQuat(std::string name, gamex::xQuat & v)
{
  setFloat(name+"x", v.x);
  setFloat(name+"y", v.y);
  setFloat(name+"z", v.z);
  setFloat(name+"w", v.w);
}//setquat


void xSaveInfo::setSkel(std::string name, xSkel * skel)
{
  pugi::xml_node pn;
      if (xsSaveMode)
      {
        pn = xsInfoNode->append_child(name.c_str());
         saveSkel(skel, pn);
      }
      else
      {
        pn = xsInfoNode->child(name.c_str());
          loadSkel(skel, pn);
      }//endif
      

}//setskel 


void xSaveInfo::setWalk5(std::string name, xWalk5 & walk)
{
  name += "_";

  setQuat(name+"drawOri", walk.drawOri);
  setVec3f(name+"drawPos", walk.drawPos);
 
  setQuat(name+"ori", walk.ori);
//  setVec3f(name+"fallNorm", walk.fallNorm);
  
  setVec3f(name+"pos", walk.pos);
  setVec3f(name+"nuPos", walk.nuPos);

  setFloat(name+"miny", walk.miny);
  setFloat(name+"maxy", walk.maxy);
  
  setInt(name+"maxMove", walk.maxMove);
  
  setFloat(name+"vx", walk.vx);
  setFloat(name+"vy", walk.vy);
  setFloat(name+"vz", walk.vz);
  
  setFloat(name+"height", walk.height);

  
  setFloat(name+"standHeight", walk.standHeight);
  setFloat(name+"crouchHeight", walk.crouchHeight);
  setFloat(name+"rad", walk.rad);
  setFloat(name+"feetRad", walk.feetRad);

  setFloat(name+"clampExtra", walk.clampExtra);
  
  setFloat(name+"base_standHeight", walk.base_standHeight);
  setFloat(name+"base_crouchHeight", walk.base_crouchHeight);
  setFloat(name+"base_rad", walk.base_rad);
  setFloat(name+"base_feetRad", walk.base_feetRad);
  

  setInt(name+"holdCrouch", walk.holdCrouch);

  setBool(name+"canJump", walk.canJump);

  setBool(name+"onGround", walk.onGround);
  setBool(name+"clampGround", walk.clampGround);
  setBool(name+"autoCrouch", walk.autoCrouch);
  setBool(name+"wallHit", walk.wallHit);

  setBool(name+"useVator", walk.useVator);
  setBool(name+"useDoor", walk.useDoor);
  setBool(name+"smashDeco", walk.smashDeco);

  setFloat(name+"adot", walk.adot);

  setInt(name+"onSlide", walk.onSlide);
  setInt(name+"slideTime", walk.slideTime);

  setInt(name+"groundTime", walk.groundTime);

  setInt(name+"ownerid", walk.ownerid);
  setInt(name+"groundSpec", walk.groundSpec);

  setInt(name+"fallCount", walk.fallCount);

  setInt(name+"ymode", walk.ymode);

   setInt(name+"ceilmode", walk.ceilmode);

  setFloat(name+"slideSpeed", walk.slideSpeed);
  

  /*
  float feetRad;

  float vx,vy,vz;
  
  float height;
  float standHeight;
  float crouchHeight;
  
  bool holdCrouch; //key for crouch is held
  bool onGround;
  bool clampGround; //clamp to ground
  bool wallHit;
  */
}//walk5


void xSaveInfo::setScreen(std::string name , xScreen & screen)
{
  name += "_";
    setVec3f(name+"spos", screen.pos);
    setQuat(name+"sori", screen.ori);

    setFloat(name+"screenw", screen.screenw);
    setFloat(name+"screenh", screen.screenh);
    setFloat(name+"scalex", screen.scalex);
    setFloat(name+"scaley", screen.scaley);
    setFloat(name+"ratx", screen.ratx);
    setFloat(name+"raty", screen.raty);

}//setscreen


   void xSaveInfo::setDecMesh(std::string name, xDecMesh * mesh)
   {
    pugi::xml_node pn;
      if (xsSaveMode)
      {
        pn = xsInfoNode->append_child(name.c_str());
         saveDecMesh(mesh, pn);
      }
      else
      {
        pn = xsInfoNode->child(name.c_str());
          loadDecMesh(mesh, pn);
      }//endif
   
   }//setdecmesh



  //decal: decals waste a lot of tris in mem (for now)
  //not a problem memory wise but results in bigger save files
  //(a potential problem for xml)
   //update:: mdx now has decal clean
  void xSaveInfo::setMdx(std::string name, xMdx4 * mdx)
  {
    pugi::xml_node pn;
    if (xsSaveMode)
    {
      pn = xsInfoNode->append_child(name.c_str());
        saveMdx(mdx, pn);
          //pn.append_attribute("is_decal").set_value(decal?1:0); 
          pn.append_attribute("is_decal").set_value(0); 
    }
    else
    {
      pn = xsInfoNode->child(name.c_str());
        loadMdx(mdx, pn);
    }//endif
  }//writemdx
  
  
  
 
void xSaveInfo::setPath(std::string name, xPath * p)
{
  pugi::xml_node pn, vn;
  if (xsSaveMode)
  {
    setInt(name+"_num", p->numNode);

    if (p->numNode > 0)
    {
      pn = xsInfoNode->append_child((name+"_pnt").c_str());
       vn = pn.append_child(pugi::xml_node_type::node_pcdata); 
        writeVecFloat((float *)p->vecPnt, p->numNode*3, &vn);
      pn = xsInfoNode->append_child((name+"_ori").c_str());
       vn = pn.append_child(pugi::xml_node_type::node_pcdata); 
        writeVecFloat((float *)p->vecOri, p->numNode*4, &vn);        
    }//endif
  }
  else
  {
  /*
    
    pn = xsInfoNode->child(name.c_str());
    str = pn.first_child().value();
      readVecInt(str, vec, num); 
    */
    std::string str;
    int temp;
     
     setInt(name+"_num", temp);
     if(p->numNode != temp){ p->init(temp); }

      pn = xsInfoNode->child((name+"_pnt").c_str());
      str = pn.first_child().value();
      readVecFloat(str, (float*)p->vecPnt, p->numNode*3);
        
      pn = xsInfoNode->child((name+"_ori").c_str());
      str = pn.first_child().value();
      readVecFloat(str, (float*)p->vecOri, p->numNode*4);
        
  }//endif
}//setpath

  
  
  
  
  
  
  
  
  
  



static std::string getActType(xActor * a)
{ return (a->getType()).substr(6); }

//tood -- loadvecact will be different as we need to create the classes as well 
static void saveVecAct(tdVecAct * vec, pugi::xml_node & node) 
{
  xSaveInfo xs;
  pugi::xml_node pa;
  pugi::xml_node extra;
  std::string str;
  int i; int num; 
  xActor * a; 
  num = vec->size();
  
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a == 0) { continue; } //just crash?
    //if (a->dead) { continue; }

    pa = node.append_child("actor");

      str = getActType(a);
  //   printf("saving actor %s \n",str.c_str() );
        pa.append_attribute("act_type").set_value( str.c_str() );
      //special:
        pa.append_attribute("in_mgrid").set_value(a->cell==0?0:1);
       // pa.append_attribute("skin_id").set_value(a->skin);
        //pa.append_attribute("skin_name").set_value(getSurfName(a->skin).c_str());
        
      xsInfoNode = &pa;
       setActData(a, &xs);
        //saveActData(a, pa);
  
      //todo -- extra is saved by actor
    extra = pa.append_child("extra");
      xsInfoNode = &extra;
        a->setExtra(&xs);
    

  }//nexti
}//savevec





static void loadVecAct(tdVecAct * vec, pugi::xml_node & node) 
{
  xSaveInfo xs;
  pugi::xml_node pa;
  pugi::xml_node extra;
  std::string str;
  int i; int num; 
  xActor * a; 

  //at this point its assumed that vec is already cleared
   num = node.attribute("numAct").as_int(0);
   curId = node.attribute("curId").as_int(0);
    pa = node.child("actor");
  
  for (i=0;i<num;i+=1)
  {
    str = pa.attribute("act_type").as_string();
    a = createAct(str);
    if (a == 0) { printf("load warning:: unknown actor: [%s] \n", str.c_str());  }    
    if (a == 0) { a = new xActor(); } //always make one

    
    xsInfoNode = &pa;
      setActData(a, &xs);
      //loadActData(a, pa);

    //soft insert into vector and map
    //need to do before loading extras
       vec->push_back(a); mapAct[a->id] = a; 

    extra = pa.child("extra");
      xsInfoNode = &extra;
        a->setExtra(&xs);

    //reinsert into grid
      if (pa.attribute("in_mgrid").as_int(0) == 1)
      { a->putInGrid(); }

    pa = pa.next_sibling("actor");   
  }//nexti
}//loadvec




//so the idea is to save as much as possible 
//almost like restoring the memory 
//but for the map geometry data 

//static void saveGlob(pugi::xml_node & node) 



//3d meshes:: restore mode? -- call same after load or init 

//skins: fixed as long as below surfskin pointer
//so we can guess them based on that 
//surfskin -- did i bother to save the names?


void saveGame(std::string fname)
{
  pugi::xml_document doc;
  pugi::xml_node root;
  pugi::xml_node node;
  xSaveInfo xs; 
  
  //set to savemode
  xsSaveMode = true;
  
    root = doc.append_child("save");

    node = root.append_child("mapname");
     xsInfoNode =  &node;
       setMapName(&xs);
    
    node = root.append_child("global");
     xsInfoNode =  &node;
       setGlob(&xs);
/*
    node = root.append_child("hud");
     xsInfoNode =  &node;
       setHudData(&xs);

   node = root.append_child("decalid");
     xsInfoNode =  &node;
       setDecalID(&xs);
*/
    //ext 
    node = root.append_child("wpart");
      node.append_attribute("it").set_value(wpart.it);
      saveVecPart(wpart.vecPart, MAXPART, node);

       
    node = root.append_child("vecAct");
      node.append_attribute("curId").set_value(curId); //also saved in setglob
      node.append_attribute("numAct").set_value(vecAct.size());
      saveVecAct(&vecAct, node);

//  doc.save_file(fname.c_str());
  doc.save_file("tempsave.sav");

  /*
  pugi::xml_writer_mem memWrite;
  doc.save(memWrite);
  memWrite.saveFile();
  */
//  doc.save

  printf("Saved [%s] \n", fname.c_str() );

  std::string saveInfo;
  char buff[32];
  sprintf_s(buff, 32, "%02d:%02d", ((gt/60)/60), ((gt/60) % 60) );
  //saveInfo = mapName +" " + buff; // + buff + " ";
  saveInfo = mapTitle +" " + buff; // + buff + " ";
  saveInfo += " <desc> ";
  saveInfo += " " + getTime();
 // saveInfo += "\n Difficulty: dunno";
  //a hacky way to save description -- but works fine

  xwin::xwinMakeDir("save"); //in case someone deletes the savedir
  //todo -- save gametime (or date)
  xCompData xc;
    xc.loadRawFile("tempsave.sav");
    xc.compData();
    xc.saveCompFile(fname, saveInfo);

    //went with the easier option -- make and remove a temp file
    if (bDebug == false)
    { remove("tempsave.sav"); }

}//savegame



//problem -- loading actors and setting mapdir is a seperate step..
// ..  just call loadmap in this func?
void loadGame(std::string fname)
{
  pugi::xml_document doc;
  pugi::xml_parse_result result;
  pugi::xml_node root;
  pugi::xml_node node;
  xSaveInfo xs; 

  //result = doc.load_file(fname.c_str());
 // if (result.status != 0) { return; }
  printf("load start -- uncompress \n");

  xCompData xc;
    //xc.loadCompFile(fname);
    loadCompData(&xc, fname);
    if (xc.uncSize==0) { printf("uncompress error \n"); return; }
    
    result = doc.load_buffer(xc.uncBuff, xc.uncSize);
    if (result.status != 0) { printf("xml load error \n"); return; }
   

  //clear full game before load 
  //load mapdir -> reload map -> reload globals 
    
  //set to loadmode
  xsSaveMode = false;

  root = doc.child("save");
  
  printf("load mapname \n");
    node = root.child("mapname");
     xsInfoNode =  &node;
      setMapName(&xs);

  //todo -- precheck surfaces for validity 

  printf("loadmap reset \n");
 //load mapdir, skip loading actors
    //loadMap(true);
    loadGameMapWithoutActor();

  printf("load global \n");
    node = root.child("global");
     xsInfoNode =  &node;
       setGlob(&xs);

       /*
    node = root.child("hud");
     xsInfoNode =  &node;
       setHudData(&xs);
  
    node = root.child("decalid");
     xsInfoNode =  &node;
       setDecalID(&xs);
*/
  printf("load particle \n");

 //ext
  node = root.child("wpart");
    wpart.reset();
    loadVecPart(wpart.vecPart, MAXPART, node);
    wpart.it = node.attribute("it").as_int(0);
    if(wpart.it>MAXPART){wpart.it=0;}
  
//should be 0
 printf("load actors %d \n", vecAct.size() );
  node = root.child("vecAct");
    loadVecAct(&vecAct, node);
  
 printf("After game load ..  \n" );
  afterGameLoad();

  printf("Loaded [%s] \n", fname.c_str() );



}//loadgame 











