

#pragma once



 struct xSaveInfo;
 
 #define HARD_MAXDECAL 512 
 
 struct  xDecalList
 {
   int vecId[HARD_MAXDECAL];
   int maxId;
   int it;
  
   xDecalList(int i = 256);
   void reset(void);
  // void setSave(xSaveInfo * xs);
   void addId(int id);
   void incIt(int i); //add to iterator

 };//xdecallist 


