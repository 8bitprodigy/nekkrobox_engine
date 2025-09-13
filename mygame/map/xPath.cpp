#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch


#include "xPath.h"

extern void loadXml(pugi::xml_document * doc, std::string fname);


xPath::xPath(void)
{  vecPnt = 0; vecOri = 0; numNode = 0; }//ctor

xPath::~xPath(void)
{ clear(); }//dtor

void 
xPath::clear(void)
{ 
  if (vecPnt!=0){delete [] vecPnt; } vecPnt = 0; 
  if (vecOri!=0){delete [] vecOri; } vecOri = 0;
  numNode = 0;
}//clear 

void 
xPath::init(int num)
{
  clear(); 
  if (num<1){num=1;}
  if(num>4096) { num=4096;}
  numNode = num;
  vecPnt = new gamex::xVec3f[numNode];
  vecOri = new gamex::xQuat[numNode];  
}//init

void 
xPath::getFrame(int i, gamex::xVec3f & retv, gamex::xQuat & retq)
{
  if (i<0||i>=numNode){return;}
  retv = vecPnt[i];
  retq = vecOri[i];
}//getframe


void 
xPath::copyPath(xPath * a)
{
  clear();
  if (a->numNode<=0) { return; }
  init(a->numNode);
  memcpy(vecPnt, a->vecPnt, sizeof(gamex::xVec3f) * numNode);
  memcpy(vecOri, a->vecOri, sizeof(gamex::xQuat) * numNode);

}//copypath





void
xPath::readPath(pugi::xml_node &rn)
{
 pugi::xml_node node;
 int num; int i;
 gamex::xVec3f * p;
 gamex::xQuat * q;

 num = rn.attribute("numframe").as_int(0);
 if (num<=0){return;}
 
 init(num); i = 0;
 
 //<vecframe numframe="101"> 
 // <frame px="23.3488" py="0.0" pz="59.7831"  qx="0.0" qy="0.0" qz="0.0" qw="1.0"  /> 

  
  for (node = rn.child("frame"); node; node = node.next_sibling("frame"))
  {
    p = &vecPnt[i];
    q = &vecOri[i];
    i+=1; if (i>=num){i=num-1;}
      p->x = node.attribute("px").as_float(0.0f);
      p->y = node.attribute("py").as_float(0.0f);
      p->z = node.attribute("pz").as_float(0.0f);

      q->x = node.attribute("qx").as_float(0.0f);
      q->y = node.attribute("qy").as_float(0.0f);
      q->z = node.attribute("qz").as_float(0.0f);
      q->w = node.attribute("qw").as_float(1.0f);
      
  }//nextframe
}//readpath


void 
xPath::loadPath(std::string fname)
{
 pugi::xml_document doc;
 pugi::xml_parse_result result;
 pugi::xml_node root;
 pugi::xml_node node;

 loadXml(&doc, fname);
 root = doc.child("vecframe");
 
 readPath(root);

}//loadpath 










xVecPath::xVecPath(void)
{ vecPath = 0; numPath = 0; }

void
xVecPath::clear(void)
{
  if (vecPath != 0) { delete [] vecPath; vecPath = 0;} numPath = 0;
}//clear 

xPath * 
xVecPath::getPath(std::string name)
{
//todo -- add std map 
  int i;
  for(i=0;i<numPath;i+=1)
  {
    if (vecPath[i].name == name)
    { return &vecPath[i];}
  }//nexti 
 return 0;
}//getPath 




void 
xVecPath::loadXmFile(std::string fname)
{
 pugi::xml_document doc;
 pugi::xml_parse_result result;
 pugi::xml_node root;
 pugi::xml_node node;

 
 clear();
 
 int num; int i;
 gamex::xVec3f * p;
 gamex::xQuat * q;
 loadXml(&doc, fname);
 root = doc.child("vecpath");
 num = root.attribute("numpath").as_int(0);
 if (num<=0){return;}
 
 numPath = num;
 vecPath = new xPath[num];
 
 i = 0;
 for (node = root.child("vecframe"); node; node = node.next_sibling("vecframe"))
 {
  vecPath[i].name = node.attribute("name").as_string("none");
  vecPath[i].readPath(node);
  i+=1;
 }//nextnode
 
 
}//loadpath



int 
xPath::readMem(void * mem, int i)
{

  clear();

  char * ptr;
  ptr = (char *) mem;

  memcpy(&numNode, ptr+i, 4); i += 4;
  init(numNode);
  memcpy(vecPnt, ptr+i, sizeof(gamex::xVec3f) * numNode); i += sizeof(gamex::xVec3f) * numNode;
  memcpy(vecOri, ptr+i, sizeof(gamex::xQuat) * numNode);  i += sizeof(gamex::xQuat) * numNode;

  return i;
}//readmem

int 
xVecPath::readMem(void * mem, int i)
{

  clear();

  char * ptr;
  ptr = (char *) mem;

  i+= 32; //skip header vecpath000.. 

  memcpy(&numPath, ptr+i, 4); i += 4;
  vecPath = new xPath[numPath];
  int k; char temp[32];
  for (k=0;k<numPath;k+=1)
  { 
    memcpy(temp, ptr+i, 32); i+=32;
    vecPath[k].name = temp;
  }//nextk
  for (k=0;k<numPath;k+=1)
  {
   i = vecPath[k].readMem(mem, i);
  }//nextk 

  return i;
}//readmem


void 
xVecPath::loadBinFile(std::string fname)
  {
    char * data;  FILE * f; int size;

      f = fopen(fname.c_str(), "rb");
      if (f == 0) { return; }
      fseek(f, 0, SEEK_END);
      size = ftell(f);
      fseek(f, 0, SEEK_SET);
      data = (char*) malloc(size);
      fread(data, size, 1, f);
      fclose(f);

        readMem(data, 0);
         
    free(data);
  }//loadfile 
  