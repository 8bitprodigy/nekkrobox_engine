

#pragma once



class xRock : public xTrash
{
public:
  xRock(void);
  void update(void);
  void render(void);

};//xRock

REG_ACT_FOR_LOAD(xRock)


xRock::xRock(void)
{
 wstr = "scrap";

    walk.adot=1.5f;
}//ctor
  

void 
xRock::update(void)
{ 
  float ay; ay = vy;
  xTrash::update();
   ori.ballRot(vx, vz, crad * 2.0f * scale);
    ori.normalise();

 if (walk.wallHit && ay < -1 ) 
 { 
  // playSound3Name("plank",cx,cy,cz,1.0f);
 }

}//update

 void 
 xRock::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }


   // { addShadow(id, cx,cy,cz, 8.0f, 32.0f, 0, rgba[3]);  }

    setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    if (nightView == 1) { glColor4f(0,0,0,1); }
    enableLight();
     drawMesh(mesh, cx,cy,cz, &ori, scale);
    disableLight();

 }//render