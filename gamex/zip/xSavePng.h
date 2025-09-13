#pragma once

#define MINIZ_NO_TIME
#define MINIZ_HEADER_FILE_ONLY
#include "miniz.h"

//rgba
void savePng(unsigned char * data, int iw, int ih, std::string fname)
{
  size_t size;
  void * pngBuff;
  FILE * file;

  pngBuff =  tdefl_write_image_to_png_file_in_memory(data, iw, ih, 4, &size);

    file = fopen(fname.c_str(), "wb");
      fwrite(pngBuff, 1, size, file);
    fclose(file);

  mz_free(pngBuff);

}//savepng
