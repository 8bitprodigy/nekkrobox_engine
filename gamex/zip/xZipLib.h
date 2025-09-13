#pragma once

#include "xZip.h"
#include "xZipList.h"



//xZip wzip;
xZipList wzip;



#ifdef XSKIN_H
unsigned int loadSkin(std::string fname, bool clamp=true, int mip=1)
{ int size; void * data; unsigned int ret;
  data = wzip.getData(fname, &size);
  if (data == 0) { return loadSkinFile(fname,clamp, mip); }
  ret = loadSkinMem((unsigned char*)data, size, clamp, mip);
  free(data); 
  return ret;
}//loadskin
#endif

#ifdef XMDX4_H
void loadMesh(xMdx4 * mdx, std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) { mdx->loadFile(fname); return; }
  mdx->readMem((int*)data, 0);
  free(data);
}//loadmdx
#endif

#ifdef XVECMDX4_H
void loadVecMesh(xVecMdx4 * vecm, std::string fname)
{
  int size; void * data;
  data = wzip.getData(fname, &size);
  if (data == 0) { vecm->loadFile(fname); return; }
  vecm->readMem((int*)data, 0);
  free(data);
}//loadvecmdx
#endif


#ifdef XPATH_H
void loadVecPath(xVecPath * vecp, std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) { vecp->loadBinFile(fname); return; }
  vecp->readMem((int*)data, 0);
  free(data);
}//loadvecmdx
#endif


#ifdef XSKEL_H
void loadSkel(xSkel * xskb, std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) { xskb->loadFile(fname); return; }
  xskb->readMem((int*)data, 0, size);
  free(data);
}//loadskel

void loadBoneAnim(xBoneAnim * xska, std::string fname) 
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) { xska->loadFile(fname); return; }
  xska->readMem((int*)data, 0, size);
  free(data);
}//loadanim

#endif

#ifdef XANIMMESH_H

//obj4
  void loadAnimMesh(xAnimMesh * obj, std::string fname) 
  {
    int size; void * data; 
    data = wzip.getData(fname, &size);
    if (data == 0) { obj->loadFile(fname); return; }
    obj->loadMem((char*)data);
    free(data);
  }//loadanim

#endif

#ifdef HEADER_PUGIXML_HPP
void loadXml(pugi::xml_document * doc, std::string fname)
{
  int size; void * data;
  data = wzip.getData(fname, &size);
  if (data == 0) { doc->load_file(fname.c_str()); return; }
  doc->load_buffer(data, size);
  free(data);
}//loadxml
#endif

#ifdef XADVFONT_H
  void loadFont(xAdvFont * xf, std::string fname)
  {
    pugi::xml_document tmpdoc;
    loadXml(&tmpdoc, fname);
    xf->loadMem(&tmpdoc);
  }//loadfont
#endif

#ifdef XIMAGE_H
  void loadImage(xImage * img, std::string fname)
  { int size; void * data; 
    data = wzip.getData(fname, &size);
    if (data == 0) { img->loadFile(fname); return; }
     img->loadMem((int*)data, size);
    free(data); 
  }//loadimage
#endif

#ifdef XSOUND_H
  xSoundMan sndMan;

  extern bool musicProt;

  static void playMus(std::string fname)
  { int size; void * data;
    data = wzip.getData(fname, &size);
    musicProt = fname.find(".bgm")!=-1;
    if (data == 0) { sndMan.loadMusicFile(fname); }
    else { sndMan.setMusicMem(data, size); }
   //special -- freeing the music data is auto handled by soundman
    sndMan.playMusic();
  }//playmus


  static void loadSound(int slot, std::string fname)
  { int size; void * data;
    data = wzip.getData(fname, &size);
    if (data == 0) { sndMan.loadSoundFile(slot, fname); 
    sndMan.setSoundName(slot, fname); return; }
    sndMan.loadSoundMem(slot, data, size);
    free(data);
    sndMan.setSoundName(slot, fname);
  }//loadsound
  static void loadWav(int slot, std::string fname)
  { int size; void * data;
    data = wzip.getData(fname, &size);
    if (data == 0) { sndMan.loadSoundWav(slot, fname); 
    sndMan.setSoundName(slot, fname); return; }
    sndMan.loadSoundMemWav(slot, data, size);
    free(data);
    sndMan.setSoundName(slot, fname);
  }//loadwav
#endif

#ifdef XTMX_H
  void loadTmx(xTmx * tmx, std::string fname)
  {
   int size; void * data; unsigned int ret;
   data = wzip.getData(fname, &size);
   if (data == 0) { tmx->loadFile(fname); return; }
   tmx->loadMem((int*)data, 0);
   free(data);  
  }//loadtmx
#endif

#ifdef XRAW_H
  void loadRaw(xRaw * raw, std::string fname)
  {
   int size; void * data; 
   data = wzip.getData(fname, &size);
   if (data == 0) { raw->loadFile(fname); return; }
   raw->loadMem((int*)data, size);
   free(data);  
  }//loadraw
#endif

#ifdef XDEMO_H
void loadDemo(std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) {loadDemoFile(fname); return; }
  loadDemoMem((char*)data, 0);
  free(data);
}//loaddemo
#endif

/*
#ifdef XSPRMAP_H
void loadSprMap(xSprMap * a, std::string fname)
{
  int size; void * data;
  data = wzip.getData(fname, &size);
  if (data == 0) {a->loadFile(fname); return; }
  a->readMem((char*)data, 0);
  free(data);
}//loadblock
#endif

#ifdef XBLOCKMAP_H
void loadBlockMap(xBlockMap * a, std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) {a->loadFile(fname); return; }
  a->readMem((char*)data, 0);
  free(data);
}//loadblock
#endif
*/

#ifdef XCOMPDATA_H
void loadCompData(xCompData * comp,  std::string fname)
{
  int size; void * data; 
  data = wzip.getData(fname, &size);
  if (data == 0) {comp->loadCompFile(fname); return; }
  comp->loadCompMem((char*)data, 0);
  free(data);
}//loadcomp
#endif
