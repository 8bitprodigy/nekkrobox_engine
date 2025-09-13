
#pragma once



namespace xRipple
{

  struct rVert
  {
    float x0, y0, z0;
    float u0, v0;
    float u1, v1;
    unsigned int rgba;
  };//rvert

//  rVert vecVert[4096];
//  int   vecFace[4096];
  rVert vecVert[8192];
  int   vecFace[8192*3];
  float cw = 32.0f;
  float ch = 32.0f;
  int mw = 16;
  int mh = 16;
  int numFace = 0;
  int numVert = 0;

 // float scrw = 640.0f;
 // float scrh = 480.0f;
 // float scrw = 512.0f;
 // float scrh = 512.0f;
   
  float scrw = 512.0f;
  float scrh = 480.0f+16.0f; //480 is full but need to remove bottom

  void init(void)
  {  
    mw=mh=19;  //722 400 

    mw = 30;
    mh = 30;

    mw = 64;
    mh = 64;

    mw=mh=32;
 
    //30 30   1800 961
    //numface  30*30*2 
    //numvert (30+1)*(30+1)

    //not accurate then i guess.. 
    //64*64*2   8192
    //65*65     4225

    //highest
    //1 + k + (mw+1) + yt; 
    //1 + 63 + (64+1) + yt
    //yt = (64+1) * 63
//still checks out..   
    /*
4095
64
+64
4224
*/

  
   // mw=mh=21; //882 804
    //mw=mh=25; //1250 76
    //mw = 30;
    //mh=30;

    if (mw<4) {mw=4;}
    if (mh<4) {mh=4;}
    if (mw > 64) {mw=64;}
    if (mh > 64) {mh=64;}

    //todo -- screenw, screenh
    cw = (scrw) / (float) mw;
    ch = (scrh) / (float) mh;
    //ch += 1.0f; //hack to eliminate error on bottom



    int i, k, yt; int w;
    w = 0;
     for (i = 0; i < mh; i+=1)
     {
      yt = i*(mw+1);            
      for (k = 0; k < mw; k+=1)
      {
        vecFace[w]   = 0 + k + yt; vecFace[w+1] = 0 + k + (mw+1) + yt; vecFace[w+2] = 1 + k + yt;               
        vecFace[w+3] = 1 + k + yt; vecFace[w+4] = 0 + k + (mw+1) + yt; vecFace[w+5] = 1 + k + (mw+1) + yt; 
        w+=6;      
       }//nextk
     }//nexti
     numFace = w/3; // mw*mh*2;
     numVert = (mw+1)*(mh+1);
     printf("xripple %d %d \n", numFace, numVert);
  }//init
  
//extern bool isKeyDown(int k);



  void update(float gt, float xw=5.0f, float yw=7.0f)
  {
    if (numFace == 0) { init(); }

    rVert* a;
    int i, k, yt; int w; int num;
    float u, v;

    u = gt * 0.04f;    
    v = gt * 0.02f + 0.043;   

    u *= 0.5f;
    v *= 0.75f;
 
    w = 0;  //vertex counter
    for (i = 0; i < (mh+1); i+=1)
     {
      yt = i*(mw+1);               
      for (k = 0; k < (mw+1); k+=1)
      {
          a = &(vecVert[w]);  w+=1;  
          
          a->x0 = k * cw;
          a->y0 = i * ch;
          a->z0 = 0.0f;
        
          a->u0 = (float)k / (float) mw;
          a->v0 = (float)i / (float) (mh-1);   
          a->v0 = 1.0f - a->v0;

        {
          //if (k >0 && k <mw)   { a->x0 += (sin(u)+sin(u*1.63f+1.83f))*xw ; u+=xp; }
          if (k >0  && k <mw)  
          { 
           
           // a->x0 += sin(u) * 5.0f;
            a->x0 += sin(u) * xw;
            u += 0.03f;
          
          }
          if (i > 0 && i < mh-1) 
          { 
//            a->y0 += (sin(v)*sin(v)) * 13.0f;
           // a->y0 += sin(v) * 7.0f;
            a->y0 += sin(v) * yw;
            v += 0.75f;
           // a->y0 += (cos(v)+cos(v*1.27f+0.78f)+cos(v*1.37f+1.53f))*yw;
           // v+=yp;
          }   
        }   
       }//nextk
     }//nexti
  }//update
  
  
  void render(void)
  {
    if (numFace == 0) { return; }
    //printf("render numindex %d  numvert %d", numFace*3, numVert);


    glPushMatrix();
    //glScalef(0.5,0.5, 1.0);

    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
     glTexCoordPointer(2, GL_FLOAT, 32, &(vecVert[0].u0));
     //vertex should be last
       glVertexPointer(3, GL_FLOAT, 32, &(vecVert[0].x0));   

      glDrawElements(GL_TRIANGLES, numFace*3, GL_UNSIGNED_INT, vecFace); 

    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL_VERTEX_ARRAY);

    glPopMatrix();
  }//render
  
/*
      public function update(gt:Number, xw:Number=5, yw:Number=7):void
    { 
       var num:int;            var i:int;           var k:int;            var yt:int;
       var w:int;      var u:Number;           var v:Number;
       u = gt * 0.1;     v = gt * 0.1 + 0.043;      w = 0;
       
       for (i = 0; i < (mh+1); i++)
       {
        yt = i*(mw+1);            
        for (k = 0; k < (mw+1); k++)
        {
            vecVert2[w] = k*cw + tx;    vecVert2[w+1] = i*ch + ty;
            
            if (k >0 && k <mw)  { vecVert2[w] += Math.sin(u)*xw; u+=0.2; }
            if (i > 0 && i < mh) { vecVert2[w+1] += Math.cos(v)*yw; v+=0.7; }
             
            vecUv[w] = k / mw; //+ (Math.sin(gt * 0.03) * Math.cos(gt * 0.03)) * 0.07;
            vecUv[w + 1] = i / mh;// + (Math.sin(gt * 0.03 + 1.57) * Math.cos(gt * 0.03)) * 0.07;    
            w+=2;
        }//nextk
       }//nexti 
    }//update
    */

};//xripple


