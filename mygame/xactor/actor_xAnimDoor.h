

#pragma once



//todo -- rotyaw by mover


class xAnimDoor : public xActor
{
public:
  xColOb colob; //dontsave
public:
  int open;
  int frame;
  int doorId;
  xMdx4 * mesh;
public:
  void setExtra(xSaveInfo * xs);
public:
  xAnimDoor(void);
  void init(void);
  void update(void);
  void render(void);

  void gotUsed(int uid);  
  void onBumpAdv(int aid);

  void advHit(float d, int aid, int mid);
  void onKilled(void);

public:
  bool handCol(xActor * a);

public:
  xColOb * getColob(void);

 // xColOb * getWalkColob(void);

  xMdx4 * getMesh(void);

  bool lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh);

};//xAnimDoor

REG_ACT_FOR_LOAD(xAnimDoor)




xAnimDoor::xAnimDoor(void)
{

   flags = 0;
   flags |= FR_SHOOTABLE;
  // flags |= FR_BLOCK;
   flags |= FR_MOVER;
   flags |= FR_NOMOVE; 
 //  flags |= FR_NOLIGHT;
   flags |= FR_USEABLE;

   flags |= FR_VERTANIM; //helper for decals
   //decals work but the uv is not right
  // flags |= FR_NODECAL;

   flags |= FR_BLOCKVIEW;

   hp = 10000.0f;
   armor = 10000.0f;

   open = 0; //make open global for all actors?

   doorId = 0;
   frame = 0;

  crad = 64.0f;
  zrad = xrad = yrad = 256.0f;


}//ctor

/*
xColOb * 
xAnimDoor::getWalkColob(void)
{ 
  xColMesh * ret;
  ret = mesh->wcmesh;
  if (ret==0){return 0;}
  cob.colMesh = ret;
  cob.updateMatrix(&pos, &ori);
  return &cob;
}//getwalkcolob
*/

extern gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz);

struct xDoorMesh
{
  xMdx4 vecMesh[20];
  std::string name;
  int skin;

  xDoorMesh(void);
  void initMesh(std::string doorName);
};//xdoormesh

xDoorMesh::xDoorMesh(void)
{ skin = 0; }


void 
xDoorMesh::initMesh(std::string doorName)
{
  xMdx4 tempa;
  xMdx4 tempb;
  xMdx4 * fa;
  xMdx4 * fb;
  xColMesh * cmesh;
  float t;

  if (vecMesh[0].numVert > 0) { return; }


  name = doorName;

  xAnimObj * aob;
  aob = requestObj(doorName);
  if (aob->mesh.numFace > 0)
  {
    //convert a skeleton animation to lerp anim
    //(todo -- just set the mesh frames)
    
     //dont get rid of mesh after loading
     aob->perm = true;

     tempa.copyMesh(&aob->mesh);

     //20 frames (stored in 10 frames for mesh)
      int i; int k; i = 0;
      for (t=0.0f; t<1.0f; t+=0.05f)
      {
        aob->anim.applyFrame2(t*10.0f, &aob->skel);
        aob->skel.update();
        aob->skel.applySkinMesh(&tempa, aob->mesh.numVert);
    
        vecMesh[i].copyMesh(&tempa);

        cmesh = new xColMesh();
        cmesh->initMesh(&vecMesh[i]);
        vecMesh[i].cmesh = cmesh;
        vecMesh[i].skin = aob->mesh.skin;

        i += 1;
        if (i>=20) { return; }
      }//nextt

    return;

    /*
    tempa.copyMesh(&aob->mesh);
    tempb.copyMesh(&aob->mesh);

    tempa.skin = aob->mesh.skin;

    aob->anim.applyFrame(0, &aob->skel);
    aob->skel.update();
    aob->skel.applySkinMesh(&tempa, aob->mesh.numVert);

    aob->anim.applyFrame(10, &aob->skel);
    aob->skel.update();
    aob->skel.applySkinMesh(&tempb, aob->mesh.numVert);

    fa = &tempa;
    fb = &tempb;
    */

  }
  else
  {
   fa = requestMesh(doorName+"_closed");
   fb = requestMesh(doorName+"_open");
  }

  //20 frames
  int i; int k; i = 0;
  for (t=0.0f; t<1.0f; t+=0.05f)
  {
    vecMesh[i].copyMesh(fa);

    for (k=0;k<fa->numVert;k+=1)
    {
      vecMesh[i].vecVert[k].pos =
        fa->vecVert[k].pos + 
        (fb->vecVert[k].pos - fa->vecVert[k].pos) * t;
    }//nextk


      cmesh = new xColMesh();
      cmesh->initMesh(&vecMesh[i]);
      vecMesh[i].cmesh = cmesh;
      vecMesh[i].skin = fa->skin;

    i += 1;
    if (i>=20) { return; }
  }//nextt
}//initmesh


