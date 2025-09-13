

#pragma once


#include "../spr/xPart.h"
#include "../mdx/xMeshLib.h"
#include "../mdx/xDecMesh.h"
#include "../mdx/xSkel.h"
#include "../fx/xChunk.h"


static void writeVecInt(int * vec, int num, pugi::xml_node * node)
{
  std::string str;
  char buf[64];
  int i;
  for (i=0;i<num;i+=1)
  {
    sprintf(buf, "%d", vec[i]);
    str.append(buf); 
    if (i<num-1){str.append(",");}
  }//nexti
  node->set_value(str.c_str());
}//writevec

static void readVecInt(std::string & str, int * vec, int num)
{
  std::string tmp;
  int i; int it;  size_t k, w; //int n;
  k = 0; it =0;
  for (i=0;i<num;i+=1)
  {
    w = str.find(',', k);
    tmp = str.substr(k, w-k);
    {
     vec[it] = atoi(tmp.c_str());
     it+=1;   
    }//endif
    //printf("tmp [%s] k:%d w:%d   atoi[%d] \n", tmp.c_str(), k, w, atoi(tmp.c_str()) );
    if (w == -1) { return; }
    k = w+1;
  }
}//vecint 


   

static void loadMapInt(std::map <std::string, int> * map ,  pugi::xml_node & node)  
{
  int i; int num; pugi::xml_node vn;
  std::string str;
  map->clear();
  num = node.attribute("num").as_int();

  vn = node.child("v");
  for (i=0;i<num;i+=1)
  {
    str = vn.attribute("name").as_string();
    (*map)[str] = vn.attribute("int").as_int();
    vn = vn.next_sibling("v");
  }//nexti

}//loadmapint

static void saveMapInt(std::map <std::string, int> * map ,  pugi::xml_node & node)  
{
  std::map <std::string, int> ::iterator it;
  int num;
  pugi::xml_node vn;
  pugi::xml_attribute attr;
  num = 0;
  for (it = map->begin(); it != map->end(); it++)
  {
     vn = node.append_child("v");
     attr = vn.append_attribute("name"); attr.set_value((*it).first.c_str() );
     attr = vn.append_attribute("int"); attr.set_value((*it).second);
     num += 1;
  }//nexit
  attr = node.append_attribute("num"); attr.set_value(num);
   
}//savemapint






static void writeVecFloat(float * vec, int num, pugi::xml_node * node)
{
  std::string str;
  char buf[64];
  int i;
  for (i=0;i<num;i+=1)
  {
    sprintf(buf, "%0.2f", vec[i]);
    str.append(buf); 
    if (i<num-1){str.append(",");}
  }//nexti
  node->set_value(str.c_str());
}//writevecfloat

static void readVecFloat(std::string & str, float * vec, int num)
{
  std::string tmp;
  int i; int it;  size_t k, w; //int n;
  k = 0; it =0;
  for (i=0;i<num;i+=1)
  {
    w = str.find(',', k);
    tmp = str.substr(k, w-k);
    {
     vec[it] = atof(tmp.c_str());
     it+=1;   
    }//endif
    //printf("tmp [%s] k:%d w:%d   atoi[%d] \n", tmp.c_str(), k, w, atoi(tmp.c_str()) );
    if (w == -1) { return; }
    k = w+1;
  }
}//readvecfloat 













