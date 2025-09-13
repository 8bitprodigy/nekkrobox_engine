

#pragma once

//switch and button

class xSwitch : public xActor
{
public:
  gamex::xQuat prevOri; //used for correcting yaw rotation
  xColOb colob; //only used for attach
public:
  xMdx4 * mesh;
  int prevOpen;
  int open;  //replace with value?
  int frame;
  int swId;
  bool buttonMode;
public:
  void setExtra(xSaveInfo * xs);

public:
  xSwitch(void);
  void init(void);

  void updateSkin(void);


  void linkToActor(xActor * a);
  void attachUpdate(int aid);
  void update(void);
  void render(void);

  void gotUsed(int uid);

  virtual void onUsed(void);

};//xSwitch

REG_ACT_FOR_LOAD(xSwitch)

xSwitch::xSwitch(void)
{
  hp = 5000;
  flags = FR_USEABLE;
  flags |= FR_NOMOVE;



  mesh = 0;

  open = 0;
  frame = 0;
  swId = 0;
 
  prevOpen = open;

  buttonMode = false;

  wname = "switch";
}//ctor




struct xSwitchMesh
{
  xMdx4 vecMesh[10];
  std::string name;
  int skin;

  xSwitchMesh(void);
  void initMesh(std::string meshName);
};//switchmesh 

xSwitchMesh::xSwitchMesh(void)
{ skin = 0; }


void 
xSwitchMesh::initMesh(std::string meshName)
{
  xMdx4 * fa;
  xMdx4 * fb;
  xColMesh * cmesh;
  float t;

  if (vecMesh[0].numVert > 0) { return; }
  
  name = meshName;

  xAnimObj * aob;
  aob = requestObj(meshName);
  if (aob->mesh.numFace > 0)
  {
    //convert a skeleton animation to lerp anim
    //(todo -- just set the mesh frames)
    
    xMdx4 tempa;
     tempa.copyMesh(&aob->mesh);

     //10 frames
      int i; int k; i = 0;
      for (t=0.0f; t<1.0f; t+=0.1f)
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
        if (i>=10) { return; }
      }//nextt

    return;
  }//endif

  fa = requestMesh(meshName+"_off");
  fb = requestMesh(meshName+"_on");

  //10 frames
  int i; int k; i = 0;
  for (t=0.0f; t<1.0f; t+=0.1f)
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
    if (i>=10) { return; }
  }//nextt
}//initmesh




#define MAX_ANIMSWITCH 16
xSwitchMesh vecSw[MAX_ANIMSWITCH];

int getSwitchId(std::string &name)
{
  int i;
  for (i=0;i<MAX_ANIMSWITCH;i+=1)
  { if (vecSw[i].name == name) { return i; } }
  return 0;
}//getswitchid

//todo -- dont return 0 under any circumstances?
static xMdx4 notFoundSw;
xMdx4 * getSwitchMesh(int sw, int frame)
{
  if (sw < 0 || sw >= MAX_ANIMSWITCH) { return &notFoundSw; }
  if (frame < 0) { frame = 0; }
  if (frame > 9) { frame = 9; }
  return &vecSw[sw].vecMesh[frame];
}//getswitchmesh

void initSwitchMesh(void)
{

  if (vecSw[0].vecMesh[0].numVert > 0) { return; }

  vecSw[0].initMesh("switch");
  vecSw[1].initMesh("button");

}//initswitch





void 
xSwitch::setExtra(xSaveInfo * xs)
{
  //xs->setMdxPtr("mesh", &mesh);
  //xs->setAnimObjPtr(wstr, &obj);
  //skin = obj->mesh.skin;

  xs->setInt("open", open);
  xs->setInt("prevOpen", prevOpen);
  xs->setInt("frame", frame);
  xs->setInt("swId", swId);

  xs->setBool("buttonMode", buttonMode);

  if (xs->isLoadMode())
  {
    initSwitchMesh();
    mesh = getSwitchMesh(swId, frame);
   // colob.colMesh = mesh->cmesh;
    updateSkin();

  }//endif

 //need to save colob pos etc
    xs->setFloat("colob_yaw", colob.yaw);
    xs->setFloat("colob_nyaw", colob.nyaw);
    xs->setVec3f("colob_pos", colob.pos);
    xs->setVec3f("colob_npos", colob.npos);
    xs->setQuat("colob_ori", colob.ori);
    xs->setQuat("colob_nori", colob.nori);
    xs->setBool("colob_bTwoSided",colob.bTwoSided);
    xs->setBool("colob_bDeskHack",colob.bDeskHack);

    xs->setQuat("prevOri", prevOri);
}//setextra