#define MAX_ANIMDOOR 16
xDoorMesh vecDoor[MAX_ANIMDOOR];
//xMdx4 doorMesh[64];


int getDoorId(std::string &name)
{
  int i;
  for (i=0;i<MAX_ANIMDOOR;i+=1)
  { if (vecDoor[i].name == name) { return i; } }
  return 0;
}//getdoorid

//todo -- dont return 0 under any circumstances?
static xMdx4 notFoundDoor;
xMdx4 * getDoorMesh(int door, int frame)
{
  if (door < 0 || door >= MAX_ANIMDOOR) { return &notFoundDoor; }
  if (frame < 0) { frame = 0; }
  if (frame > 19) { frame = 19; }
  return &vecDoor[door].vecMesh[frame];
}//getdoormesh

void initDoorMesh(void)
{

  if (vecDoor[0].vecMesh[0].numVert > 0) { return; }

  vecDoor[0].initMesh("talldoor");
  vecDoor[1].initMesh("twindoor");
  vecDoor[2].initMesh("smalldoor");
  vecDoor[3].initMesh("reddoor");


  /*
  xMdx4 * fa;
  xMdx4 * fb;
  xColMesh * cmesh;
  float t;

  if (doorMesh[0].numVert > 0) { return; }
  
  fa = requestMesh("animdoor_closed");
  fb = requestMesh("animdoor_open");

  //20 frames
  int i; int k; i = 0;
  for (t=0.0f; t<1.0f; t+=0.05f)
  {
    doorMesh[i].copyMesh(fa);

    for (k=0;k<fa->numVert;k+=1)
    {
      doorMesh[i].vecVert[k].pos =
        fa->vecVert[k].pos + 
        (fb->vecVert[k].pos - fa->vecVert[k].pos) * t;
    }//nextk


      cmesh = new xColMesh();
      cmesh->initMesh(&doorMesh[i]);
      doorMesh[i].cmesh = cmesh;
      doorMesh[i].skin = fa->skin;

    i += 1;
    if (i>=64) { return; }
  }//nextt

  printf("numdoor frame %d \n", i);
  */

}//initdoormesh


void
xAnimDoor::init(void)
 {
   pos.setValue(cx,cy,cz);

   initDoorMesh();


   doorId = getDoorId(wname);
   mesh = getDoorMesh(doorId, 0);

   skin = mesh->skin;

   colob.colMesh = mesh->cmesh;
   colob.pos = pos;
   colob.ori = ori;  
   colob.updateMatrix(&colob.pos, &colob.ori);
   colob.ownerid = id;


   specType = ST_DOOR;
   
   if (wname.find("reddoor")!=-1)
   { 
     specType = ST_DOOR_RED;
     flags |= FR_BLOCKVIEW;
   }//enidf

  putInGrid();
 }//init


void 
xAnimDoor::setExtra(xSaveInfo * xs)
{
  //xs->setMdxPtr("mesh", &mesh);

  xs->setInt("open", open);
  xs->setInt("frame", frame);
  xs->setInt("doorId", doorId);

 //need to save colob pos etc
    xs->setFloat("colob_yaw", colob.yaw);
    xs->setFloat("colob_nyaw", colob.nyaw);
    xs->setVec3f("colob_pos", colob.pos);
    xs->setVec3f("colob_npos", colob.npos);
    xs->setQuat("colob_ori", colob.ori);
    xs->setQuat("colob_nori", colob.nori);
    xs->setBool("colob_bTwoSided",colob.bTwoSided);
    xs->setBool("colob_bDeskHack",colob.bDeskHack);

  if (xs->isLoadMode())
  {
    initDoorMesh();
    mesh = getDoorMesh(doorId, frame);
    skin = mesh->skin;

    colob.colMesh = mesh->cmesh; 
    colob.updateMatrix(&colob.pos, &colob.ori);
  }//endif


}//setextra
 