static void loadVecPart(xPart * vec, int num,  pugi::xml_node & node)  
{
  pugi::xml_node vn;
  int nump; int i; xPart * p;
  std::string str;
  
  nump = node.attribute("numpart").as_int();
  if (nump > num) { nump = num; }
 
  vn = node.child("part");
  for (i=0;i<nump;i+=1)
  {
    p = &vec[i];
    
      p->cx = vn.attribute("cx").as_float(0.0f);
      p->cy = vn.attribute("cy").as_float(0.0f);
      p->cz = vn.attribute("cz").as_float(0.0f);
    
      p->vx = vn.attribute("vx").as_float(0.0f);
      p->vy = vn.attribute("vy").as_float(0.0f);
      p->vz = vn.attribute("vz").as_float(0.0f);
  
      p->ang = vn.attribute("ang").as_float(0.0f);
      p->hp =  vn.attribute("hp").as_float(0.0f);
  
      p->rgba[0] = vn.attribute("rgba0").as_float(0.0f);
      p->rgba[1] = vn.attribute("rgba1").as_float(0.0f);
      p->rgba[2] = vn.attribute("rgba2").as_float(0.0f);
      p->rgba[3] = vn.attribute("rgba3").as_float(0.0f);
  
      p->drawMir = vn.attribute("drawMir").as_int(0);
      
      p->animSpeed = vn.attribute("animSpeed").as_float(0.0f);
      p->frame =     vn.attribute("frame").as_float(0.0f);
      p->maxFrame =  vn.attribute("maxFrame").as_float(0.0f);
     
      p->gy =         vn.attribute("gy").as_float(0.0f);
      p->fally =         vn.attribute("fally").as_float(0.0f);
      p->scale =      vn.attribute("scale").as_float(1.0f);
      p->sp2_size =   vn.attribute("sp2_size").as_float(8.0f);
      p->sp2_length = vn.attribute("sp2_length").as_float(8.0f);

      p->blend  = vn.attribute("blend").as_int(0);

      p->spec = vn.attribute("spec").as_int(0);

      p->fade = vn.attribute("fade").as_float(0.0f);
      p->grow = vn.attribute("grow").as_float(0.0f);
      p->spin = vn.attribute("spin").as_float(0.0f);

      str = vn.attribute("spr").as_string("none");   
       p->spr = (str == "none") ? 0 : getSpr(str); 

      str = vn.attribute("anim").as_string("none");      
       p->anim = (str == "none") ? 0 : getAnim(str);

      p->parentAct = vn.attribute("parentAct").as_int(-1);
                   
    vn = vn.next_sibling("part");
  }//nexti
 
}//loadvecpart
 

 
//  node = root.append_child("wpart");
//    saveVecPart(wpart.vecPart, MAXPART, node);
      
static void saveVecPart(xPart * vec, int num,  pugi::xml_node & node)
{
  pugi::xml_node subnode;
  pugi::xml_node vn;
  pugi::xml_attribute attr;
  int npart; //only save alive parts 
  int i; xPart * p;
  
  npart = 0;
  for (i = 0; i < num; i+=1)
  {
    p = &vec[i];
    if (p->hp<=0.0f) { continue; }
       vn = node.append_child("part");
    
       attr = vn.append_attribute("cx"); attr.set_value(p->cx);
       attr = vn.append_attribute("cy"); attr.set_value(p->cy);
       attr = vn.append_attribute("cz"); attr.set_value(p->cz);
       
       attr = vn.append_attribute("vx"); attr.set_value(p->vx);
       attr = vn.append_attribute("vy"); attr.set_value(p->vy);
       attr = vn.append_attribute("vz"); attr.set_value(p->vz);
       
       attr = vn.append_attribute("ang"); attr.set_value(p->ang);
       attr = vn.append_attribute("hp");  attr.set_value(p->hp);
       
       attr = vn.append_attribute("rgba0"); attr.set_value(p->rgba[0]);
       attr = vn.append_attribute("rgba1"); attr.set_value(p->rgba[1]);
       attr = vn.append_attribute("rgba2"); attr.set_value(p->rgba[2]);
       attr = vn.append_attribute("rgba3"); attr.set_value(p->rgba[3]);
       
       attr = vn.append_attribute("drawMir"); attr.set_value(p->drawMir);
             
       attr = vn.append_attribute("animSpeed"); attr.set_value(p->animSpeed);
       attr = vn.append_attribute("frame");     attr.set_value(p->frame);
       attr = vn.append_attribute("maxFrame");  attr.set_value(p->maxFrame);
       
       attr = vn.append_attribute("gy");         attr.set_value(p->gy);
       attr = vn.append_attribute("fally");         attr.set_value(p->fally);
       attr = vn.append_attribute("scale");      attr.set_value(p->scale);
       attr = vn.append_attribute("sp2_size");   attr.set_value(p->sp2_size);
       attr = vn.append_attribute("sp2_length"); attr.set_value(p->sp2_length);
         
       attr = vn.append_attribute("blend"); attr.set_value(p->blend);

       attr = vn.append_attribute("spec");         attr.set_value(p->spec);
       attr = vn.append_attribute("fade");         attr.set_value(p->fade);
       attr = vn.append_attribute("grow");         attr.set_value(p->grow);
       attr = vn.append_attribute("spin");         attr.set_value(p->spin);

       attr = vn.append_attribute("parentAct");         attr.set_value(p->parentAct);

       
       if (p->spr != 0)
       { attr = vn.append_attribute("spr"); attr.set_value(p->spr->name.c_str() ); }
       
       if (p->anim !=0)
       { attr = vn.append_attribute("anim"); attr.set_value(p->anim->name.c_str() ); }

       
       //todo -- replace with drawMir
        //bool mirv;
        
  
    npart += 1;     
  }//nexti

  attr = node.append_attribute("numpart"); attr.set_value(npart);
 
}//savevecpart







