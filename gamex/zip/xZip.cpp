#pragma warning (disable : 4786)
#pragma warning (disable : 4244)

#include "xZip.h"

#define MINIZ_NO_TIME
#define MINIZ_HEADER_FILE_ONLY
#include "miniz.h"


static inline std::string getLower(std::string str)
{
   int i; int num; num = (int) str.size();
   for (i=0;i<num;i+=1)
   { str[i] = tolower(str[i]); } 
   return str;
}//getupper


xZip::xZip(void)
{
  bExist = false;
  numFile = 0;
}//ctor

xZip::~xZip(void)
{
  clear();
}//dtor

void 
xZip::clear(void)
{
  vecData.clear();
  bExist = false;
  numFile = 0;
  curFname = "";
}//clear


void 
xZip::printList(void)
{
  tdMapData ::iterator it;
  printf("xZip [%s] \n", curFname.c_str());
  for (it = vecData.begin(); it != vecData.end(); it++)
  {
    printf("[%d]::[%s] \n",  (*it).second, (*it).first.c_str());
  }//nextit
}//printlist


 static std::string stripName(std::string str)
  {
    size_t f;    size_t t;
    std::string tmp;
     f = str.find('.');     tmp = str.substr(0, f);
     t = tmp.find('/');     tmp = tmp.substr(t+1, tmp.size() );
    return tmp;
  }//strip

  
  //collect filenames from zip 
void 
xZip::setFile(std::string fname)
{
  mz_zip_archive_file_stat file_stat;
  mz_zip_archive zip_archive;
  mz_bool status;
  memset(&zip_archive, 0, sizeof(zip_archive));

    clear();
    curFname = fname;

  status = mz_zip_reader_init_file(&zip_archive, fname.c_str(), 0);
  if (!status) {  return;   }
    
  int i;  int num; std::string wname;
  num = mz_zip_reader_get_num_files(&zip_archive);
  numFile = num;
  
  for (i = 0; i < num; i++)
  {
    if (!mz_zip_reader_file_stat(&zip_archive, i, &file_stat))
    {
      bExist = false; //zip read error
      mz_zip_reader_end(&zip_archive);
      return;
    }//endif
     
    //todo -- need to strip all directory things
    wname = file_stat.m_filename;
    wname = getLower(wname);
    vecData[wname] = i + 1;
  }//nexti
     
  mz_zip_reader_end(&zip_archive);
    
  //zip is ok
  bExist = true;  
}//setfile

  
void * 
xZip::loadMem(int i, int * size)
{
  mz_zip_archive_file_stat file_stat;
  mz_zip_archive zip_archive;
  mz_bool status;
  memset(&zip_archive, 0, sizeof(zip_archive));

  if (i < 0 || i >= numFile) { return 0; }
  
  status = mz_zip_reader_init_file(&zip_archive, curFname.c_str(), 0);
  if (!status) { return 0;   }
  if (!mz_zip_reader_file_stat(&zip_archive, i, &file_stat))
  {  mz_zip_reader_end(&zip_archive);  return 0; }
  
  size_t uncompressed_size = file_stat.m_uncomp_size;
  void * p = mz_zip_reader_extract_file_to_heap(&zip_archive, file_stat.m_filename, &uncompressed_size, 0);

  mz_zip_reader_end(&zip_archive);

  if (size != 0) { *size = (int) uncompressed_size; }
  
  return  p;
}//loadmem


  



void * 
xZip::getData(std::string fname, int * size)
{
  int i; void * ret; int sizeb;
  fname = getLower(fname);
  i = vecData[fname];
 // printf("getdata %d  %s \n", i, fname.c_str());
  if (i == 0) { return 0; }
  
  ret = loadMem(i-1, &sizeb);  
  if (size != 0) { *size = sizeb; }

  return ret;
}//getmem

bool xZip::isExist(std::string fname)
{
  fname = getLower(fname);
  int i;  i = vecData[fname]; if (i == 0) { return false; }
  return true;
}//isexist


