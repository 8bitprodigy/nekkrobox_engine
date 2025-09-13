

#pragma once


// 2D grid on XZ plane holding AABB boxes 
// used to specify water zones etc 


//todo -- mark with spec watertopheights
//and only return those for waterheight
//(return closest on y to provided coords)
struct xBox
{
  float cx, cy, cz;
  float cw, ch, cd;
  int spec; //used for topwater .. 
  float rgba[4];
  float dmg;
  int id;
  float vy;
  int extra;
  xBox(void);
};//xbox 

struct xBoxNode
{
  xBox ** vecBox;
  int numBox;
  int maxBox;
  
  xBoxNode(void);
  ~xBoxNode(void);
  void clear(void);
  void extendVec(void);
  void addBox(xBox * a);
};//xboxnode


struct xBoxGrid
{
public:
  float cx, cz;
  float cw, cd;
  int mw, mh;

  xBoxNode topNode;
  xBoxNode * vecNode;

  float waterHeight;
  
 public:
  xBoxGrid(void);
  ~xBoxGrid(void);
  void clear(void);
 
  void init(float ax, float az, float cellw, float celld, float maxw, float maxh);
  void insertBoxXZ(xBox * a);
  
public:
  xBox * addBox(float ax, float ay, float az,  float aw, float ah, float ad);
  xBox * getBoxAt(float ax, float ay, float az);
  xBox * getBoxAt3(float ax, float ay, float az, float * rgba);

  xBox * getHighestBoxAt(float ax, float ay, float az);

  //void debRender(void);

  float getRayCast(float x0, float y0, float z0,  float x1, float y1, float z1);

  xBox * getBoxAt5(float ax, float az);

};//xboxgrid 

