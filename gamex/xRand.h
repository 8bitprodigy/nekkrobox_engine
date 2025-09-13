#pragma once

class xRand
{
public:  int high;  int low;
public:
  xRand(void);
  void setSeed(int seed);
  int getRandInt(void);
  float getRand(void);
  float getRand2(void);
};//xrand