#ifdef XDECMESH_H


  static void saveDecMesh(xDecMesh * mesh, pugi::xml_node & node)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    pugi::xml_attribute attr;

     attr = node.append_attribute("numvert"); attr.set_value(mesh->numVert);
     attr = node.append_attribute("numface"); attr.set_value(mesh->numFace);

     if (mesh->numFace > 0)
     {
      subnode = node.append_child("vecindex");
         vn = subnode.append_child(pugi::xml_node_type::node_pcdata); 
         writeVecInt(mesh->vecIndex, mesh->numFace*3, &vn);
     }//endif

      subnode = node.append_child("vecvert");
      int i; int num;  xDecVert * v;
      num = mesh->numVert;
      for (i=0;i<num;i+=1)
      {
        v = &mesh->vecVert[i];
        vn = subnode.append_child("vert");
         attr = vn.append_attribute("x"); attr.set_value(v->pos.x);
         attr = vn.append_attribute("y"); attr.set_value(v->pos.y);
         attr = vn.append_attribute("z"); attr.set_value(v->pos.z);
         attr = vn.append_attribute("wx"); attr.set_value(v->wpos.x);
         attr = vn.append_attribute("wy"); attr.set_value(v->wpos.y);
         attr = vn.append_attribute("wz"); attr.set_value(v->wpos.z);
         attr = vn.append_attribute("u"); attr.set_value(v->u);
         attr = vn.append_attribute("v"); attr.set_value(v->v);
         attr = vn.append_attribute("numbone"); attr.set_value(v->numbone);
         attr = vn.append_attribute("vbone0"); attr.set_value(v->vbone[0]);
         attr = vn.append_attribute("vbone1"); attr.set_value(v->vbone[1]);
         attr = vn.append_attribute("vbone2"); attr.set_value(v->vbone[2]);
         attr = vn.append_attribute("vbone3"); attr.set_value(v->vbone[3]);
         attr = vn.append_attribute("weight0"); attr.set_value(v->weight[0]);
         attr = vn.append_attribute("weight1"); attr.set_value(v->weight[1]);
         attr = vn.append_attribute("weight2"); attr.set_value(v->weight[2]);
         attr = vn.append_attribute("weight3"); attr.set_value(v->weight[3]);
      }//nexti

  }//savedecmesh

  static void loadDecMesh(xDecMesh * mesh, pugi::xml_node & node)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    int numv;
    std::string str;

    numv = node.attribute("numvert").as_int(0);
    if (numv <= 0) {   mesh->clear();  return; }
 
    if (mesh->maxVert < numv) { mesh->maxVert=numv; mesh->init(); mesh->numVert=numv; }

    mesh->numFace = node.attribute("numface").as_int(0);
    if (mesh->numFace > 0)
    {
      if (mesh->vecIndex!=0) { delete [] mesh->vecIndex; }
      mesh->vecIndex = new int[mesh->numFace*3];
      subnode = node.child("vecindex");
       str = subnode.first_child().value();
       readVecInt(str, mesh->vecIndex, mesh->numFace*3);
    }//endif


    subnode = node.child("vecvert");
    vn = subnode.child("vert");

    int i; int num; xDecVert * v;  
    num = mesh->numVert;
    for (i=0;i<num; i+= 1)
    {
      v = &mesh->vecVert[i];

      v->pos.x = vn.attribute("x").as_float(0.0f);
      v->pos.y = vn.attribute("y").as_float(0.0f);
      v->pos.z = vn.attribute("z").as_float(0.0f);
      v->wpos.x = vn.attribute("wx").as_float(0.0f);
      v->wpos.y = vn.attribute("wy").as_float(0.0f);
      v->wpos.z = vn.attribute("wz").as_float(0.0f);

      v->u = vn.attribute("u").as_float(0.0f);
      v->v = vn.attribute("v").as_float(0.0f);

      v->numbone = vn.attribute("numbone").as_int(0);
      v->vbone[0] = vn.attribute("vbone0").as_int(0);
      v->vbone[1] = vn.attribute("vbone1").as_int(0);
      v->vbone[2] = vn.attribute("vbone2").as_int(0);
      v->vbone[3] = vn.attribute("vbone3").as_int(0);
      v->weight[0] = vn.attribute("weight0").as_float(1.0f);
      v->weight[1] = vn.attribute("weight1").as_float(1.0f);
      v->weight[2] = vn.attribute("weight2").as_float(1.0f);
      v->weight[3] = vn.attribute("weight3").as_float(1.0f);

         vn = vn.next_sibling("vert");
    }//nexti

  }//loaddecmesh