void
xSwitch::init(void)
{
  initSwitchMesh();
       
  if (wname.find("button")!=-1)
  {  buttonMode = true;  }
  else
  {
    //preload skin
    getSurfSkin(wname+"_on"); 
    getSurfSkin(wname+"_off"); 
  }

  //skin = getSurfSkin(wname+"_off"); 
  updateSkin();


  pos.setValue(cx,cy,cz);

  swId = getSwitchId(wname);
  mesh = getSwitchMesh(swId, 0);

  if (mesh == 0){dead=true;return;}

    xrad = mesh->max.x - mesh->min.x;
    yrad = mesh->max.y - mesh->min.y;
    zrad = mesh->max.z - mesh->min.z;
    xrad = xrad>yrad?xrad:yrad;
    xrad = xrad>zrad?xrad:zrad;
    xrad *= 0.5f;

    zrad=yrad = xrad;

   colob.ownerid = id;

     colob.pos.setValue(cx,cy,cz);
     colob.ori = ori;

     colob.npos = colob.pos;
     colob.nori = colob.ori;

     colob.min = mesh->min;
     colob.max = mesh->max;
     
     colob.updateMatrix(&colob.pos, &colob.ori);

     pos = colob.pos;

     putInGrid();


}//init





void 
xSwitch::gotUsed(int uid)
{

  asleep = false;

  if (buttonMode)
  { open = 1; return; }

  open = (open == 1) ?  0 : 1;


}//gotused


void 
xSwitch::updateSkin(void)
{
  if (buttonMode)
  { skin = getSurfSkin(wname+"_skin"); return; }

  if (open) { skin = getSurfSkin(wname+"_on"); }
  else { skin = getSurfSkin(wname+"_off"); }

}//updateskin



//activate after animation is finished 
void 
xSwitch::onUsed(void)
{ 
  
  //printf("onused %d -- %d  %d \n", gt, prevOpen, open);
 // if (prevOpen == open) { return; }
 // prevOpen = open;

  updateSkin();

  if (buttonMode) 
  { if (open==0){return;} open = 0; asleep = false; }

 // printf("onused x %d \n", gt);

  if (dtag == 0)
  {
    xActor * a;
    a = getAct(ownerid);
    if (a == 0) { return; }
    
    if (buttonMode) { a->gotCmd("open"); }
    else { a->gotCmd("togg"); }

    return;
  }//endif

  if (buttonMode) { sendTagMsg(dtag, id, "open"); }
  else { sendTagMsg(dtag, id, "togg"); }

}//onused


void
xSwitch::render(void)
{
   
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
   enableLight();
    drawMesh(mesh, cx,cy,cz, &ori, scale);
   disableLight();


}//render

void 
xSwitch::linkToActor(xActor * a) 
{
  asleep = false;

  xColOb * ob;
  ob = a->getColob();
  if (ob==0){return;}

   ownerid = a->id;

   ob->getLocalPos(pos.x,pos.y,pos.z, &mpos);

    gamex::xQuat tmp;
    tmp = ob->ori;
    tmp.invert();
     mori = ori;
     mori.premul(tmp);
     mori.normalise();


     rgba[0] = a->rgba[0];
     rgba[1] = a->rgba[1];
     rgba[2] = a->rgba[2];

}//linkto 

void 
xSwitch::attachUpdate(int aid)
{

  xActor * a; xColOb * ob;
     a = getAct(aid); if (a==0){return;}
     ob = a->getColob();  if (ob == 0) { return; }   

    // printf("%d linkmove %d \n",gt,id);

      gamex::xVec3f tmp;   
      gamex::xQuat wori;
      tmp = mpos;

      //update
      //because of the bizarre nature of movers
      //parent to the future position of the mover
      //update -- remember   nori   and   npos   as well
      
        ob->nori.mulVec3(tmp);
        tmp.x = ob->npos.x + tmp.x;
        tmp.y = ob->npos.y + tmp.y;
        tmp.z = ob->npos.z + tmp.z;

        wori = ob->nori;
        wori.mul(mori);
        wori.normalise();

        colob.npos = tmp;
        colob.nori = wori;
        
        if (hasFlag(FR_NOROTINHERIT)){ colob.nori = mori; }

}//attachupdate




void 
xSwitch::update(void)
{

  if (open == 1) 
  {
    frame += 1; 
    if (frame > 9) 
    { 
      frame = 9;  
      if (ownerid<=0){asleep=true;} 

      if (prevOpen != open)
      {
        prevOpen = open;
        onUsed();
      }
    
    }
  }
  else 
  { 
    frame -= 1; 
    if (frame < 0) 
    { 
      frame = 0;   
      if (ownerid<=0){asleep=true;} 
           
      if (prevOpen != open)
      {
        prevOpen = open;
        onUsed();
      }

    } 
  }//endif

  mesh = getSwitchMesh(swId, frame);
 // printf("%d sw %d  frame %d \n", gt, open, frame);
 

  if (ownerid <= 0) { return; }
  
    prevOri = colob.ori;

    colob.pos = colob.npos;    colob.ori = colob.nori;   colob.yaw = colob.nyaw;

    attachUpdate(ownerid);

    colob.updateMatrix(&colob.pos, &colob.ori);

    pos = colob.pos;
    ori = colob.ori;
    

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

}//update
