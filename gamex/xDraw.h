#pragma once

namespace xDraw
{

extern void lineRect(float cx, float cy, float cw, float ch);
extern void drawOutRect(float ax, float ay, float aw, float ah, float ms);

extern void fillRect(float ax, float ay, float aw, float ah, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

extern void fillRect3(float ax, float ay, float xr, float yr, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

extern void fillRectx(float ax, float ay, float aw, float ah,  float az);
extern void roundRectFillx(float ax, float ay, float aw, float ah, float r, float az);

extern void drawSprite(float cx, float cy, float cw, float ch, float roll=0.0f,
                       float u0=0.0f, float v0=0.0f, float u1=1.0f,  float v1=1.0f);

extern void camSprite(float * mat, float cx, float cy, float cz, float cw, float ch, float roll=0.0f,
                       float u0=0.0f, float v0=0.0f, float u1=1.0f,  float v1=1.0f);

extern void drawLine(float ax, float ay, float bx, float by, float r, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

extern void drawLine3(float ax, float ay, float az, float bx, float by, float bz, float r, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);


extern void drawCube(float cx, float cy, float cz, float cw, float ch, float cd);
extern void fillCube(float x0, float  y0, float z0, float w, float h, float d );

extern void drawPlaneXZ(float yh,  float x0, float z0, float x1, float z1, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);
extern void drawPlaneXZSky(float yh,  float x0, float z0, float x1, float z1, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);



extern void drawCube2(float x0, float y0, float z0, float x1, float y1, float z1);
extern void drawCube3(float cx, float cy, float cz, float xr, float yr, float zr);

extern void fillCube2(float x0, float y0, float z0, float x1, float y1, float z1);
extern void fillCube3(float cx, float cy, float cz, float xr, float yr, float zr);


extern void drawEllipse(float ax, float ay, float rx, float ry, float w);
extern void fillEllipse(float ax, float ay, float rx, float ry);


//extern void drawCircle(float ax, float ay, float r, float w);
//extern void fillCircle(float ax, float ay, float r);

extern void lineRect2(float cx, float cy, float cw, float ch);

extern void roundRectFill(float ax, float ay, float aw, float ah, float r);
extern void roundRectLine(float ax, float ay, float aw, float ah, float r, float out=4.0f);

};//xdraw