#endif 


#ifdef XSKEL_H


  static void saveSkel(xSkel * skel, pugi::xml_node & node)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    pugi::xml_attribute attr;
  

    attr = node.append_attribute("numBone"); attr.set_value(skel->numBone);

     subnode = node.append_child("vecbone");
      int i; int num;   xBone * xb;
       num = skel->numBone;
      for (i=0;i<num;i+=1)
      {
        xb = &skel->vecBone[i];
        vn = subnode.append_child("xbone");
         attr = vn.append_attribute("x"); attr.set_value(xb->pos.x);
         attr = vn.append_attribute("y"); attr.set_value(xb->pos.y);
         attr = vn.append_attribute("z"); attr.set_value(xb->pos.z);

         attr = vn.append_attribute("qx"); attr.set_value(xb->ori.x);
         attr = vn.append_attribute("qy"); attr.set_value(xb->ori.y);
         attr = vn.append_attribute("qz"); attr.set_value(xb->ori.z);
         attr = vn.append_attribute("qw"); attr.set_value(xb->ori.w);

         attr = vn.append_attribute("wx"); attr.set_value(xb->wpos.x);
         attr = vn.append_attribute("wy"); attr.set_value(xb->wpos.y);
         attr = vn.append_attribute("wz"); attr.set_value(xb->wpos.z);

         attr = vn.append_attribute("wqx"); attr.set_value(xb->wori.x);
         attr = vn.append_attribute("wqy"); attr.set_value(xb->wori.y);
         attr = vn.append_attribute("wqz"); attr.set_value(xb->wori.z);
         attr = vn.append_attribute("wqw"); attr.set_value(xb->wori.w);
         
         attr = vn.append_attribute("hp"); attr.set_value(xb->hp);
         attr = vn.append_attribute("dmgFactor"); attr.set_value(xb->dmgFactor);
         attr = vn.append_attribute("spec"); attr.set_value(xb->spec);
         attr = vn.append_attribute("matter"); attr.set_value(xb->matter);
         attr = vn.append_attribute("flag"); attr.set_value(xb->flag);

         attr = vn.append_attribute("vx"); attr.set_value(xb->vel.x);
         attr = vn.append_attribute("vy"); attr.set_value(xb->vel.y);
         attr = vn.append_attribute("vz"); attr.set_value(xb->vel.z);
         
      }//nexti
      
      //todo -- what else to save?
      /*
  gamex::xVec3f pos;  gamex::xQuat ori; //local
  gamex::xVec3f wpos;  gamex::xQuat wori; //world
 float hp; //new
  float dmgFactor; //dmg to be done 1.0f is 100%
 int spec;
*/

  }//saveskel

  static void loadSkel(xSkel * skel, pugi::xml_node & node)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    int numb;
    std::string str;

    //check if has same bone count
    //skeletons are special -- dont clear just return 0 
    // or something (skin of skeleton not saved)
    // only bone position data etc
        
    numb = node.attribute("numBone").as_int();
    if (skel->numBone != numb) { return; }

    subnode = node.child("vecbone");
    vn = subnode.child("xbone");

    xBone * xb;
    int i; int num; 
    num = skel->numBone;
    for (i=0;i<num; i+= 1)
    {
      xb = &skel->vecBone[i];

      xb->pos.x = vn.attribute("x").as_float(0.0f);
      xb->pos.y = vn.attribute("y").as_float(0.0f);
      xb->pos.z = vn.attribute("z").as_float(0.0f);
            
      xb->ori.x = vn.attribute("qx").as_float(0.0f);
      xb->ori.y = vn.attribute("qy").as_float(0.0f);
      xb->ori.z = vn.attribute("qz").as_float(0.0f);
      xb->ori.w = vn.attribute("qw").as_float(1.0f);

      xb->wpos.x = vn.attribute("wx").as_float(0.0f);
      xb->wpos.y = vn.attribute("wy").as_float(0.0f);
      xb->wpos.z = vn.attribute("wz").as_float(0.0f);

      xb->wori.x = vn.attribute("wqx").as_float(0.0f);
      xb->wori.y = vn.attribute("wqy").as_float(0.0f);
      xb->wori.z = vn.attribute("wqz").as_float(0.0f);
      xb->wori.w = vn.attribute("wqw").as_float(1.0f);
               
      xb->hp = vn.attribute("hp").as_float(100.0f);
      xb->dmgFactor = vn.attribute("dmgFactor").as_float(1.0f);
      xb->spec = vn.attribute("spec").as_int(0);
      xb->matter = vn.attribute("matter").as_int(0);
      xb->flag = vn.attribute("flag").as_int(1);

      xb->vel.x = vn.attribute("vx").as_float(0.0f);
      xb->vel.y = vn.attribute("vy").as_float(0.0f);
      xb->vel.z = vn.attribute("vz").as_float(0.0f);
               
       vn = vn.next_sibling("xbone");
    }//nexti

  }//loadskel

