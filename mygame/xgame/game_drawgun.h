

#pragma once

//draw fps gun on screen 

//set 3d model
void selectHudGun(int i) {}

static float hudWalk = 0.0f;
static float hudBob = 0.5f;

static float hudSide = 0.0f;
static float hudUp = 0.0f;
static float hudPitch = 0.0f;
static float hudYaw = 0.0f;

static float hudFirePitch = 0.0f;

static float hudGunRoll = 0.0f; //spin gun 6.28 full spin

static float hudFront = 0.0f;

static float hudJump = 0.0f;
static float hudStrafe = 0.0f;

static int hudFireTime = 0;

static gamex::xVec3f hudRgb;

void playGunAnim(std::string aname) {}
void playUseAnim(std::string aname) {}

void resetHudGun(void) 
{
    hudWalk = 0.0f;
    hudBob = 0.5f;

    hudSide = 0.0f;
    hudUp = 0.0f;
    hudPitch = 0.0f;
    hudYaw = 0.0f;

    hudFront = 0.0f;

    hudJump = 0.0f;
    hudStrafe = 0.0f;

    hudFireTime = 0;

    hudRgb = 1.0f;

}//resethudgun

void setGameGun(xSaveInfo * xs)
{
  xs->setFloat("hudWalk",   hudWalk);
  xs->setFloat("hudBob",    hudBob);
  xs->setFloat("hudSide",   hudSide);
  xs->setFloat("hudUp",     hudUp);
  xs->setFloat("hudPitch",  hudPitch);
  xs->setFloat("hudYaw",    hudYaw);
  xs->setFloat("hudJump",   hudJump);
  xs->setFloat("hudStrafe", hudStrafe);

  xs->setFloat("hudFront",     hudFront);

  xs->setInt("hudFireTime", hudFireTime);


  xs->setFloat("hudFirePitch",  hudFirePitch);
  xs->setFloat("hudGunRoll",  hudGunRoll);

}//setgamegun



void updateGameGun(void)
{
 if (hudJump > 0.0f)
  { hudUp += hudJump; hudJump-=0.1f;if (hudJump<=0.0f){hudJump=0.0f;} }

  if (hudStrafe > 1.0f) { hudStrafe = 1.0f;}
  if (hudStrafe < -1.0f) { hudStrafe = -1.0f; }
    hudStrafe *= 0.96f;
    if (hudStrafe > -0.01f && hudStrafe < 0.01f){ hudStrafe = 0.0f; }

    hudFront *= 0.95f;

    hudFirePitch *= 0.90f;

    float ms; 
   ms = 1.0f;
   if (mvx > ms) { hudSide += (1.0f-hudSide)*0.1f; }
    else if (mvx<-ms) { hudSide += (-1.0f-hudSide)*0.1f; }
    else { hudSide += (0.0f-hudSide)*0.1f; }

    if (mvy > ms) { hudUp += (1.0f-hudUp)*0.1f; }
    else if (mvy<-ms) { hudUp += (-1.0f-hudUp)*0.1f; }
    else { hudUp += (0.0f-hudUp)*0.05f; }

//    hudGun.updateAnim();

   // hudGun.barrelRoll += hudGun.barrelSpeed;
  //  hudGun.barrelSpeed *= 0.95f;

    if (focusId > 0 || runMode > 0)
    { hudPitch += 0.1f; if (hudPitch>1.0f) {hudPitch =1.0f;} }
    else if (useWait<=0 && kickWait<=gt) { hudPitch -= 0.1f; if (hudPitch<0.0f) {hudPitch =0.0f;} }

    if (kickWait > gt)
    { hudYaw += 0.25f; if (hudYaw>1.0f) {hudYaw =1.0f;} }
    else { hudYaw -= 0.1f; if (hudYaw<0.0f) {hudYaw =0.0f;} }

  //  if (hudGun.curAnim == "putaway" && hudGun.curFrame < hudGun.endFrame){return;}
  //  if (focusId > 0 && (hudUse.curFrame < hudUse.endFrame) && hudUse.curAnim == "putaway") { hudPitch=1.0f;}
  //  if (focusId > 0 && hudPitch < 1.0f && hudUse.curAnim == "takeout") { return;}

    ms = 0.15f;
    if (hudGunRoll > 0.0f)
    { hudGunRoll -= ms; if (hudGunRoll <= 0.0f) { hudGunRoll = 0.0f; } }
    else if (hudGunRoll < 0.0f)
    { hudGunRoll += ms; if (hudGunRoll >= 0.0f) { hudGunRoll = 0.0f; } }



   float rgbax[4] = {1.0f, 1.0f, 1.0f, 1.0f };
   gamex::xVec3f rgb;
//   rgb.setValue(0.3,0.3, 1);
   rgb.setValue(1,1,1);

   if (hudFireTime <= gt)
   { getLmapRgba(camPos, rgbax); }
   else { rgb = 1.0f; }
   
    rgb.x *= rgbax[0];
    rgb.y *= rgbax[1];
    rgb.z *= rgbax[2];

   hudRgb = hudRgb + (rgb - hudRgb) * 0.25f;

   if (gt < 5) { hudRgb = rgb; } 


}//updategamegun

