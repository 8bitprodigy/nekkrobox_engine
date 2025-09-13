

#pragma once


static inline std::string getUpper(std::string str)
{
   int i; int num; num = (int) str.size();
   for (i=0;i<num;i+=1)
   { str[i] = toupper(str[i]); } 
   return str;
}//getupper

static inline std::string getLower(std::string str)
{
   int i; int num; num = (int) str.size();
   for (i=0;i<num;i+=1)
   { str[i] = tolower(str[i]); } 
   return str;
}//getupper

//hold on -- when these get reset?
/*
#define MAXVAL 32
struct xVal
{
  std::string name;
  std::string value;
 // int flag; //todo -- save this
  xVal(void) { name="none"; value="none"; }
  //xVal(std::string &n, std::string &v){name=n;value=v;}
};//xval

xVal vecVal[MAXVAL];
int numVal = 0;
std::map <std::string, xVal *> mapVal;

void resetVal(void)
{ numVal = 0; mapVal.clear(); }

xVal * getValObj(std::string name)
{  xVal * a;  name = getUpper(name); a = mapVal[name]; return a; }

std::string getVal(std::string name)
{  xVal * a;  a = getValObj(name); if (a==0){return "0";} return a->value; }

xVal * makeVal(std::string name)
{
  xVal * a;
  name = getUpper(name);
  a = getValObj(name);
  if (a==0)
  { 
    a = &vecVal[numVal]; 
    mapVal[name]=a; 
    a->name=name; 
    numVal+=1; 
    if (numVal>=MAXVAL){numVal=MAXVAL-1;} 
  }//endif
  return a;
}//makeval

void setVal(std::string name, std::string value)
{ 
  xVal * a;
  a = makeVal(name);
  a->value = value;
}//setval

void listVal(void)
{
  int i;
  printf("----LISTVAL----\n");
  printf("numval %d / %d \n", numVal, MAXVAL);
  for (i=0;i<numVal;i+=1)
  {
    printf("%d [%s][%s] \n",i, vecVal[i].name.c_str(), vecVal[i].value.c_str() );
  }
  printf("---------------\n");
}//listval

void saveLoadVal(xSaveInfo * xs)
{
  xs->setInt("numVal", numVal);
  int i;
  for (i=0;i<numVal;i+=1)
  {
     xs->setStr(makeStr("val_%d_name",i),vecVal[i].name );
     xs->setStr(makeStr("val_%d_value",i),vecVal[i].value );
  }//nexti
}//saveloadval

*/


/*
void setValFlag(std::string name, int f, bool on)
{
  xVal * a;
  a = makeVal(name);
  if (f>31){return;}
  if (f<0){ return;}
  if (on) { a->flag |= (1<<f); }
  else { a->flag &= ~(1<<f); }
  printf("setvalflag %s  %d  \n", name.c_str(), f);
}//setvalflag
*/


struct xSubScript
{
  std::string name;
  std::string script;
};//xsubscript

#define MAXSUBSCRIPT 512

xSubScript vecSub[MAXSUBSCRIPT];
int numSubScript = 0;
std::map <std::string, xSubScript *> mapScript;

void resetSubScript(void)
{ numSubScript = 0; mapScript.clear(); }



xSubScript * getSub(std::string sub)
{
  xSubScript * ret;
  sub = getUpper(sub);
  ret = mapScript[sub];
  return ret;
}//getsub

void addSubScript(std::string name, std::string &script)
{
  if (numSubScript>=MAXSUBSCRIPT){return;}
   xSubScript * a;
   a = getSub(name);
   if (a == 0)
   { a = &vecSub[numSubScript]; 
     numSubScript += 1; 
      if (numSubScript>=MAXSUBSCRIPT) { numSubScript=MAXSUBSCRIPT-1; } 
   }//endif

   name = getUpper(name);
   mapScript[name] = a;
   a->name = name;
   a->script = script;
}//addsub



int subDeep = 0;
void runSub(std::string sub)
{
  printf("runsub [%s] \n", sub.c_str() );
  xSubScript * a;
  a = getSub(sub);
  if (a==0){ printf("subscript not found [%s] \n", sub.c_str()); return; }  
  if (subDeep > 32)
  { printf("too deep subscript call [%s] \n", sub.c_str()); subDeep = 0; return; }
  subDeep += 1;
  //printf("fullscript: [%s] \n",a->script.c_str());
    procScript(a->script);
  subDeep -= 1;
}//runsub

void procSub(std::string &script)
{
  int i; size_t k; std::string str;
  size_t start;
  size_t w; size_t wk;

  std::string funcName;
  
  start = 0 ;

  for (i=0;i<512;i+=1)
  {
    k = script.find("func", start);

      //find func name? find not of "?
      w = script.find('"', k);
      wk = script.find('"',w+1);
      funcName = script.substr(w+1, wk-(w+1));
      //printf("funcname [%s] \n", funcName.c_str());

    if (k==-1){ break; }
    start = k+4;
    k = script.find("endfunc", start);
    if (k==-1){break;}
    str = script.substr(start, k-start);
      //printf("str %d %d [%s] \n", start, k, str.c_str() );
    start = k + 4;
  
    addSubScript(funcName, str);
  }//nexti

}//procsub

void addSubFileOld(std::string fname)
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

    procSub(tmp);
}//addsubold

void addSubFile(std::string fname)
{
  int size; void * data; unsigned int ret;
  data = wzip.getData(fname, &size);
  if (data == 0) { addSubFileOld(fname); return; }
  std::string tmp = (char*)data;
  free(data);

  procSub(tmp);  
}//addsubfile