#endif 



#ifdef  XMDX4_H

  static void loadMdx(xMdx4 * mesh, pugi::xml_node & node) //, bool decal)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    int numf, numv;
    std::string str;


    numf = node.attribute("numface").as_int();
    numv = node.attribute("numvert").as_int();
    if (numf <=0 || numv <= 0) {   mesh->clear();  return; }

    mesh->initEmpty2(numf, numv);

    mesh->drawFace = node.attribute("drawFace").as_int(0);

    subnode = node.child("vecindex");
     str = subnode.first_child().value();
     readVecInt(str, mesh->vecIndex, mesh->numFace*3);

    subnode = node.child("vecvert");
    vn = subnode.child("vert");

    int i; int num; mVertx * v;  
    num = mesh->numVert;
    for (i=0;i<num; i+= 1)
    {
      v = &mesh->vecVert[i];

      v->pos.x = vn.attribute("x").as_float(0.0f);
      v->pos.y = vn.attribute("y").as_float(0.0f);
      v->pos.z = vn.attribute("z").as_float(0.0f);

      v->u = vn.attribute("u").as_float(0.0f);
      v->v = vn.attribute("v").as_float(0.0f);

      v->u2 = vn.attribute("u2").as_float(0.0f);
      v->v2 = vn.attribute("v2").as_float(0.0f);

      v->rgba = vn.attribute("rgba").as_int(0);

         vn = vn.next_sibling("vert");
    }//nexti


    mesh->rad = node.attribute("rad").as_float(16.0f);

    mesh->min.x = node.attribute("minx").as_float(0.0f);
    mesh->min.y = node.attribute("miny").as_float(0.0f);
    mesh->min.z = node.attribute("minz").as_float(0.0f);

    mesh->max.x = node.attribute("maxx").as_float(0.0f);
    mesh->max.y = node.attribute("maxy").as_float(0.0f);
    mesh->max.z = node.attribute("maxz").as_float(0.0f);
     
    mesh->off.x = node.attribute("offx").as_float(0.0f);
    mesh->off.y = node.attribute("offy").as_float(0.0f);
    mesh->off.z = node.attribute("offz").as_float(0.0f);

  }//loadmdx


  static void saveMdx(xMdx4 * mesh, pugi::xml_node & node) //, bool decal)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    pugi::xml_attribute attr;

       attr = node.append_attribute("numface"); attr.set_value(mesh->numFace);
       attr = node.append_attribute("numvert"); attr.set_value(mesh->numVert);

       attr = node.append_attribute("drawFace"); attr.set_value(mesh->drawFace);
    
       attr = node.append_attribute("rad"); attr.set_value(mesh->rad);

       attr = node.append_attribute("minx"); attr.set_value(mesh->min.x);
       attr = node.append_attribute("miny"); attr.set_value(mesh->min.y);
       attr = node.append_attribute("minz"); attr.set_value(mesh->min.z);

       attr = node.append_attribute("maxx"); attr.set_value(mesh->max.x);
       attr = node.append_attribute("maxy"); attr.set_value(mesh->max.y);
       attr = node.append_attribute("maxz"); attr.set_value(mesh->max.z);

       attr = node.append_attribute("offx"); attr.set_value(mesh->off.x);
       attr = node.append_attribute("offy"); attr.set_value(mesh->off.y);
       attr = node.append_attribute("offz"); attr.set_value(mesh->off.z);

      subnode = node.append_child("vecindex");
         vn = subnode.append_child(pugi::xml_node_type::node_pcdata); 
         writeVecInt(mesh->vecIndex, mesh->numFace*3, &vn);
         //.set_value("why is this not working");
      subnode = node.append_child("vecvert");
      int i; int num;  mVertx * v;
      num = mesh->numVert;

      for (i=0;i<num;i+=1)
      {
        v = &mesh->vecVert[i];
        vn = subnode.append_child("vert");
         attr = vn.append_attribute("x"); attr.set_value(v->pos.x);
         attr = vn.append_attribute("y"); attr.set_value(v->pos.y);
         attr = vn.append_attribute("z"); attr.set_value(v->pos.z);
         attr = vn.append_attribute("u"); attr.set_value(v->u);
         attr = vn.append_attribute("v"); attr.set_value(v->v);
         attr = vn.append_attribute("u2"); attr.set_value(v->u2);
         attr = vn.append_attribute("v2"); attr.set_value(v->v2);
         attr = vn.append_attribute("rgba"); attr.set_value(v->rgba);
      }//nexti

  }//savemdx




