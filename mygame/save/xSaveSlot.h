

#pragma once


//16x 256x256 screenshots.. 16 max slots

//savescreenshot on next frame
int savePicSlot = -1;

#define MAXSAVESLOT 8
static bool saveExist[MAXSAVESLOT] = {0};
static std::string saveName[MAXSAVESLOT];
static std::string saveDesc[MAXSAVESLOT];

bool getSlotFree(int i)
{
  return saveExist[i] == false;
}//getslotfree

bool getSlotUsed(int i)
{ return saveExist[i]; }

//todo -- only refresh screenshot on save
std::string getSaveSlotName(int i)
{
  char buff[32]; 
  sprintf_s(buff, 32, "save/slot%d.sav", i);
  return buff;
}//getsaveslot

std::string getSavePicName(int i)
{
  char buff[32]; 
  sprintf_s(buff, 32, "save/slot%d.png", i);
  return buff;
}//getsaveslot

void loadSaveSlot(void)
{
  FILE * f;  int i;
  char buff[256]; //same size as compdata buffinfo
  for (i=0;i<MAXSAVESLOT;i+=1)
  {
   sprintf(buff, "save/slot%d.sav", i);
   f = fopen(buff, "rb");
   if (f == 0) { saveExist[i] = false; saveName[i]="empty"; continue;}
   saveExist[i] = true;
    fread(buff, 256, 1, f);
    saveName[i] = buff;
   fclose(f);   

   int k;
   k = saveName[i].find("<desc>");
   saveDesc[i] = saveName[i].substr(k+6);
   saveName[i] = saveName[i].substr(0, k);
  }//nexti
}//refreshslot



/*
 if (savePrompt > 0) { xMenu::btnDisabled = 1; }
         ax = 160-16; ay = 48;
         for (i=0;i<MAXSAVESLOT;i+=1)
         { 
           //quicksave is slot 0
           xMenu::drawBtn(500+i, ax,ay, 160, 16, saveName[i], 4); ay+=20;
           if (i == 0) { ay += 16; }
           if (savePrompt == 0 &&  xMenu::btnOver== 500+i)
           { if (getSlotFree(i)) { saveSkin = 0; saveOver = -1; } 
              else { saveSkin = 110 + i; saveOver = i; } }

           if (savePrompt == 0 &&  xMenu::btnPush == 500+i)
           { 
             if (menuState == 70)
             {
               if ( getSlotFree(i) )
               { 
               //todo -- popup if they want to save
                 saveGame(getSaveSlotName(i) );
                 savePicSlot = i;
                 refreshSlot();
                // menuState = 0;
                 setMessage("GAME SAVED", 80);
               }
               else
               {
                 savePrompt = 1;
                 promptSlot = i;
               }
             }
             else if (  getSlotFree(i) == false )
             {
              //popup if ingame
                   if (bDemo == true)
                   { loadGame(getSaveSlotName(i));  menuState = 0;  setMessage("GAME LOADED", 80); }
                   else
                   { savePrompt = 2;  promptSlot = i; }
             }//endif2
           }//endif

         }//nexti
         //{ xMenu::drawBtn(5+i, ax,ay, 160, 16, "-- SLOT --"); ay+=20; }

         ax=48; ax=16;ay=210;
        xMenu::drawBtn(5, ax,ay, 80, 24, "Back"); 
        if (xMenu::btnPush == 5) {menuState = 1;   } 
        xMenu::btnDisabled = 0;

           if (savePrompt == 1 || savePrompt == 2)
            {
              setSkin(0); glColor4f(0,0,0,0.85f);
                xDraw::fillRect(32,32, 256,96);
                glColor3f(1,1,1);

               ax = 160-80-16; ay = 92;
               if (savePrompt == 2 )
               { writeStr(ax-32+40,ay-32-16, "Are you sure you want\n to end your game? "); }
               else  if (savePrompt == 1 )
               { writeStr(ax-32+40,ay-32-16, "Are you sure you want\n to overwrite this save? "); }

                xMenu::btnSpr = getSprite("button2");
                { xMenu::drawBtn(savePrompt == 2 ? 99 : 98, ax,ay, 64, 16, "Yes"); }
              
                xMenu::drawBtn(88, ax+80+32,ay, 64, 16, "No");
                if (xMenu::btnPush == 99)  { loadGame(getSaveSlotName(promptSlot));  savePrompt=0;  menuState = 0; setMessage("GAME LOADED", 80); }
                if (xMenu::btnPush == 98)  
                { saveGame(getSaveSlotName(promptSlot) );
                  savePicSlot = promptSlot;
                  savePrompt=0; // menuState = 0;
                  setMessage("GAME SAVED", 80); }
                  refreshSlot();
                if (xMenu::btnPush == 88)  { savePrompt = 0; promptSlot = 0; }
            }//endif

      }
*/