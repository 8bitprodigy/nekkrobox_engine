
#pragma once 

  extern void procCmd(std::string * vecArg, int num);

  void procLine(std::string str)
  {
   std::string vecArg[16]; int numArg;
   int i; int num;  int m; int fch;
   std::string cur;
   int w; char c;
   numArg = 0;
   m = 0; w =0;
   str += " ";
   num = (int) str.size();
   for(i=0;i<num;i+=1)
   {
     c = str[i];
    // printf("%c %d\n",str[i], w);
    
     if (c == '"') { w = w == 1? 2 : 1;  }


    // if (w == 1) { continue; }
     if (c == ' ' || c < 32) 
     { 
       if (m == 0) { continue; }
       if (w==1) { continue;}
       if (m == 1)
       {
         m = 0; 
         if (w == 2) { w = 0; cur = str.substr(fch+1, i-fch-2); }
         else {  cur = str.substr(fch, i-fch); }
         //cur = str.substr(fch, i-fch);
         //printf("cur [%s] \n", cur.c_str() );

         int k, kw;
         kw = cur.size();
         for (k=0;k<kw;k+=1)
         {
           if (cur[k]=='`'){cur[k]='"'; }
         }//nextk

         /*
          int k;
          int kf = 0;
          for (k=0;k<64;k+=1)
          {
            kf = cur.find(kf,'`');
            if (kf==-1){break;}            
            cur[kf] = '"';              
          }//nextk
          */

         vecArg[numArg] = cur;
         numArg += 1; if (numArg >= 16) { break; }
       }
     }
     else if (m == 0) { m = 1; fch = i;  }     
   }//nexti
   if (numArg<=0){ return; }   
   procCmd(vecArg, numArg);
  }//procline


  //todo crlf support (\n\r)
  void procScript(std::string &str)
  {
   int i; int num;   int m; int fch;
   std::string cur;
   m = 0;
   fch = 0;
   num = (int) str.size();
   for(i=0;i<num;i+=1)
   {
     if (str[i] == '\n' || str[i] == '\r'  || str[i] == ';') 
     { 
       if (m == 0) { continue; }
       if (m == 1)
       {
         m = 0; 
         cur = str.substr(fch, i-fch);
         //printf("curline [%s] \n", cur.c_str() );
         procLine(cur);
         fch = i;
       }
     }
     else if (m == 0) { m = 1; fch = i;  }     
   }//nexti
   cur = str.substr(fch, num-fch);
   //printf("lastline [%s] \n", cur.c_str() );
   procLine(cur);
  }//procscript
  
 
  void procFileOld(std::string fname)
  {
    char * data;  FILE * f; int size;
    std::string tmp;

      f = fopen(fname.c_str(), "rb");
      if (f == 0) { return; }
      fseek(f, 0, SEEK_END);
      size = ftell(f);
      fseek(f, 0, SEEK_SET);
      data = (char*) malloc(size+1);
      fread(data, size, 1, f);
      data[size] = 0;
      fclose(f);
        tmp = data;   
      free(data);

      procScript(tmp);
  }//loadrect

  void procFile(std::string fname)
  {
    int size; void * data; unsigned int ret;
    data = wzip.getData(fname, &size);
    if (data == 0) { procFileOld(fname); return; }
    std::string tmp = (char*)data;
    free(data);
    procScript(tmp);
  }//procfile

  void runScriptFile(std::string fname)
  { 
    printf("runscriptfile [%s] \n", fname.c_str() );
    procFile(fname); 
  }//runscript


  void quickCmd(std::string arg0, std::string arg1, std::string arg2)
  {
    static std::string vecArg[16];
    vecArg[0] = arg0;    vecArg[1] = arg1;    vecArg[2] = arg2;
    procCmd(vecArg, 3);
  }//quickcmd


  /*
  void procCmd(std::string * vecArg, int num)
  {
    int i;
    if (vecArg[0] == "examplecmd")
    {
      printf("got examplecmd \n");  

      for (i=1;i<num;i+=1)
      {
        printf("arg[%d]: [%s]  float:[%0.2f]  \n", i, vecArg[i].c_str(), atof(vecArg[i].c_str()) );
      }//nexti

      return;
    }
    
    printf("cannot understand command: %s \n", vecArg[0].c_str() );
    return;
  }//procmd
*/