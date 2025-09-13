

#pragma once

//used by xskel
//transform back line to a bones skin position
//and test the line against the skin pose mesh 

static gamex::xVec3f boneHitPos;
static gamex::xVec3f boneHitNorm;
 static float boneTest(xMdx4 * mesh, xBone * a, float rad, gamex::xVec3f * start, gamex::xVec3f * end)
 {
    gamex::xVec3f va;
    gamex::xVec3f vb;
    float rx, ry, rz;
    float raw[16];
    
 
     va = *start;    vb = *end;
     a->wori.setMatrix(raw);
     raw[12] = a->wpos.x;
     raw[13] = a->wpos.y;
     raw[14] = a->wpos.z;
/*
     raw[0] *= scale;    raw[1] *= scale;    raw[2] *=  scale;        
     raw[4] *= scale;    raw[5] *= scale;    raw[6] *=  scale;
     raw[8] *= scale;    raw[9] *= scale;    raw[10] *= scale;
*/
      //transform line to object coordinates

     // raw = transMat.m;
      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
      rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

        vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

        //for now multi-scale is ignored for collision
        //as its only used for special animation
     //naive
      float invscale;
        //invscale = 1.0f / (scale*scale); 
        invscale = 1.0f / (a->wscale.x);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;

         rad /= a->wscale.x; //rad *= invscale;


     //now transform by the skin position of the bone
     a->skinOri.setMatrix(raw);
     raw[12] = a->skinPos.x;
     raw[13] = a->skinPos.y;
     raw[14] = a->skinPos.z;

      rx = va.x ;  ry = va.y ;  rz = va.z ;

        va.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
        va.y = raw[1] * rx + raw[5] * ry + raw[9] * rz  + raw[13];
        va.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];
            
      rx = vb.x ;  ry = vb.y ;  rz = vb.z ;

        vb.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
        vb.y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
        vb.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

    //ok so the mesh shouldnt be transformed
    //just linetest to it
    xColMdx cm; 
       cm.mdx = mesh;
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       //disable aabb box test the dumbass way
       cm.min = -9999999;
       cm.max= 9999999;
       cm.updateMatrix();

      // cm.pos.y = 24*4;
       //it seems if the mesh is not exactly 
       //at the skeleton coordinates by pivot
       //we got problems
       //so the data of the skeleton need to be properly made for now
       //quick -- also for now correct on y 
       //nah it doesnt work..
       //need to reexport
       // ok so the pivot has to be at 0 0 0 of the feet
       // in a way that it overlaps the mesh.. sigh

/*
       setSkin(0); glColor3f(1,0.3,1);
//       drawMesh(mesh, 0,0,0, 0, 1.0f, 0);
       drawMesh(mesh, cm.pos.z,cm.pos.y,cm.pos.z, 0, 1.0f, 0);

       glColor3f(0,0,1);
       xDraw::fillCube3(va.x,va.y,va.z, 4,4,4);
       xDraw::fillCube3(vb.x,vb.y,vb.z, 4,4,4);
       xDraw::drawLine3(va.x,va.y,va.z, vb.x,vb.y, vb.z, 2);
*/

       float t;
       t = cm.lineTest(&va, &vb, rad, true, 999); 
       //printf("meshtest %0.2f \n", t);
       if (cm.bHit==false) { return 999.0f; }
       
        boneHitPos = cm.colPos;
        boneHitNorm = cm.lastNorm;

        //boneHitPos = *start + (*end - *start) * t;

        /*
        //need to transform colpos 
          va = cm.colPos;
          rx = va.x ;  ry = va.y ;  rz = va.z ;

            va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz  + raw[12];
            va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz  + raw[13];
            va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz + raw[14];

       a->wori.setMatrix(raw);
        raw[12] = a->wpos.x;
        raw[13] = a->wpos.y;
        raw[14] = a->wpos.z;

          rx = va.x ;  ry = va.y ;  rz = va.z ;
            va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz  + raw[12];
            va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz  + raw[13];
            va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz + raw[14];

        boneHitPos = va;
        */

       return t;
 }//bonetest

 
 