

#pragma once

//include before everything else in mygame.cpp


// *** reserved skin data ***

#define SKIN_NONE     0         //1x1 pixel white texture
#define SKIN_CONFONT  2         //console font

#define SKIN_BIGFONT  3         //hud font

#define WATERSKIN 5
#define SKIN_WATER 5         //water animation 

#define SKIN_DYNSHADOW 14       //dynamic shadow
#define SKIN_LIGHTMAP 16
#define SKIN_LIGHTMAP_ALT 17

#define SKIN_LIGHTPHONG  19   //light decal on wall
#define SKIN_BLOODSPLAT  20   //blood decal on wall
#define SKIN_CRATER      21   //rocket explosion decal

#define SKIN_GLASSCRACK  23
#define SKIN_DECAL       24   //generic black decal on wall
#define SKIN_WAVE        25
#define SKIN_CLOUD       26

#define SKIN_CROSSHAIR 29
#define SKIN_SNIPEVIEW 30
#define SKIN_NIGHTVIEW 31
#define SKIN_SHADOW    32    //round black shadow on ground
#define SKIN_SPARK     33

#define SKIN_SKYMESH   43

#define SKIN_SKYBOX0   44
#define SKIN_SKYBOX1   45
#define SKIN_SKYBOX2   46
#define SKIN_SKYBOX3   47
#define SKIN_SKYBOX4   48
#define SKIN_SKYBOX5   49

#define SKIN_OUTLINE    50   //sphere map outline texture
#define SKIN_FLESHHIT   51   //decal for bullethole on flesh
#define SKIN_BULLETHOLE 52   //bullethole on wall

#define SKIN_SMUDGE  53    //cant remember what this one is for 

#define SKIN_ROACHWING0  55
#define SKIN_ROACHWING1  56
#define SKIN_ROACHWING2  57

#define SKIN_MOVEROUTLINE 80
#define SKIN_EXPLO        81  //explosion cloud
#define SKIN_BLOODDROP    82  //white smudge

#define SKIN_SMOKETRAIL 83
#define SKIN_LASERGLOW  84 

#define SKIN_SPHEREMAP 85
#define SKIN_ICESPHERE 86
#define SKIN_ARROW     87
#define SKIN_OUTLINENIGHT 88
#define SKIN_FTEST        89
#define SKIN_GIBSKIN      90
#define SKIN_MUZZLE       91
#define SKIN_ICE          92
#define SKIN_ZOOMFX       93 

#define SKIN_REDALERT     94 

#define SKIN_CLOUDSKY     95


#define SKIN_TITLE         97
#define SKIN_TITLEBACK     98


#define WSKINSTART 200   
#define WSKINNUM  16

#define WNOISESTART 217   
#define WNOISENUM  8


#define SKIN_SPRITE_START       256 

//map/xsurfskin.h
//#define SURFSKINSTART 4096
//#define MAXSURFSKIN 8192


// gamex/xSkin.cpp
//#define MAXSKIN 16384

// ***  CHUNK ANIM ***

#define ANM_FLAME  0     //flame
#define ANM_SMOKE  1     //smoke
#define ANM_EXPLO  2     //explosion
#define ANM_BLOOD  3     //animated blood
#define ANM_CRUNK  4     //wall debris
#define ANM_SHELL  5     //bullet shell
#define ANM_FEXPLO 6     //fireball explosion
#define ANM_SPLAT  7     //splat




// ***   ACTOR FLAGS   ***


//todo -- clean these up -- some of them are unused or mover only (or not needed etc)

#define  FR_USEDOOR    (1<<10)  //replaced with xwalk usedoor boolean
#define  FR_DONTPUSH   (1<<10)  //same int as usedoor but only for movers
#define  FR_USEABLE    (1<<11)
//#define  FR_USABLE    (1<<11) //when all else fails
#define  FR_EXPLOABLE  (1<<12)
#define  FR_NOEXPLO    (1<<13) //gib explosion immunity
#define  FR_SOFTCRUSHER    (1<<14)  //mover only  (also needs to be cruher)
#define  FR_MINIBLOCK  (1<<15)
#define  FR_CRUSHER    (1<<16)  //mover only 
#define  FR_HELDABLE   (1<<17) 

#define  FR_TOUCHABLE  (1<<18)
#define  FR_BLOCKAIM   (1<<19)
//#define FR_BLOCKVIEW  (1<<20) //xactor.h
#define  FR_HURTTOUCH  (1<<21)
#define  FR_NOLIGHT    (1<<22)  //for movers only
#define  FR_NOPDMG     (1<<23)  //ignore damage from player (mover only)
#define  FR_WAKEABLE   (1<<24)
#define  FR_NOROTINHERIT (1<<25)  //only for movers -- dont inherit rotation from parent
#define  FR_PUSHABLE  (1<<26)
//#define  FR_NOROCKET  (1<<27) //dont get hit by rockets (used for dead bodies)
#define  FR_KNOCKABLE  (1<<27)
#define  FR_DOOR       (1<<28) //dont turn back for enemies
#define  FR_VERTANIM    (1<<29) //vert anim for decals





// ***   ACTOR SPECTYPE   ***


//#define ST_TRIG    16
#define ST_WARP    32
#define ST_WARP_MONSTONLY    33
#define ST_TELEPORT 35
#define ST_LADDER  64
#define ST_JUMPPAD  80
#define ST_FLAGSWITCH 100
#define ST_FLAGSWITCH_0 100
#define ST_FLAGSWITCH_1 101
#define ST_REACTDOOR    303

#define ST_BEAST     313
#define ST_HIDDEN    350
#define ST_MARKER    399



#define ST_DOOR       500

#define ST_DOOR_RED   501
#define ST_DOOR_BLUE  502
#define ST_DOOR_GREEN 503

#define ST_REDKEY     601
#define ST_BLUEKEY    602
#define ST_GREENKEY   603


#define ST_FPSMOVE  700

//triggers 800-899
#define ST_TRIG         800
#define ST_MULTITRIG    801
#define ST_TRIGOVER     810
#define ST_TRIGONCE     830
#define ST_TRIGSOUND    835
#define ST_TRIGSCRIPT   850
#define ST_TRIGSCRIPT_MULTI   851
#define ST_TRIGEND      899


#define ST_BOXMOVER    1000

#define ST_LIFT        1100  //hack -- need to sync with xWalk5

#define ST_STANDUSE    1500

#define ST_CHAIR       2000



#define ST_SCREEN      3000

#define ST_OBJDECAL    5315
#define ST_SKELDECAL   5315 //haxx -- for now the same as objdecal
#define ST_BODY        5700  //resurrectable stiff 
#define ST_STIFF       5701

#define ST_RHINO       7000
#define ST_AKIMBOMAN   7001
#define ST_EGG         7003

#define ST_KICK   15000
#define ST_PIPEHIT   15001

#define ST_LAVA   18000

#define ST_BOULDER   30000

