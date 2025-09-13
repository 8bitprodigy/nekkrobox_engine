

#pragma once


struct xSurfProp
{
  int flags;
  bool inVisible;
  bool valid;
  bool res[2];
};//xsurfprop



std::map <std::string, int> mapSurfProp

#define MAXSURFPROP 2048
xSurfProp vecSurfProp[MAXSURFPROP] = {0};
int numSurfProp = 1; //0 is notfound

xSurfProp * getSurfProp(std::string name)
{ return &vecSurfProp[ mapSurfProp[name] ]; }

void setSurfProp(std::string name, int flag)
{
  //printf("setobjanim %s %0.2f %0.2f %0.2f \n",name.c_str(), start,end,speed);
  xSurfProp * a;
  int i;
  i = mapSurfProp[name];
  if (i > 0)
  {
    //already exist
    a = &vecObjAnim[i];
    // a->startFrame = start;
    // a->endFrame = end;
    // a->animSpeed = speed;
    return;
  }//endif

  //add new
  a = &vecObjAnim[numSurfProp];
   a->valid = true;
   
   mapSurfProp[name] = numSurfProp;
  numSurfProp += 1; if (numSurfProp >= MAXSURFPROP) { numSurfProp = MAXSURFPROP - 1; }
}//addobjanim

