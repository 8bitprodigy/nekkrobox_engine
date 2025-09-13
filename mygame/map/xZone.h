


#pragma once


struct xZone
{
  gamex::xVec3f pos;
  gamex::xQuat ori;

  std::string type;
  std::string spec;

  std::string name;
  std::string skinName;
  std::string linkName; //still used by screens

  int wtag;
  int dtag;
  int waitTime; //for mover

  std::string matter;
  
  std::string extra; //hacks

  gamex::xVec3f min, max;
  int id;

  int skill;

  float rad;

  gamex::xVec3f rgb;
  float alpha; 

  //float rgba[4];
  float speed;

  float hp;
  float armor;

  int value;

  xZone(void);
};//xZone 

xZone::xZone(void)
{ 
 id = -1;
 hp = 1.0f;
 speed = 1.0f;
 armor = 0.0f;
}//ctor 


#define MAXZONE 4096
xZone vecZone[MAXZONE];
int numZone = 0;

void resetZone(void)
{ numZone = 0; }

xZone * getZone(int i)
{ if (i<0||i>=MAXZONE){ return 0;} return &vecZone[i]; }

extern void loadXml(pugi::xml_document * doc, std::string fname);

void loadZone(std::string fname)
{
   
   pugi::xml_document doc;
   pugi::xml_parse_result result;
   pugi::xml_node root;
   pugi::xml_node node;
   xZone * xs;
   std::string str;

   loadXml(&doc, fname);

  root = doc.child("vecsurf");
  for (node = root.child("zone"); node; node = node.next_sibling("zone"))
  {
    xs = &vecZone[numZone];   

    xs->type = node.attribute("type").as_string("none");
    xs->spec = node.attribute("spec").as_string("none");

    xs->extra = node.attribute("extra").as_string("none");

    xs->name = node.attribute("name").as_string("none");
    xs->skinName = node.attribute("skin").as_string("none");

     xs->linkName = node.attribute("link").as_string("none");

    xs->wtag = node.attribute("tag").as_int(0);
    xs->dtag = node.attribute("dtag").as_int(0);
    xs->waitTime =  node.attribute("wait").as_int(0);

    xs->skill = node.attribute("skill").as_int(255);

    xs->value = node.attribute("value").as_int(0);

    xs->matter = node.attribute("matter").as_string("none");
    
    xs->pos.x = node.attribute("cx").as_float(0.0f);
    xs->pos.y = node.attribute("cy").as_float(0.0f);
    xs->pos.z = node.attribute("cz").as_float(0.0f);
    
    xs->ori.x = node.attribute("qx").as_float(0.0f);
    xs->ori.y = node.attribute("qy").as_float(0.0f);
    xs->ori.z = node.attribute("qz").as_float(0.0f);
    xs->ori.w = node.attribute("qw").as_float(1.0f);

    xs->min.x = node.attribute("x0").as_float(0.0f);
    xs->min.y = node.attribute("y0").as_float(0.0f);
    xs->min.z = node.attribute("z0").as_float(0.0f);
    xs->max.x = node.attribute("x1").as_float(0.0f);
    xs->max.y = node.attribute("y1").as_float(0.0f);
    xs->max.z = node.attribute("z1").as_float(0.0f);

    xs->rad   = node.attribute("rad").as_float(0.0f);

    xs->rgb.x = node.attribute("rc").as_float(1.0f);
    xs->rgb.y = node.attribute("gc").as_float(1.0f);
    xs->rgb.z = node.attribute("bc").as_float(1.0f);
    xs->alpha = node.attribute("alpha").as_float(0.5f);

    xs->speed = node.attribute("speed").as_float(1.0f);
    xs->hp = node.attribute("hp").as_float(-1.0f);
    xs->armor = node.attribute("armor").as_float(0.0f);


    numZone += 1; if (numZone >= MAXZONE) { numZone = MAXZONE - 1;}
  }//nextnode

  printf("loadzone [%s] loaded zones: %d \n", fname.c_str(), numZone);
  
}//loadsurf


















