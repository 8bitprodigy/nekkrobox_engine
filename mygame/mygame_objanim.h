

#pragma once



struct xObjAnim
{
  float startFrame;
  float endFrame;
  float animSpeed;
  bool valid; //resets to 0 (false) on vector init (so no ctor)
};//xobjanim


std::map <std::string, int> mapObjAnim;

//#define MAXOBJANIM 1024
#define MAXOBJANIM 2048
xObjAnim vecObjAnim[MAXOBJANIM] = {0};
int numObjAnim = 1; //0 is notfound




//dump all animations for debug
void debugDumpAnim(void)
{
  FILE * f;
  xObjAnim * a;  int i;
  std::map <std::string, int> ::iterator it;
  std::string str;

  printf("Dumping all animations currently loaded .. ");

  f = fopen("anim_dump.txt", "wt");
  fprintf(f, "Num anims: %d\n", numObjAnim);
  for (it = mapObjAnim.begin(); it!= mapObjAnim.end();it++)
  {
    str = it->first;
    a = &vecObjAnim[ it->second ];
    fprintf(f, "[%s]  start:[%0.2f] end:[%0.2f] speed:[%0.2f] \n",
      str.c_str(),a->startFrame,a->endFrame,a->animSpeed);  
  }//nextit
  fclose(f);

  printf("Done! \n");
  
}//dumpanim



xObjAnim * getObjAnim(std::string name)
{ return &vecObjAnim[ mapObjAnim[name] ]; }

void setObjAnim(std::string name, float start, float end, float speed)
{
  //printf("setobjanim %s %0.2f %0.2f %0.2f \n",name.c_str(), start,end,speed);
  xObjAnim * a;
  int i;
  i = mapObjAnim[name];
  if (i > 0)
  {
    //already exist
    a = &vecObjAnim[i];
     a->startFrame = start;
     a->endFrame = end;
     a->animSpeed = speed;
    return;
  }//endif

  //add new
  a = &vecObjAnim[numObjAnim];
   a->startFrame = start;
   a->endFrame = end;
   a->animSpeed = speed;
   a->valid = true;
   mapObjAnim[name] = numObjAnim;
  numObjAnim += 1; if (numObjAnim >= MAXOBJANIM) { numObjAnim = MAXOBJANIM - 1; }
}//addobjanim

