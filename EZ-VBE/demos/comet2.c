/*************************************************************************
 *                                                                       *
 *   Copyright (C) 2005 Shane Reilly                                     *
 *                                                                       *
 *   This file is part of the EZ-VBE Library.                            *
 *                                                                       *
 *   This file is free software: it may be redistributed and/or          *
 *   modified under the terms of the GNU General Public License as       *
 *   published by the Free Software Foundation, either version 3 of the  *
 *   License, or any later version.                                      *
 *                                                                       *
 *   This file is distributed in the hope that it will be useful, but    *
 *   without any warranty including the implied warranty of              *
 *   merchantability or fitness for a particular purpose. See the        *
 *   GNU General Public License for more details.                        *
 *                                                                       *
 *   A copy of the GNU General Public License should accompany this      *
 *   file. If it does not, it may be found at                            *
 *   <http://www.gnu.org/licenses/>.                                     *
 *                                                                       *
 *   Shane Reilly                                                        *
 *   shane@cursorcorner.net                                              *
 *                                                                       *
 *************************************************************************/


/*
**  COMET2.C
*/

#include <time.h>
#include <math.h>
#include "../supio.h"
#include "../gfx.h"


#define bankedMode


#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))


static vbeVideoBuffer buffer;
int radius = 4;

int drawFlag;


void drawLight( int x, int y, unsigned long color )
{

//  if( (drawFlag = !drawFlag) )
//    return;

  unsigned long  c;
  float div = (float)radius/256.;

  int k, l;

  if( color==0 ){

    for( k = -radius; k<radius; k++ )
      for( l = -radius; l<radius; l++ ){
//        ifPixelValid(x+k, y+l)
          putPixelDirectPrimary(x+k, y+l, color);
      }

  }
  else{

    for( k = 1; k<radius; k++ ){
      for( l = 1; l<radius; l++ ){

        float intensity = (255.5-sqrt(k*k+l*l)/div);
        if( intensity<0. )
          intensity = 0.;
        unsigned short intensityW = (unsigned short)intensity;
        c = ((intensityW*redComponent(color))&0xff00)<<8;
        c |= ((intensityW*greenComponent(color))&0xff00);
        c |= ((intensityW*blueComponent(color))&0xff00)>>8;
//        ifPixelValid(x-k, y-l)
          transposePixelDirect(x-k, y-l, c);
//        ifPixelValid(x+k-1, y-l)
          transposePixelDirect(x+k-1, y-l, c);
//        ifPixelValid(x-k, y+l-1)
          transposePixelDirect(x-k, y+l-1, c);
//        ifPixelValid(x+k-1, y+l-l)
          transposePixelDirect(x+k-1, y+l-1, c);

      }
    }

  }

}


