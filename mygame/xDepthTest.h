

#pragma once


//todo -- set height to test

//float scrHeight = 480.0f;

float dpWinWidth = 800;
float dpWinHeight = 600;

float getDepth(int ax, int ay, float sleft, float sright)
{
  if (ax < sleft || ax > sright) { return -3.0f; }
  if (ay < 0.0f || ay >= 480.0f) { return -3.0f; } 
 // if (ay < 0.0f || ay >= scrHeight) { return -3.0f; } 
  
  //this works in window coordinates!
  //and in opengl y is mirrored!
  ay = (int) ( 480.0f - ay );
//  ay = scrHeight - ay;


  float cx,cy;
  //cx = xwin::xwinGetCanvasWidth() / (sright-sleft);
  //cy = xwin::xwinGetCanvasHeight() / 480.0f;
  cx = dpWinWidth / (sright-sleft);
  cy = dpWinHeight / 480.0f;


  ax += -sleft;
  ax *= cx;
  ay *= cy;
 
 // printf("depth coords %d %d \n", ax,ay);

  float ret;
  glReadPixels(ax,ay, 1,1, GL_DEPTH_COMPONENT, GL_FLOAT, &ret); 

  return ret;
}//detdepth


//note -- assumes 640x480 ortho (sright-sleft)x480 to be precise 
void calcProj(float ax, float ay, float az,  
              float * proj, float * view,  
              float sleft, float sright,
              float & retx, float & rety, float & retz, float & retdepth)
{	
  int i; int num;  float ta[4];	float tb[4];
  float sw;

  sw = (sright-sleft) * 0.5f;

	  ta[0] = ax;	
    ta[1] = ay;	
    ta[2] = az;	
    ta[3] = 1.0f;

	  tb[0] = ta[0] * view[0] + ta[1] * view[4] + ta[2] * view[8] + ta[3] * view[12];
	  tb[1] = ta[0] * view[1] + ta[1] * view[5] + ta[2] * view[9] + ta[3] * view[13];
	  tb[2] = ta[0] * view[2] + ta[1] * view[6] + ta[2] * view[10] + ta[3] * view[14];
	  tb[3] = ta[0] * view[3] + ta[1] * view[7] + ta[2] * view[11] + ta[3] * view[15];

	  ta[0] = tb[0] * proj[0] + tb[1] * proj[4] + tb[2] * proj[8] + tb[3] * proj[12];
	  ta[1] = tb[0] * proj[1] + tb[1] * proj[5] + tb[2] * proj[9] + tb[3] * proj[13];
	  ta[2] = tb[0] * proj[2] + tb[1] * proj[6] + tb[2] * proj[10] + tb[3] * proj[14];
	  ta[3] = tb[0] * proj[3] + tb[1] * proj[7] + tb[2] * proj[11] + tb[3] * proj[15];

    if (ta[3] == 0.0f) { retx=-9999.0f; rety=-9999.0f; retz = 0.0f; return; };

    ta[0] /= ta[3];
	  ta[1] /= ta[3];
	  //    ta[2] /= ta[3];
	  // Map x, y and z to range 0-1 
	  ta[0] = ta[0] * 0.5f + 0.5f;
	  ta[1] = ta[1] * 0.5f + 0.5f;
	  //    ta[2] = in[2] * 0.5 + 0.5;

	  ax = ((ta[0]) * 2.0f) -1.0f;
	  ay = ((ta[1]) * 2.0f) -1.0f;

    retx = ax * sw + 320.0f; 
    rety = 480.0f - (ay * 240.0f + 240.0f);

    /*
    //wonderfl czCz
    //m=(1/w)*rendh*xrad
    //a->scw = (1/ta[3]) * 240 * 32;
    a->scw = (1/ta[3]) * 240 * a->xrad*2;
*/
    
    retz = (1/ta[3]) * 240.0f; //returns scale

    //depth bits is only 24bytes -- will there be a problem because of that?
    retdepth = 1.0f - ( 1.0f/ta[2] ); //zbuffer depth

 
}//calcproj







