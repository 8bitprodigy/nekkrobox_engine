

#pragma once


#include "../gamex/stb/dirent.h"


std::vector <std::string> vecMeshFileList;
 
 

void buildMeshFileList(void)
{ 
  tdMapData mapFileList;
  DIR * dir; struct dirent *ent;
  std::string dirname;
  std::string fname;
  std::string str;
  dirname = dataDir+"mesh";
  dir = opendir (dirname.c_str());
  //if (dir == 0) {	printf("Couldn't open directory [%s] \n)", dirname.c_str()); }
  if (dir != 0)
  {
    while ((ent = readdir(dir)) != NULL)
    {
      fname = ent->d_name;
      if (fname.find(".mdx4") == -1 ) { continue; }
      //printf("sound found: [%s]\n",fname.c_str());
      mapFileList[fname] = 1;
    }//wend
  }//endif

  //todo -- check zip

  tdMapData ::iterator it;
  for (it = mapFileList.begin(); it != mapFileList.end();it++)
  {
    str = it->first.substr(0,it->first.size()-4); //remove .ogg
    //printf("stringlist add: [%s] \n", str.c_str());
    vecMeshFileList.push_back(str);
  }//nextit  
}//meshfilelist
