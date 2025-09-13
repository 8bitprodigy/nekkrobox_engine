

#pragma once






class xFlareTest : public xGlued // xActor
{
public:
  bool result;
  float alpha;
public:
  xFlareTest(void);
  void render(void);


};//xflaretest


REG_ACT_FOR_LOAD(xFlareTest)


xFlareTest::xFlareTest(void)
{
  xrad=yrad=zrad=64.0f;

//  alpha = 1.0f;
  alpha = 0.0f;
  result = false;


}//ctor
  
void 
xFlareTest::render(void)
{
  if (isVisible(cx,cy,cz, 512.0f)==false) { alpha = 0.0f; return; }

  if (result) { alpha += 0.1f; if (alpha>1.0f){alpha=1.0f; } } 
  else { alpha -= 0.1f; if (alpha<0.0f){alpha=0.0f;} }
  xFlare * a;
   a = addFlare(cx,cy,cz,  alpha, &result);
    a->sprName = wstr;
    a->rgba[0] = rgba[0];
    a->rgba[1] = rgba[1];
    a->rgba[2] = rgba[2];
    a->mindist  = 3.0f;

    /*
  a = addFlare(cx,cy,cz,  alpha, &result);
    a->sprName = wstr;
    a->rgba[0] = 1.0f;
    a->rgba[1] = 1.0f;
    a->rgba[2] = 1.0f;
    a->mindist  = 3.0f;
    a->rad *= 0.5f;
*/

}//render
















class xLensFlare : public xGlued 
{
public:
  bool result;
  float alpha;
public:
  xLensFlare(void);
  void render(void);
};//xLensFlare

REG_ACT_FOR_LOAD(xLensFlare)

xLensFlare::xLensFlare(void)
{
  xrad=yrad=zrad=64.0f;
  alpha = 0.0f;
  result = false;
}//ctor


void 
xLensFlare::render(void)
{

          //SUN hack
          //always keep the sun the same distance from the camera
          if (cmd == 2)
          {
          
            float ax,ay,az;
            gamex::xQuat q;
            q.lookAtXYZ(cx,cy,cz, camPos.x, camPos.y, camPos.z);
            ax = camPos.x + q.getFrontX() * -13000.0f;
            ay = camPos.y + q.getFrontY() * -13000.0f;
            az = camPos.z + q.getFrontZ() * -13000.0f;

          
          

          
            //viszones: test for original coords
          
          
           //  if (isVisible(ax,ay,az, 512.0f)==false) { alpha = 0.0f; return; }
            if (isVisible(cx,cy,cz, 512.0f)==false) { alpha = 0.0f; return; }
            if (result) { alpha += 0.1f; if (alpha>1.0f){alpha=1.0f; } } 
            else { alpha -= 0.1f; if (alpha<0.0f){alpha=0.0f;} }
              xFlare * a;
                a = addFlare(ax,ay,az,  alpha, &result);
                a->spec = cmd;
                a->sprName = wstr;
                a->rgba[0] = rgba[0];
                a->rgba[1] = rgba[1];
                a->rgba[2] = rgba[2];


                /*
             //white spot
               xBatch * xb;
                 xb = batchSprite(getSpr("zflare"),1,ax,ay,az, 1024.0f+512.0f, 0.0f); 
                 xb->alpha = 1.0f; // alpha;    
                */
           

            return;
          }//endif


//  if (isVisible(cx,cy,cz, yrad)==false) { alpha = 0.0f; return; }
   if (isVisible(cx,cy,cz, 512.0f)==false) { alpha = 0.0f; return; }

  if (result) { alpha += 0.1f; if (alpha>1.0f){alpha=1.0f; } } 
  else { alpha -= 0.1f; if (alpha<0.0f){alpha=0.0f;} }
  xFlare * a;
  a = addFlare(cx,cy,cz,  alpha, &result);
  a->spec = cmd;
  a->sprName = wstr;
  a->rgba[0] = rgba[0];
  a->rgba[1] = rgba[1];
  a->rgba[2] = rgba[2];
  a->mindist  = 3.0f;

   if (cmd == 1) //lensflare
  { a->mindist = 256.0f; }

   /*
  if (cmd == 1)
  {
   xBatch * xb;
   xb = batchSprite(getSpr("nuspark"),1,cx,cy,cz,128.0f, 0.0f); 
   xb->alpha = alpha;
  }//endif
*/
 
   /*
  //always have a white spot for any sun
  if (cmd == 2)
  {
    //512 is perfect .. but lets make it bigger
   xBatch * xb;
   xb = batchSprite(getSpr("zflare"),1,cx,cy,cz, 768.0f, 0.0f); 
   xb->alpha = alpha;
  }//endif
*/
}//render

