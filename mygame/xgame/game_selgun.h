
#pragma once



void handSelectGun(void)
{

  static int * vecGun[10]  = { 
    &k_gun0,    &k_gun1,    &k_gun2,    &k_gun3,    &k_gun4,
    &k_gun5,    &k_gun6,    &k_gun7,    &k_gun8,    &k_gun9 }; 

  static int * vecGunAlt[10]  = { 
    &alt_k_gun0,    &alt_k_gun1,    &alt_k_gun2,    &alt_k_gun3,    &alt_k_gun4,
    &alt_k_gun5,    &alt_k_gun6,    &alt_k_gun7,    &alt_k_gun8,    &alt_k_gun9 }; 


  if (bDemo) { return; }

  if (keyAltFire) { return; }  
  if ((conMode == 0 && menuMode == 0) == false) { return; }

  //only 1 gun for necrobox
  return;

  int i; int k; 
  for (i=0;i<10;i+=1)
  { 
    if (isKeyPress(*vecGun[i]) || isKeyPress(*vecGunAlt[i]))
    {
      selGun = i;
    }
  }

}//handselectgun

