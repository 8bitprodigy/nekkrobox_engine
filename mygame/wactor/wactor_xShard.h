

#pragma once


//meshShatter(meshPtr, colob.transMat.m, skin);


class xShard : public xActor
{
public:
  xTri tri;

public:
  void setExtra(xSaveInfo * xs);

public:
  xShard(void);

  void init(void);
  void update(void);
  void render(void);

public:
   void onPush(float ax, float ay, float az);
   void onYawPush(float yp);

   void breakHalf(void);

};//xshard

REG_ACT_FOR_LOAD(xShard)

void
xShard::setExtra(xSaveInfo * xs) 
    {
      xs->setFloat("trix0", tri.x0);
      xs->setFloat("trix1", tri.x1);
      xs->setFloat("trix2", tri.x2);
      xs->setFloat("triy0", tri.y0);
      xs->setFloat("triy1", tri.y1);
      xs->setFloat("triy2", tri.y2);
      xs->setFloat("triz0", tri.z0);
      xs->setFloat("triz1", tri.z1);
      xs->setFloat("triz2", tri.z2);
      xs->setFloat("trinx", tri.nx);
      xs->setFloat("triny", tri.ny);
      xs->setFloat("trinz", tri.nz);
      xs->setFloat("triu0", tri.u0);
      xs->setFloat("triu1", tri.u1);
      xs->setFloat("triu2", tri.u2);
      xs->setFloat("triv0", tri.v0);
      xs->setFloat("triv1", tri.v1);
      xs->setFloat("triv2", tri.v2);

    }//setextra


xShard::xShard(void)
    {
      hp = 100.0f;
      //drawPass = 1;
      drawPass = 2;
    }//ctor


void 
xShard::onPush(float ax, float ay, float az)
{
  cx = ax; cy = ay; cz = az;
}//onpush
  
void 
xShard::onYawPush(float yp)
{
  ori.rotYaw(yp);
}//onyawpush

void 
xShard::breakHalf(void)
{
  gamex::xVec3f v0, v1, v2;
//  gamex::xVec3f e0, e1, e2;
  v0.setValue(tri.x0, tri.y0, tri.z0);
  v1.setValue(tri.x1, tri.y1, tri.z1);
  v2.setValue(tri.x2, tri.y2, tri.z2);

  //todo -- need to transform
  //by current transform too 

//for now always break in with certain verts
//but for later select longest edge 
  gamex::xVec3f * w0;
  gamex::xVec3f * w1;
  gamex::xVec3f * w2;
  w0 = &v0;
  w1 = &v1;
  w2 = &v2;

  // 0  ---3 ---- 1
  //  \    |      /
  //       2
  //0 3 2
  //3 1 2


  //3
  gamex::xVec3f k0;
  k0 = *w0 + (*w1 - *w0) * 0.5f;


  xShard * a;
  a = new xShard();
   a->reload = reload + 1;
   a->tri = tri;
   a->tri.x1 = k0.x;
   a->tri.y1 = k0.y;
   a->tri.z1 = k0.z;
  addAct(a); 



}//breakhalf



void
xShard::init(void)
    {
      cx = (tri.x0 + tri.x1 + tri.x2) * 0.333f;
      cy = (tri.y0 + tri.y1 + tri.y2) * 0.333f;
      cz = (tri.z0 + tri.z1 + tri.z2) * 0.333f;
      tri.x0 -= cx; tri.x1 -= cx; tri.x2 -=cx;
      tri.y0 -= cy; tri.y1 -= cy; tri.y2 -=cy;
      tri.z0 -= cz; tri.z1 -= cz; tri.z2 -=cz;

      //printf("new shard [%0.2f][%0.2f][%0.2f] \n", cx,cy,cz);

     // rgba[0] = mrand.getRand();
     // rgba[1] = mrand.getRand();
     // rgba[2] = mrand.getRand();

      float ms; ms = 4.0f;
      vx = tri.nx*ms;
      vy = tri.ny*ms; 
      vz = tri.nz*ms;

      vy += mrand.getRand()*2;
      vx += mrand.getRand2();
      vz += mrand.getRand2();

      xrad=yrad=zrad= 32.0f;

       hp = 1.0f + mrand.getRand()*4.5f;
    }//init

