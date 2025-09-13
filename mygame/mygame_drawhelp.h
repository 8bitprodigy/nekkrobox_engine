

#pragma once

void drawMonst(std::string meshName, float frame,  float ax, float ay, float az, gamex::xQuat q, gamex::xVec3f scale)
{
  xAnimObj * a;
  a = requestObj(meshName);

  a->skel.pos.setValue(ax,ay,az);
  a->skel.ori = q;
  a->skel.scale = scale;
  a->anim.applyFrame2(frame, &a->skel);
  a->skel.update();

 int num;
 num = a->skel.numVert;
  if (num>MAXSKELVERT) { num = MAXSKELVERT; }
  a->skel.applySkin(tempVert, num);
  a->skel.applyNorm(tempNorm, num);

  setSkin(a->mesh.skin);
  drawMesh(&a->mesh, 0,0,0,  0, 1.0f, tempVert, tempNorm);   


}//drawmonst

