

#pragma once


//fake dynamic light done with decals
//only for walls


static xCutMan cutMan;
static xMdx4 lightMesh;

//mygame\bizt\w36_decal_addlight.h

class xLight : public xActor
{
public:
  xMdx4 * mesh;
  
public:
  xLight(void);
  void init(void);
  void update(void);
  void render(void);
  
};//xlight
  
REG_ACT_FOR_LOAD(xLight)
  
  xLight::xLight(void)
  {
    //drawPass = DP_DECAL; //1; // PASS_DECAL;
    drawPass = DP_LIGHTDECAL;
    //drawPass = 0;
    rgba[3] = 0.5f;
    xrad = 256;
    yrad=zrad=xrad;
    na = 8.0f;
   // mz = 0.003f;
   // skin = 0; 
    skin = 19;

    if (lightMesh.numFace <= 0)
    {lightMesh.initEmpty(512); }
    mesh = &lightMesh;
  }//ctor


  void 
  xLight::init(void)
  {
  
    yrad=zrad=xrad;
    crad = xrad;

    xActor * a;
    a = getAct(ownerid);
    if (a!=0) {  cx = a->cx;    cy = a->cy;    cz = a->cz; }
    //hack -- no pos set and has no owner
    if (a == 0 && ownerid > 0 && getMagx3(cx-0.0f,cy-0.0f,cz-0.0f)-1.0f){ dead=true; return; }
  }//init


  void 
  xLight::update(void)
  {
   // if (ownerid <= 0) { return; }
    
    xActor * a;
    a = getAct(ownerid);
   
    crad += (xrad - crad) *0.1f;

    if (a == 0)
    { 
      xrad -= na; yrad=zrad=xrad; if (xrad<=0) { dead=true; }  
      //rgba[3] -= mz; if (rgba[3] <0.0f){ dead=true; }

      //push by mover
      if (onMoverId > 0)
      {
        a = getAct(onMoverId);
        if (a!=0)
        { a->pushChunk(pos); 
          cx=pos.x;cy=pos.y;cz=pos.z;
        }//endif5
      }//endif3

      return; 
    }//endif
 
    if (a == 0) { dead = true;  return; }
    cx = a->cx;    cy = a->cy;    cz = a->cz;
    pos.setValue(cx,cy,cz);
    
  }//update


  void 
  xLight::render(void)
  {

    if (isVisible(cx,cy,cz, crad+8)==false) { return; }

    gamex::xVec3f smin, smax;
    gamex::xVec3f vrgb;
    float r;
    xColOb * ob;
    ob = &wob;

  //  if (bDebug & isKeyDown(KEY_G))
   // { xDraw::drawCube3(cx,cy,cz, xrad,xrad,xrad); }

    //r = 256;
    //r = xrad;
    r = crad;

    smin.setValue(cx-r, cy-r, cz-r);
    smax.setValue(cx+r, cy+r, cz+r);
      cutMan.setBox(smin,smax);  

    mesh->drawFace = 0;
//    ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, mesh, 0);
//    ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, mesh, 0, -1, 0); //SURF_NOBUL);
//    ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, mesh, 0, -1, SF_NODECAL); 
    int f; f = SF_NODECAL | SF_NOLIGHT;
    ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, mesh, 0, -1, f); 
   // printf("light drawface  %d - %d \n", id, mesh->drawFace);
  
  //add decals from movers
     {
          xActor * a;  
          xCell * c;  xCell ** vcell;
          int i; int k; int num;
          float x0, x1, z0, z1; float y0,y1; 
          xMultiGrid * m;
          m = &mgrid;

          x0 = cx - xrad;  x1 = cx + xrad; z0 = cz - zrad;   z1 = cz + zrad;
          y0 = cy-yrad; y1 = cy+yrad;
          num = m->rectQuery(x0, z0, xrad+xrad, zrad+zrad);

          vcell = m->vecCell;
          for (i=0;i<num;i+=1)
          {
            c = vcell[i];
            for (k=0;k<c->numObj;k+=1)
            {
              a = c->vecObj[k];
              if (a == this) { continue; }    if (a->dead) { continue; }
                if (a->visible == false){ continue; }
                if ((a->flags & FR_MOVER)==0) { continue; }
                if ((a->flags & FR_NOLIGHT)>0) { continue; }
                if (a->cx + a->xrad < x0) { continue; }         if (a->cx - a->xrad > x1) { continue; }           
                if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
                if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
               //   if (!handCol(a)) { return; } //if it returns false then no more checks are needed

                if (a->specType == ST_BOXMOVER)
                { onMoverId = a->id; continue; }

                ob = a->getColob();
                if (ob == 0) { continue; }
 
                //ob->colMesh->rect.getDecalMesh(&cutMan, smin, smax, mesh, 0, -1, 0); //SURF_NOBUL);
//                ob->getDecal(mesh, &pos, r, -1, 0, -1, 0); 
                ob->getDecal(mesh, &pos, r, -1, 0, -1, SF_NODECAL); 

          }}//nextki

     }



     if (mesh->drawFace <= 0) { return; }


    //todo -- i dont remember how the colors were set..
 //   vrgb.setValue(1,1,1);
    vrgb.setValue(rgba[0], rgba[1], rgba[2]);
    mesh->fakePhongUv(cx,cy,cz, r, mesh->drawFace*3,  &vrgb,  rgba[3] ); 

    
   // printf("%d light render %d %d \n",gt,  id, mesh->drawFace);

    //for now cheat with blend
   glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glColor4f(1,1,1, 1); //rem color is ignored (using vertex color)
//    setSkin(0); //use phong 51
    setSkin(51);

    //skin  = 0; glColor4f(1,1,1, 0.5f);

    setSkin(skin);
      //drawMesh(mesh, 0,0,0,  0, 1.0f);
      drawMeshColor(mesh, 0,0,0,  0, 1.0f);

   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if (isKeyDown(KEY_G))
    {
      glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        setSkin(0); glColor4f(1,1,1,1);
        drawMesh(mesh, 0,0,0, 0, 1.0f);
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }//endif

  }//render




