

#pragma once


static bool animSkin_Fan = false;
static bool animSkin_Jumppad = false;
static bool animSkin_Cog = false;
static bool animSkin_Pump = false;

void initAnimSkin(void)
{
 int i;

 animSkin_Fan = false;
 animSkin_Jumppad = false;
 animSkin_Cog = false;
 animSkin_Pump = false;

  i = getSurfSkinId("fan");
  if (i != 0) { clearSkin(i); animSkin_Fan = true; }

  i = getSurfSkinId("jumppad");
  if (i != 0) { clearSkin(i); animSkin_Jumppad = true; }

  i = getSurfSkinId("coganim");
  if (i != 0) { clearSkin(i); animSkin_Cog = true; }

  i = getSurfSkinId("pumpanim");
  if (i != 0) { clearSkin(i); animSkin_Pump = true; }

}//initanimskin


static void animSurfSkin(std::string name, std::string frame)
{
 int w; int i;
  w = getSurfSkinId(name);
  i = getSurfSkin(frame);
  swapAltSkin(w, i);
}//animsurfskin




void updateAnimSkin(void)
{
  
 if (animSkin_Fan) { animSurfSkin("fan", makeStr("xfan%d",((gt/2)%5))  ); }

 if (animSkin_Jumppad) { animSurfSkin("jumppad", makeStr("jumppad%d",((gt/16)%5))  ); }

 if (animSkin_Cog) { animSurfSkin("coganim", makeStr("xcog%d",((gt/4)%5))  ); }

 static int pumpId[10] = { 0, 1, 2, 3, 4, 5, 4, 3, 2, 1 };

 if (animSkin_Pump) { animSurfSkin("pumpanim", makeStr("xpump%d", pumpId[((gt/4)%10)]  )  ); }

 //if (animSkin_Fan) { animSurfSkin("fan", makeStr("xnum%d",((gt/10)%6))  ); }

  /*
  int i; int k;
  k = gt % 6;
  i = getSurfSkin(makeStr("xfan%d",k));

  int w;
  w = getSurfSkinId("fan");
  swapAltSkin(w, i);

  printf("%d swap skin %d %d \n",gt, w ,i);
  printf("swapped %d \n",getSkinId(w) );
*/
}//updateanimskin



