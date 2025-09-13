


#pragma once


struct xSurf
{
  int start;
  int num;
  gamex::xVec3f min, max;
  std::string skinName;
  std::string surfSpec;
  int skin;
  int spec;

  int animSkin; 

  float scrollx;
  float scrolly;
  
  float rgba[4];

  bool visible;
  bool unlit;
  bool semi;
  bool blend;

  bool additive; 

  bool alphaTest;

  bool openSky;

  bool lightAnim;


  xSurf(void);
};//xsurf 

xSurf::xSurf(void)
{ 
  start = 0; num = 0;
  skin = 0;
  spec = 0;
  visible = true;
  unlit = false;
  semi = false;
  blend = false;
  openSky = false;

  alphaTest = false;
  
  additive = false;


  lightAnim = false;

  animSkin = 0;

  rgba[0] = 1.0f;
  rgba[1] = 1.0f;
  rgba[2] = 1.0f;
  rgba[3] = 1.0f;

}//ctor 


#define MAXSURF 8192
xSurf vecSurf[MAXSURF];
int numSurf = 0;

void resetSurf(void)
{ numSurf = 0; }

xSurf * getSurf(int i)
{ if (i<0||i>=MAXSURF){ return 0;} return &vecSurf[i]; }

extern void loadXml(pugi::xml_document * doc, std::string fname);

void loadSurf(std::string fname)
{
   
   pugi::xml_document doc;
   pugi::xml_parse_result result;
   pugi::xml_node root;
   pugi::xml_node node;
   xSurf * xs;
   std::string str;

   loadXml(&doc, fname);

  root = doc.child("vecsurf");
  for (node = root.child("mesh"); node; node = node.next_sibling("mesh"))
  {
    xs = &vecSurf[numSurf];   

    xs->start = node.attribute("start").as_int(0);
    xs->num = node.attribute("num").as_int(0);
    xs->skinName = node.attribute("skin").as_string("none");

    xs->min.x = node.attribute("x0").as_float(0.0f);
    xs->min.y = node.attribute("y0").as_float(0.0f);
    xs->min.z = node.attribute("z0").as_float(0.0f);
    xs->max.x = node.attribute("x1").as_float(0.0f);
    xs->max.y = node.attribute("y1").as_float(0.0f);
    xs->max.z = node.attribute("z1").as_float(0.0f);

    xs->scrollx = node.attribute("scrollx").as_float(0.0f);
    xs->scrolly = node.attribute("scrolly").as_float(0.0f);

    str = node.attribute("spec").as_string("spec");
    //printf("specstr %s \n", str.c_str());
    xs->surfSpec = str;

    xs->animSkin = 0;

    xs->unlit = false;
    xs->semi = false;
    xs->visible = true;
    xs->blend = false;
    xs->alphaTest = false; //fix -- wasnt reset before
    xs->openSky = false;
    xs->additive = false;
    xs->rgba[0] = 1.0f;
    xs->rgba[1] = 1.0f;
    xs->rgba[2] = 1.0f;
    xs->rgba[3] = 1.0f;

    xs->spec = 0; //important -- remember to reset
 
    //semi transparent sufaces dont seem to be a good fit for posters
    //lighting breaks on them
    //decals are doubled when hit 

   // if (str.find("crack") != -1) { xs->spec = SURF_CRACK; }
    if (str.find("nocol") != -1) { xs->spec = -1; }
    else if (str.find("nobul") != -1) { xs->spec = 16; }
    if (str.find("novis") != -1) { xs->visible=false;  }
    if (str.find("unlit") != -1) { xs->unlit = true; }
    if (str.find("light") != -1) { xs->unlit = true; xs->spec |= SF_NODECAL; }

    if (str.find("semi") != -1) { xs->semi = true; xs->spec |= SF_GLASS; }
    else if (xs->skinName.find("semi") != -1) { xs->semi = true; xs->spec |= SF_GLASS; }

    if (str.find("add") != -1) { xs->additive = true;  xs->semi = true; }

    if (str.find("blend") != -1) { xs->blend = true; xs->semi = true; }
    if (str.find("rail") != -1) { xs->spec |= SF_RAIL; }
 
    //alpha test disables semi
    if (str.find("alpha") != -1) { xs->alphaTest = true; xs->semi = false; xs->blend = false; }

    //new
    if (str.find("slide") != -1) { xs->spec |= SF_SLIDE; }
    if (str.find("hardslide") != -1) { xs->spec |= SF_HARDSLIDE | SF_SLIDE; }
    if (str.find("nodecal") != -1) { xs->spec |= SF_NODECAL; }
    if (str.find("ice") != -1) { xs->spec |= SF_ICE; }
    if (str.find("mud") != -1) { xs->spec |= SF_MUD; }
    if (str.find("lava") != -1) { xs->spec |= SF_LAVA; }
    //sticky surfaces to be rail as well
    if (str.find("sticky") != -1) { xs->spec |= SF_STICKY;  xs->spec |= SF_RAIL; }

    xs->lightAnim = false;
    //if it has light in the name it gets recognised as nodecal
    if (str.find("redanim") != -1) {  xs->lightAnim = true; }

    //newnew
    if (abs(xs->scrollx)>0.01f) { xs->animSkin = 1; }
    if (abs(xs->scrolly)>0.01f) { xs->animSkin = 1; }

    if (str.find("scrollx") != -1) { xs->animSkin = 1;  xs->scrollx = 1.0f; }
    if (str.find("scrolly") != -1) { xs->animSkin = 2;  xs->scrolly = 1.0f; }
    if (str.find("swim") != -1) { xs->animSkin = 3;   xs->scrollx = 0.025f; xs->scrolly = 0.025f; }
    if (str.find("noise") != -1) { xs->animSkin = 6;   }
    if (str.find("rot") != -1) { xs->animSkin = 5;  xs->scrollx = 1.0f; }
    if (str.find("inv") != -1) { xs->scrollx *= -1.0f;  xs->scrolly *= -1.0f; }
    if (str.find("fast") != -1) {  xs->scrollx *= 3.0f;  xs->scrolly *= 3.0f; }
      
    if (xs->animSkin > 0) { xs->spec |= SF_NODECAL; }


    numSurf += 1; if (numSurf >= MAXSURF) { numSurf = MAXSURF - 1;}
  }//nextnode

  printf("loadsurf [%s] loaded surfaces: %d \n", fname.c_str(), numSurf);
  
}//loadsurf


