void 
xAnimDoor::update(void)
{
  if (open == 1) { frame += 1; if (frame > 19) { frame = 19;   } }
  else { frame -= 1; if (frame < 0) { frame = 0; asleep = true; } }

  //check for actors stuck in door
  if (open == 0)
  {    checkCol();  }

  if (open == 1)
  {
    wait += 1;
    if (wait >= 150)
    { wait = 0; open = 0; }
  }

   mesh = getDoorMesh(doorId, frame);
  colob.colMesh = mesh->cmesh;
  
}//update


 void 
 xAnimDoor::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
   enableLight();
    drawMesh(mesh, cx,cy,cz, &ori, scale);
   disableLight();
 }//render

void 
xAnimDoor::onBumpAdv(int aid)
{
  //if a keydoor
  //open for player on bump
  //open for monsters if get stuck
   if (specType == ST_DOOR_RED)
   {
    if (aid == playerId && hasRedKey)
    {}
    else if (frame<=0 && open == 0)
    { return; }
   }//endif

  wait = 0;
  open = 1;
  asleep = false;
}//onbump

void 
xAnimDoor::gotUsed(int uid)
{

  if (specType == ST_DOOR_RED)
  {
    if (uid != playerId) { return; }
    if (hasRedKey == false) { return; }
  }//endif 


  wait = 0;
  open = (open == 1) ? 0 : 1;

  asleep = false;

 // if (open == 1)
 // { mesh = requestMesh("animdoor3"); }
 // else
 // { mesh = requestMesh("animdoor"); }

  // cob.colMesh = mesh->cmesh;
  //remFlag(FR_MOVER);

}//gotused

void 
xAnimDoor::advHit(float d, int aid, int mid)
{ if (hp > 1000){ return; } 
  //if (hasFlag(FR_NOPDMG) && aid == playerId) { return; } 
  xActor::advHit(d,aid,mid); 
  //if (d>0 && matter == MATTER_GLASS ) {  playSound3Name("ceramic5", pos.x, pos.y, pos.z, 1.0f);   }
 // printf("mover got hit [%d] hp [%d] \n",id, int(hp));
}//advhit

void 
xAnimDoor::onKilled(void)
{

}//onkilled

xColOb * 
xAnimDoor::getColob(void) { return &colob; }
 
bool 
xAnimDoor::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
{
  gamex::xVec3f v0, v1;   
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);
  colob.lineTest(&v0, &v1, r, true, -1, (xh!=0 && xh->normHack) );
  if(xh !=0) 
  { 
    xh->t = colob.t; 
    xh->lastNorm = colob.lastNorm;
    xh->hitPos = colob.colPos;
  }
  return colob.bHit;
}//linetest


xMdx4 * 
xAnimDoor::getMesh(void) { return mesh; }



bool 
xAnimDoor::handCol(xActor * a) 
{
  if (a->hasFlag(FR_NOMOVE)) { return true;  }
  
  colob.getClosest(&a->pos, a->crad);
  if (colob.bHit) 
  {
    //printf("%d actor stuck in door %d  %d  \n",gt,id,a->id);
    open = 1; 
    return false; 
  }//endif

  return true;
}//handcol

/*
bool 
xAnimDoor::lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh)
{


 if (xh==0){ return false;}
 if (mesh == 0)
 { return false; }



 gamex::xVec3f v0, v1;
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);

   xColMdx cm; 
       cm.mdx = mesh;
       cm.pos = pos;
       cm.ori = ori;
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       cm.scale = 1.0f;
       cm.min = mesh->min;
       cm.max = mesh->max;
        cm.updateMatrix();

     float t;
       t = cm.lineTest(&v0, &v1, r, true, 999); 
       if (cm.bHit==false) { return false; }

  if (xh!=0)
  {
    xh->t = t;
    xh->mesh = 0; 
    xh->hitPos = cm.colPos;
  }//endif

  return true;
}//linetest

*/