#pragma once

#include <string>
#include <map>

#define XZIP_H

typedef std::map <std::string, int> tdMapData;

class xZip
{
public:
  tdMapData vecData;
  std::string curFname;
  int numFile;
  bool bExist;
  
public:
  xZip(void);
  ~xZip(void);
  void clear(void);
  void setFile(std::string fname);
  void * loadMem(int i, int * size=0);
  void * getData(std::string fname, int * size=0); //0 if not found -- need to free() it yourself when you are done
  
  bool isExist(std::string fname);

  void printList(void); //printf list of filenames
  
};//xzip

