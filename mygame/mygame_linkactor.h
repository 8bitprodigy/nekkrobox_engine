

#pragma once


void addLink(int id, std::string & linkTo)
{
 if (linkTo == "none") { return; }

  xActor * a;  xActor * b;
    a = getAct(id);
    b = getActByName(linkTo);
    if (a!=0 && b != 0)
    { a->linkToActor(b); return; }

  printf("*** warning need special linking after all *** \n");
}//addlink


/*
struct xLinkAct
{
  int id;
  std::string linkTo;
};//xlinkact

#define MAXLINK 2048
xLinkAct vecLink[MAXLINK];
int numLink = 0;

void resetLink(void) { numLink = 0; }

//todo -- actors are exported in linkorder
//is the array really needed?
void addLink(int id, std::string & linkTo)
{
  if (linkTo == "none") { return; }

  xActor * a;  xActor * b;
    a = getAct(id);
    b = getActByName(linkTo);
    if (a!=0 && b != 0)
    { a->linkToActor(b); return; }

  vecLink[numLink].id = id;
  vecLink[numLink].linkTo = linkTo;
  numLink += 1;
  if (numLink >= MAXLINK) { numLink = MAXLINK - 1; }
}//addlink


extern xActor * getActByName(std::string name);

void mapStartLinkActor(void)
{
  printf("mapstart link %d \n", numLink);
  int i; xActor * a; xActor * b;
  for (i=0;i<numLink;i+=1)
  {
    a = getAct(vecLink[i].id);
    if (a == 0) { continue; }
    b = getActByName(vecLink[i].linkTo);
    if (b == 0) { continue; }
    a->linkToActor(b);
  }//nexti
}//linkactor

*/