#endif


#ifdef XCHUNK_H

 /*
 struct xChunk
{
  float hp;
  gamex::xVec3f pos;
  gamex::xVec3f vel;
  float size; //drawsize
  float rad;  //collision size
  float rgba[4];
  float grow;
  float fade;
  gamex::xVec3f vert[4]; //for triangles (futureproofing)
  float uv[8]; //for sprites u,v,u,v..
};//xchunk
*/
  
  static void saveVecChunk(xChunk * vec, int num,  pugi::xml_node & node)
  {
    pugi::xml_node subnode;
    pugi::xml_node vn;
    pugi::xml_attribute attr;
    int nchunk; //only save alive chunk 
    int i; xChunk * p;
    
    nchunk = 0;
    for (i = 0; i < num; i+=1)
    {
      p = &vec[i];
      if (p->hp<=0.0f) { continue; }
         vn = node.append_child("chunk");
      
         attr = vn.append_attribute("hp"); attr.set_value(p->hp);

         attr = vn.append_attribute("cx"); attr.set_value(p->pos.x);
         attr = vn.append_attribute("cy"); attr.set_value(p->pos.y);
         attr = vn.append_attribute("cz"); attr.set_value(p->pos.z);

         attr = vn.append_attribute("vx"); attr.set_value(p->vel.x);
         attr = vn.append_attribute("vy"); attr.set_value(p->vel.y);
         attr = vn.append_attribute("vz"); attr.set_value(p->vel.z);

         attr = vn.append_attribute("dec"); attr.set_value(p->dec);

         attr = vn.append_attribute("size"); attr.set_value(p->size);
         attr = vn.append_attribute("length"); attr.set_value(p->length);
         attr = vn.append_attribute("rad"); attr.set_value(p->rad);
         attr = vn.append_attribute("ang"); attr.set_value(p->ang);

         attr = vn.append_attribute("rgba0"); attr.set_value(p->rgba[0]);
         attr = vn.append_attribute("rgba1"); attr.set_value(p->rgba[1]);
         attr = vn.append_attribute("rgba2"); attr.set_value(p->rgba[2]);
         attr = vn.append_attribute("rgba3"); attr.set_value(p->rgba[3]);

         attr = vn.append_attribute("grow"); attr.set_value(p->grow);
         attr = vn.append_attribute("antigrow"); attr.set_value(p->antigrow);
         attr = vn.append_attribute("fade"); attr.set_value(p->fade);


         attr = vn.append_attribute("v0x"); attr.set_value(p->vert[0].x);
         attr = vn.append_attribute("v0y"); attr.set_value(p->vert[0].y);
         attr = vn.append_attribute("v0z"); attr.set_value(p->vert[0].z);
         attr = vn.append_attribute("v1x"); attr.set_value(p->vert[1].x);
         attr = vn.append_attribute("v1y"); attr.set_value(p->vert[1].y);
         attr = vn.append_attribute("v1z"); attr.set_value(p->vert[1].z);
         attr = vn.append_attribute("v2x"); attr.set_value(p->vert[2].x);
         attr = vn.append_attribute("v2y"); attr.set_value(p->vert[2].y);
         attr = vn.append_attribute("v2z"); attr.set_value(p->vert[2].z);
         attr = vn.append_attribute("v3x"); attr.set_value(p->vert[3].x);
         attr = vn.append_attribute("v3y"); attr.set_value(p->vert[3].y);
         attr = vn.append_attribute("v3z"); attr.set_value(p->vert[3].z);

         attr = vn.append_attribute("uv0"); attr.set_value(p->uv[0]);
         attr = vn.append_attribute("uv1"); attr.set_value(p->uv[1]);
         attr = vn.append_attribute("uv2"); attr.set_value(p->uv[2]);
         attr = vn.append_attribute("uv3"); attr.set_value(p->uv[3]);
         attr = vn.append_attribute("uv4"); attr.set_value(p->uv[4]);
         attr = vn.append_attribute("uv5"); attr.set_value(p->uv[5]);
         attr = vn.append_attribute("uv6"); attr.set_value(p->uv[6]);
         attr = vn.append_attribute("uv7"); attr.set_value(p->uv[7]);

         attr = vn.append_attribute("curFrame"); attr.set_value(p->curFrame);
         attr = vn.append_attribute("animSpeed"); attr.set_value(p->animSpeed);

         attr = vn.append_attribute("spec"); attr.set_value(p->spec);
         attr = vn.append_attribute("moveSpec"); attr.set_value(p->moveSpec);
         attr = vn.append_attribute("curAnim"); attr.set_value(p->curAnim);
         attr = vn.append_attribute("gy"); attr.set_value(p->gy);
         attr = vn.append_attribute("ox"); attr.set_value(p->ox);
         attr = vn.append_attribute("oy"); attr.set_value(p->oy);
         attr = vn.append_attribute("ow"); attr.set_value(p->ow);
         attr = vn.append_attribute("oh"); attr.set_value(p->oh);

         attr = vn.append_attribute("spin"); attr.set_value(p->spin);
         attr = vn.append_attribute("alpha"); attr.set_value(p->alpha);
       
         attr = vn.append_attribute("fally"); attr.set_value(p->fally);
         attr = vn.append_attribute("adot"); attr.set_value(p->adot);

         attr = vn.append_attribute("boxId"); attr.set_value(p->boxId);

      nchunk += 1;     
    }//nexti

    attr = node.append_attribute("numchunk"); attr.set_value(nchunk);
   
  }//savevecchunk



  static void loadVecChunk(xChunk * vec, int num,  pugi::xml_node & node)  
  {
    pugi::xml_node vn;
    int numc; int i; xChunk * p;
    std::string str;
    
    numc = node.attribute("numchunk").as_int();
    if (numc > num) { numc = num; }
   
    vn = node.child("chunk");
    for (i=0;i<numc;i+=1)
    {
      p = &vec[i];
      
         p->hp = vn.attribute("hp").as_float(0.0f);

          p->pos.x = vn.attribute("cx").as_float(0.0f);
          p->pos.y = vn.attribute("cy").as_float(0.0f);
          p->pos.z = vn.attribute("cz").as_float(0.0f);

          p->vel.x = vn.attribute("vx").as_float(0.0f);
          p->vel.y = vn.attribute("vy").as_float(0.0f);
          p->vel.z = vn.attribute("vz").as_float(0.0f);

          p->dec = vn.attribute("dec").as_float(0.99f);

          p->size = vn.attribute("size").as_float(16.0f);
          p->length = vn.attribute("length").as_float(16.0f);
          p->rad = vn.attribute("rad").as_float(16.0f);
          p->ang = vn.attribute("ang").as_float(0.0f);

          p->rgba[0] = vn.attribute("rgba0").as_float(0.0f);
          p->rgba[1] = vn.attribute("rgba1").as_float(0.0f);
          p->rgba[2] = vn.attribute("rgba2").as_float(0.0f);
          p->rgba[3] = vn.attribute("rgba3").as_float(0.0f);

          p->grow = vn.attribute("grow").as_float(0.0f);
          p->antigrow = vn.attribute("antigrow").as_float(0.0f);
          p->fade = vn.attribute("fade").as_float(0.0f);

          p->vert[0].x = vn.attribute("v0x").as_float(0.0f);
          p->vert[0].y = vn.attribute("v0y").as_float(0.0f);
          p->vert[0].z = vn.attribute("v0z").as_float(0.0f);
          p->vert[1].x = vn.attribute("v1x").as_float(0.0f);
          p->vert[1].y = vn.attribute("v1y").as_float(0.0f);
          p->vert[1].z = vn.attribute("v1z").as_float(0.0f);
          p->vert[2].x = vn.attribute("v2x").as_float(0.0f);
          p->vert[2].y = vn.attribute("v2y").as_float(0.0f);
          p->vert[2].z = vn.attribute("v2z").as_float(0.0f);
          p->vert[3].x = vn.attribute("v3x").as_float(0.0f);
          p->vert[3].y = vn.attribute("v3y").as_float(0.0f);
          p->vert[3].z = vn.attribute("v3z").as_float(0.0f);

          p->uv[0] = vn.attribute("uv0").as_float(0.0f);
          p->uv[1] = vn.attribute("uv1").as_float(0.0f);
          p->uv[2] = vn.attribute("uv2").as_float(0.0f);
          p->uv[3] = vn.attribute("uv3").as_float(0.0f);
          p->uv[4] = vn.attribute("uv4").as_float(0.0f);
          p->uv[5] = vn.attribute("uv5").as_float(0.0f);
          p->uv[6] = vn.attribute("uv6").as_float(0.0f);
          p->uv[7] = vn.attribute("uv7").as_float(0.0f);

          p->curFrame = vn.attribute("curFrame").as_float(0.0f);
          p->animSpeed = vn.attribute("animSpeed").as_float(0.0f);
          
          p->spec = vn.attribute("spec").as_int(0);
          p->moveSpec = vn.attribute("moveSpec").as_int(0);
          p->curAnim = vn.attribute("curAnim").as_int(0);
          p->gy = vn.attribute("gy").as_float(0.0f);
          p->ox = vn.attribute("ox").as_float(0.0f);
          p->oy = vn.attribute("oy").as_float(0.0f);
          p->ow = vn.attribute("ow").as_float(0.0f);
          p->oh = vn.attribute("oh").as_float(0.0f);


          p->spin = vn.attribute("spin").as_float(0.0f);
          p->alpha = vn.attribute("alpha").as_float(1.0f);

          p->fally = vn.attribute("fally").as_float(0.0f);
          p->adot = vn.attribute("adot").as_float(-2.0f);
   
          p->boxId = vn.attribute("boxId").as_int(-1);

      vn = vn.next_sibling("chunk");
    }//nexti
   
  }//loadvecchunk
 

#endif