int main( int argc, char *argv[] )
{

  int xRes = 400;
  int yRes = 300;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

#ifdef bankedMode
  supressLinearGfx = 1;
#endif

  setGfxMode(xRes, yRes, 16);
  setGfxWrapperDirect(drawLight);
  setGfxPaging(3);
  allocateVideoBuffer(xRes, yRes, 16, &buffer);
  setBufferDraw(&buffer);

  int tail = 50;  // Tail length
  int index = 0;
  int k;
  int xc = xRes/2-1;
  int yc = yRes/2-1;

  float xs = 0.;
  float ys = 0.;
  int x[tail];
  int y[tail];
  float cx = radius+5;
  float cy = radius+5;

  float xs2 = 0.;
  float ys2 = 0.;
  int x2[tail];
  int y2[tail];
  float cx2 = xRes-(radius+5);
  float cy2 = radius+5;

  float xs3 = 0.;
  float ys3 = 0.;
  int x3[tail];
  int y3[tail];
  float cx3 = radius+5;
  float cy3 = yRes-(radius+5);

  float xs4 = 0.;
  float ys4 = 0.;
  int x4[tail];
  int y4[tail];
  float cx4 = xRes-(radius+5);
  float cy4 = yRes-(radius+5);

  for( k = 0; k<tail; k++ ){
    x[k] = cx;
    y[k] = cy;
    x2[k] = cx2;
    y2[k] = cy2;
    x3[k] = cx3;
    y3[k] = cy3;
    x4[k] = cx4;
    y4[k] = cy4;
  }

  int tq = 180/tail;

  unsigned long color1, color2, color3, color4;
  unsigned int hue = 0;

  while( !keyPress() )
  {

    hue++;
    int k;
    unsigned long c0 = 0x00000000;

    putVideoBuffer(0, 0, xRes, yRes, 0, 0, &buffer);
    flipGfxPage();

    // Move origin
    cx += xs;
    cy += ys;
    xs -= (cx-(float)(xc))/1107.;
    ys -= (cy-(float)(yc))/1307.;
    x[index] = (int)(cx+.5);
    y[index] = (int)(cy+.5);

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-(float)(xc))/353.;
    ys2 -= (cy2-(float)(yc))/487.;
    x2[index] = (int)(cx2+.5);
    y2[index] = (int)(cy2+.5);

    cx3 += xs3;
    cy3 += ys3;
    xs3 -= (cx3-(float)(xc))/753.;
    ys3 -= (cy3-(float)(yc))/987.;
    x3[index] = (int)(cx3+.5);
    y3[index] = (int)(cy3+.5);

    cx4 += xs4;
    cy4 += ys4;
    xs4 -= (cx4-(float)(xc))/1747.;
    ys4 -= (cy4-(float)(yc))/1587.;
    x4[index] = (int)(cx4+.5);
    y4[index] = (int)(cy4+.5);

    for( k = (index+2)%tail; k!=index; k=(k+1)%tail ){
//      putLineDirect(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], c0);
//      putLineDirect(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], c0);
//      putLineDirect(x3[k], y3[k], x3[(k+1)%tail], y3[(k+1)%tail], c0);
//      putLineDirect(x4[k], y4[k], x4[(k+1)%tail], y4[(k+1)%tail], c0);
setBufferDraw(&buffer);
      putLineDirect(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], c0);
      putLineDirect(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], c0);
      putLineDirect(x3[k], y3[k], x3[(k+1)%tail], y3[(k+1)%tail], c0);
      putLineDirect(x4[k], y4[k], x4[(k+1)%tail], y4[(k+1)%tail], c0);
    }

    int n = 0;
    for( k = (index+4)%tail; k!=index; k=(k+1)%tail ){

      color1 = hlsToColor(((233)+(n>>1))+128, n, 255);
      color2 = hlsToColor(0, n, 0);
      color3 = hlsToColor((224)+(n>>1), n, 255);
      color4 = hlsToColor((hue>>1)+(n>>1), n>>2, 255);

      drawFlag = 0;
      putLineDirect(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], color1);
      drawFlag = 0;
      putLineDirect(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], color2);
      drawFlag = 0;
      putLineDirect(x3[k], y3[k], x3[(k+1)%tail], y3[(k+1)%tail], color3);
      drawFlag = 0;
      putLineDirect(x4[k], y4[k], x4[(k+1)%tail], y4[(k+1)%tail], color4);

//setVideoDraw();
      drawFlag = 0;
//      putLineDirect(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], color1);
      drawFlag = 0;
//      putLineDirect(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], color2);
      drawFlag = 0;
//      putLineDirect(x3[k], y3[k], x3[(k+1)%tail], y3[(k+1)%tail], color3);
      drawFlag = 0;
//      putLineDirect(x4[k], y4[k], x4[(k+1)%tail], y4[(k+1)%tail], color4);

      n += tq;

    }

    index = (1+index)%tail;

//    int cl = uclock();
//    while( ((uclock()-cl)<<6)/UCLOCKS_PER_SEC==0 )
      ;


  }
  getKey();

  return 0;

}
