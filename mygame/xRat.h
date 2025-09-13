
namespace xRat
{

  float ratx = 0.0f;
  float raty = 0.0f;
  float ratz = 0.0f;

  gamex::xVec3f ratNear;
  gamex::xVec3f ratFar;

  float px = 0.0f;
  float py = 0.0f;
  float pz = 0.0f;
  float rnx = 0.0f;
  float rny = 1.0f;
  float rnz = 0.0f;


  float x0 = 0.0f;
  float y0 = 0.0f;
  float z0 = 0.0f;

  float x1 = 0.0f;
  float y1 = 0.0f;
  float z1 = 0.0f;

    /*
      updateRat(camPos.x, camPos.y, camPos.z, camOri, 
        xwin::getUnivMousex(), xwin::getUnivMousey(),
        camFov, 1.33f, 1.0f, 3024.0f);
      */

  void updateRat(float ax, float ay, float az, gamex::xQuat ori, float umx, float umy,
                 float fov=90.0f, float aspect=1.33f, float nearDist=1.0f, float farDist=8192.0f)
    {
      float sx,sy,sz;    float fx,fy,fz;    float ux,uy,uz;
      float nh, nw;    float fh, fw;    float tang;  float u;
     // float x0,y0,z0;    float x1,y1,z1; 

    
      umx = umx * 2.0f- 1.0f;
      umy = umy *  -2.0f + 1.0f;

      fov *= 3.1415f / 180.0f; 
      tang = tan(fov * 0.5f);
      nh = nearDist * tang;  nw = nh * aspect; 
      fh = farDist * tang;   fw = fh * aspect;   
      
      sx = ori.getSideX();    sy = ori.getSideY();    sz = ori.getSideZ();
      fx = ori.getFrontX();   fy = ori.getFrontY();   fz = ori.getFrontZ();
      ux = ori.getUpX();      uy = ori.getUpY();      uz = ori.getUpZ();
      
      x0 = ax + (umy  * ux*nh) + (umx * sx*nw) + (nearDist * fx);
      y0 = ay + (umy  * uy*nh) + (umx * sy*nw) + (nearDist * fy);
      z0 = az + (umy  * uz*nh) + (umx * sz*nw) + (nearDist * fz);
      
      x1 = ax + (umy  * ux*fh) + (umx * sx*fw) + (farDist * fx);
      y1 = ay + (umy  * uy*fh) + (umx * sy*fw) + (farDist * fy);
      z1 = az + (umy  * uz*fh) + (umx * sz*fw) + (farDist * fz);


      ratNear.setValue(x0,y0,z0);
       ratFar.setValue(x1,y1,z1);

      float vx,vy,vz;
      float rx,ry,rz;
      vx = x1 - x0;   vy = y1 - y0;   vz = z1 - z0;
      rx = px - x0;   ry = py - y0;   rz = pz - z0;

      u = (rnx*rx + rny*ry +rnz*rz);
      if (u == 0.0f)  { return; }
      u /= (rnx*vx+rny*vy+rnz*vz);

       ratx = x0 + (x1-x0)*u;       
       raty = y0 + (y1-y0)*u;      
       ratz = z0 + (z1-z0)*u;

      //need to have an advanced plane for this


      /*
      if (y1 == y0) { y1 += 0.1f; } //div zero avoid


      //plane is at 0 and pointing up 
       u = (0.0f - y0) / (y1 - y0);

       ratx = x0 + (x1-x0)*u;       
       raty = y0 + (y1-y0)*u;      
       ratz = z0 + (z1-z0)*u;

       ratNear.setValue(x0,y0,z0);
       ratFar.setValue(x1,y1,z1);
       */
    }//updaterat

  };//xrat

  