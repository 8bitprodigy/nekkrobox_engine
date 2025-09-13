

#pragma once



class xDeco : public xMover
{
public:
  xDeco(void);
  void init(void);
  void gotUsed(int uid);
  void onKilled(void);
  void gotCmd(std::string str);
  void render(void);
  //void rockExplo(void);

};//xDeco

REG_ACT_FOR_LOAD(xDeco)

xDeco::xDeco(void)
{
  asleep = true;
  flags |= FR_TRIGABLE;
  flags |= FR_BLOCKVIEW;

}//ctor


void
xDeco::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  updateColor();
  update();
}//init

void 
xDeco::onKilled(void)
{

  //broken vases are removed for now
  /*
  if (isDataExist(dataDir+"test/"+wname+"_break.mdx4"))
  {
    xActor * a;
     a = new xSkelBreak();
      a->wstr = wname+"_break";
      a->ori = colob.ori;
      a->pos = colob.pos;
      a->matter = matter;
      //a->cx = pos.x;      a->cy = pos.y;      a->cz = pos.z;
     addAct(a);
      a->skin = skin;
    return; 
  }//endif
  */

  xMover::onKilled();

//    sendTagMsg(wtag, id, "open");
    sendTagMsg(dtag, id, "open");

  //rockExplo();

}//onkilled







void 
xDeco::gotCmd(std::string str)
{
  //dont need rocket launcher
  //but bullets dont work
  //update -- check armor in kick instead
//  if (str == "kick" && armor < 50) { wtag = "none"; kill(); return; }
  if (str == "kick") { wtag = 0; kill(); return; }

  if (str == "togg") { wtag = 0; kill(); return; }

  //todo -- dont auto kill on command (make this toggleable somehow?)
  if (str == "open") { wtag = 0; kill(); return; }
//  if (hasFlag(FR_TRIGABLE)==false) { return; }

  //if (str == "open")  { goFrame(FRAME_OPEN);  open = 1;  reload= 5; return; }
}//gotcmd

void 
xDeco::gotUsed(int uid)
{
  printf("%d gotused deco %d \n",gt, id);
  
  kill();
/*  
  asleep = false;
  flags = 0;
  visible = false;
*/
}//gotused

void 
xDeco::render(void)
{
  xMover::render();
/*
  xRand krand;
  int i; int num;
  gamex::xVec3f p;
  gamex::xVec3f s;
  s = colob.max - colob.min;
  setSkin(0); glColor4f(1,0,0,1);
  */
  /*
  for (i=0;i<512;i+=1)
  {
    p.x = krand.getRand()*s.x + colob.min.x + colob.pos.x;
    p.y = krand.getRand()*s.y + colob.min.y + colob.pos.y;
    p.z = krand.getRand()*s.z + colob.min.z + colob.pos.z;
    if (colob.isInside(&p))
    {
      xDraw::fillCube3(p.x,p.y,p.z, 8,8,8);
    }
  }//nexti
  */

  //make rocks at triangles but inside..?
/*
  xTri * xt;
  num =  cmesh.vecTri.size();
  colob.updateMatrix(&colob.pos, &colob.ori);
  float * raw; float rx,ry,rz;
  raw = colob.transMat.m;
  for (i=0;i<num;i+=1)
  {
    xt = cmesh.vecTri[i];
    p.x = (xt->x0 + xt->x1 + xt->x2) *0.333f;
    p.y = (xt->y0 + xt->y1 + xt->y2) *0.333f;
    p.z = (xt->z0 + xt->z1 + xt->z2) *0.333f;

    p.x += xt->nx * -16.0f;
    p.y += xt->ny * -16.0f;
    p.z += xt->nz * -16.0f;

    //get maximum size with the inside test.. ?

    //need to transform by tri matrix
    rx=p.x; ry=p.y; rz= p.z;
    p.x = raw[0] * rx + raw[1] * ry + raw[2] * rz + raw[12];
    p.y = raw[4] * rx + raw[5] * ry + raw[6] * rz + raw[13];
    p.z = raw[8] * rx + raw[9] * ry + raw[10] * rz + raw[14];

    xDraw::fillCube3(p.x,p.y,p.z, 16,16,16);
  }//nexti
  */

}//render