xMdx4 shotMesh;


//xAnimObj revoMesh;

void drawGameGun(void)
{

  xActor * a;
  a = getAct(playerId);
  if (a == 0) { return; }
  if (a->hp <= 0.0f) { return; }

  /*
  if (shotMesh.numFace<=0)
  { 
    loadMesh(&shotMesh, "data/hudgun/shotgun.mdx4");
    printf("shotgun mesh %d \n", shotMesh.numFace);
    if (shotMesh.numFace<=0)
    { shotMesh.initBox(32); }
  }//endif
*/
  xAnimObj * gunObj;
  gunObj = requestObj("revo");
  if (gunObj->mesh.numFace <= 0) { return; }

  xMdx4 * revMuzz;
  revMuzz = requestMesh("revmuzz");


  gamex::xVec3f p;
  gamex::xQuat q;

  p = camPos;
  q = camOri;

  float scale;
  float ta;
  float ms;
  scale = 1.0f;
  ms = 8.0f;
  ta = hudWalk * 0.01f;

  p += q.getSide() * cosf(ta)*(hudBob*ms)*scale * 2.0f;
  p += q.getUp() * (sinf(ta)*cosf(ta))*(hudBob*ms)*scale;
  p += q.getSide() * (hudSide * 8.0f)*scale;
  p += q.getUp() * (hudUp * -8.0f)*scale;

  p += q.getFront() * hudFront * ms * scale;


  p += q.getUp() * sinf(hudGunRoll) * -64.0f;

  q.rotPitch(hudPitch * -0.15f);
  //q.rotPitch(hudFirePitch); //nahh add this to the skeleton

    q.rotRoll(hudSide*0.05f);
    q.rotRoll(hudStrafe*0.05f);


  if (hasMultiSamp) {glEnable(GL_MULTISAMPLE_ARB);}
  glDepthRange(0,0.001);


  enableAdvLight(camPos); 
  glColor4f(hudRgb.x, hudRgb.y, hudRgb.z, 1.0f);

 // gunObj->skel.pos = p;
//  gunObj->skel.ori = q;

  //all kind of mumbojumbo
  //just to make the pistol rotate during firing

  gunObj->skel.pos = 0;
  gunObj->skel.ori.reset();

  gamex::xQuat temp;
  temp = gunObj->skel.getBone(0)->ori;
 // gunObj->skel.getBone(0)->ori.reset();
  //yaw is the patch (it helps if the model is set up correctly)
  gunObj->skel.getBone(0)->ori.rotYaw( hudFirePitch);
  gunObj->skel.getBone(0)->ori.rotYaw( hudGunRoll);
    gunObj->skel.update();

  gunObj->skel.getBone(0)->ori = temp;



     int num;
     num = gunObj->skel.numVert;
      if (num>MAXSKELVERT) { num = MAXSKELVERT; }
      gunObj->skel.applySkin(tempVert, num);
      gunObj->skel.applyNorm(tempNorm, num);

      setSkin(gunObj->mesh.skin);
       drawMesh(&gunObj->mesh,  p.x,p.y,p.z, &q, 1.0f, tempVert, tempNorm);   


/*
    setSkin(gunObj->mesh.skin);
    //drawMesh(&shotMesh, p.x,p.y,p.z, &q, 1.0f);
    drawMesh(&gunObj->mesh,  p.x,p.y,p.z, &q, 1.0f);
*/
//  disableLight();
  disableAdvLight();


  if (hudFireTime > gt && revMuzz != 0)
  {
    glEnable(GL_BLEND); 
      glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    p = camPos;
    setSkin(revMuzz->skin);
    glColor4f(1,1,1,0.5f);
    drawMesh(revMuzz, p.x,p.y,p.z,  &q, 1.0f);
  
    glDisable(GL_BLEND); 
  
  }//endif


  glDepthRange(0,1);
  if (hasMultiSamp) {glDisable(GL_MULTISAMPLE_ARB);}

}//drawgamegun




