

#pragma once


//xconveyor
//but animated with texture matrix 


class xAnimConveyor : public xMover
{
public:
  xAnimConveyor(void);
  void init(void);
  void gotUsed(int uid);
  void onKilled(void);
  void gotCmd(std::string str);
  void render(void);
  //void rockExplo(void);

  void onMove(void);
  void onMapStart(void);


};//xAnimConveyor

REG_ACT_FOR_LOAD(xAnimConveyor)

xAnimConveyor::xAnimConveyor(void)
{

}//ctor

void 
xAnimConveyor::onMapStart(void)
{
  xMover::onMapStart();

  /*
  //swap textures if not in the right order
  if (getSurfSkinName(vecSkin[0].skin) == "conveyor1")
  {
    vecSkin[MAXMOVSKIN-1] = vecSkin[0];
    vecSkin[0] = vecSkin[1];
    vecSkin[1] = vecSkin[MAXMOVSKIN-1];  
  }//endif
*/

}//onmapstart


void
xAnimConveyor::init(void)
{
  xMover::init();
  //printf("created deco %d \n", id);

  updateColor();
  update();

  //todo -- rotating conveyor: set this in update
//  convSpeed = ori.getFront() * 3.0f;
  convSpeed = ori.getFront() * 6.0f;

}//init

void 
xAnimConveyor::onKilled(void)
{
  xMover::onKilled();

    sendTagMsg(wtag, id, "open");


}//onkilled


void 
xAnimConveyor::onMove(void)
{
  if (ownerid > 0)
  {   
    attachUpdate(ownerid);

     convSpeed = ori.getFront() * 6.0f;
  }//endif

}//onmove




void 
xAnimConveyor::gotCmd(std::string str)
{

  //todo -- dont auto kill on command (make this toggleable somehow?)
 // if (str == "open") { wtag = "none"; kill(); return; }
//  if (hasFlag(FR_TRIGABLE)==false) { return; }

  //if (str == "open")  { goFrame(FRAME_OPEN);  open = 1;  reload= 5; return; }
}//gotcmd

void 
xAnimConveyor::gotUsed(int uid)
{

}//gotused

void 
xAnimConveyor::render(void)
{

 if (meshPtr != 0)
  {
    if (meshPtr->numSkin > 1)
    {
      glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

       float m[16];
      glEnableClientState(GL_VERTEX_ARRAY);
      glEnableClientState(GL_TEXTURE_COORD_ARRAY);
      glEnableClientState(GL_NORMAL_ARRAY);
      
      glPushMatrix();

        glTranslatef(colob.pos.x, colob.pos.y, colob.pos.z);
        colob.ori.setMatrix(m); glMultMatrixf(m); 
        glScalef(colob.scale, colob.scale, colob.scale);  

         glNormalPointer(GL_BYTE, 32, &(meshPtr->vecVert[0].rgba));  
         glTexCoordPointer(2, GL_FLOAT, 32, &(meshPtr->vecVert[0].u));
         glVertexPointer(3, GL_FLOAT, 32, &(meshPtr->vecVert[0].pos.x));

        //make sure they are in this order in the .skin file 

         float d;
        int i;
        for (i=0;i<meshPtr->numSkin;i+=1)
        {
          //of course they get switched all the time 
          //so somehow detect them .. ?
          if (i == 0)
          {
              d  = (gt+id) *0.01f * 2.0f;
              glMatrixMode(GL_TEXTURE);   glLoadIdentity();
              glTranslatef(d, 0, 0);
              glMatrixMode(GL_MODELVIEW);    
          }
          else if (i == 1)
          {
            d = (gt+id) * 3.8;
              glMatrixMode(GL_TEXTURE);   glLoadIdentity();
                 glTranslatef(-0.5f,-0.5f, 0.0f);
                   glRotatef(d, 0.0f, 0.0f, 1.0f);
                 glTranslatef(-0.5f,-0.5f, 0.0f);
              glMatrixMode(GL_MODELVIEW);    
          }//endif

          setSkin(meshPtr->vecSkin[i].skin);
           glDrawElements(GL_TRIANGLES, (meshPtr->vecSkin[i].num * 3), GL_UNSIGNED_INT, meshPtr->vecIndex+(meshPtr->vecSkin[i].start*3));
        }//nexti

          glMatrixMode(GL_TEXTURE);   glLoadIdentity();

      glMatrixMode(GL_MODELVIEW);    
      glPopMatrix();

      glDisableClientState(GL_NORMAL_ARRAY);
      glDisableClientState(GL_TEXTURE_COORD_ARRAY);
      glDisableClientState(GL_VERTEX_ARRAY);
         
      return;
    }
 } 

 xMover::render();

}//render