void 
xShard::update(void)
    {
      hp -= 0.03f; if (hp<=0) { dead=true; return; }

      float ms; 
      vy-=0.2f;      ms=0.99f; vx*=ms; vy*=ms; vz*=ms;

      wallhit = 0;
      checkCol(); 
      bounceMove(this, xrad);

      if (wallhit > 0)   
      { 
        if (false)
        if (vy > 3.0f)
        {
          if (reload < 2)
          { 
            breakHalf(); 
            dead =true;
            return; 
          } 
          //playSound3Name("glassfall", cx,cy,cz, 1.0f);
        }
      
        ms=0.5f; vx*=ms; vy*=ms; vz*=ms; 
      
      }//endif

      ori.rotYaw(vx*0.01f);
      ori.rotPitch(vz*0.01f);

      pos.setValue(cx,cy,cz);
    
      putInGrid();
    }//update

void 
xShard::render(void)
    {

      //if (drawPass != PASS_GLASS) { setSkin(skin); }
      // todo -- flag to draw entity in semi transparent pass?

      //todo -- use cubemapping
      //warning -- triangles use the lightmap uv
        //doesnt seem to do well with cubemap (its just a grey triangle)
       //maybe its because of the lightmap?
     // setSkin(skin);
      setSkin(skin);
      glColor4f(rgba[0],rgba[1],rgba[2], hp>0.5f?0.5f:hp);

      float m[16];

      glPushMatrix();
        glTranslatef(cx,cy,cz);
          ori.setMatrix(m); 
          glMultMatrixf(m);

        glBegin(GL_TRIANGLES);
        glNormal3f(tri.nx, tri.ny, tri.nz);
        glTexCoord2f(tri.u0, tri.v0);
          glVertex3f(tri.x0, tri.y0, tri.z0);
        glNormal3f(tri.nx, tri.ny, tri.nz+0.3f);
        glTexCoord2f(tri.u1, tri.v1);
          glVertex3f(tri.x1, tri.y1, tri.z1);
        glNormal3f(tri.nx, tri.ny+0.3f, tri.nz);
        glTexCoord2f(tri.u2, tri.v2);
          glVertex3f(tri.x2, tri.y2, tri.z2);

        glNormal3f(-tri.nx, -tri.ny, -tri.nz);
        //didnt feel like changing culling setting so draw backfaced too
        glTexCoord2f(tri.u0, tri.v0);
          glVertex3f(tri.x0, tri.y0, tri.z0);
        glNormal3f(-tri.nx, -tri.ny, -tri.nz);
        glTexCoord2f(tri.u2, tri.v2);
          glVertex3f(tri.x2, tri.y2, tri.z2);
        glNormal3f(-tri.nx, -tri.ny-0.3f, -tri.nz-0.3f);
        glTexCoord2f(tri.u1, tri.v1);
          glVertex3f(tri.x1, tri.y1, tri.z1);

        glEnd();

      glPopMatrix();
    }//render
 

static inline xShard * addShard(xTri * tri, int skin, bool cube)
{
  xShard * a;
   a = new xShard();
    a->tri = *tri;
    a->skin = skin;
//    if (cube == false) { a->drawPass = PASS_TRANSP; }
  addAct(a);
  return a;
}//addshard


void meshShatter(xMdx4 * mesh, float * m, int skin, float rc, float gc, float bc)
{
  xActor * a;
  int i, num; xTri temp;
  mVertx * mv;
  num = mesh->numFace * 3; //get from param?
  //(limit faces? option to use lod indices?)

  //todo -- add vertex color support

  printf("meshshatter %d %d \n", gt, num);

  for (i=0;i<num;i+=3)
  {
    mv = &mesh->vecVert[mesh->vecIndex[i]];
    temp.u0 = mv->u; 
    temp.v0 = mv->v;
    temp.x0 = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
    temp.y0 = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
    temp.z0 = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+1]];
    temp.u1 = mv->u; 
    temp.v1 = mv->v;
    temp.x1 = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
    temp.y1 = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
    temp.z1 = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    mv = &mesh->vecVert[mesh->vecIndex[i+2]];
    temp.u2 = mv->u; 
    temp.v2 = mv->v;
    temp.x2 = m[0] * mv->pos.x  + m[4] * mv->pos.y  + m[8]  *  mv->pos.z  + m[12];
    temp.y2 = m[1] * mv->pos.x  + m[5] * mv->pos.y  + m[9]  *  mv->pos.z  + m[13];
    temp.z2 = m[2] * mv->pos.x  + m[6] * mv->pos.y  + m[10] *  mv->pos.z  + m[14];

    temp.calcNormal();
    a = addShard(&temp, skin, false);
    a->rgba[0] = rc;
    a->rgba[1] = gc;
    a->rgba[2] = bc; 
     a->vx = mrand.getRand2() * 8.0f;
     a->vy = mrand.getRand2() * 8.0f;
     a->vz = mrand.getRand2() * 8.0f;

  }//nexti  
}//meshshatter




