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
**  LIGHTS.C
**  Plot test
*/

#include <stdio.h>
#include <time.h>
#include <math.h>
#include "../gfx.h"
#include "../supio.h"


//#define bankedMode


#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))




void drawLight( int x, int y, int radius, unsigned long color )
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

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  const int SIZE = 20;

#ifdef bankedMode
  supressLinearGfx = 1;
#endif

  setGfxMode(xRes, yRes, 32);
  setGfxPaging(-1);

  int xc = (xRes>>1)-1;
  int yc = (yRes>>1)-1;

  unsigned long color1, color2, bc;
  bc = 0x00400030;

  float xs = 0.;
  float ys = 0.;
  float cx = SIZE+5;
  float cy = SIZE+5;

  float xs2 = 0.;
  float ys2 = 0.;
  float cx2 = xRes-SIZE-5;
  float cy2 = yRes-SIZE-5;

  unsigned int hue = 0;

//    color1.dWord = 0x00101010;
//    color2.dWord = 0x00101010;

int x1 = 0, x2 = 0;

  while( !keyPress() ){

    hue++;
    color1 = hlsToColor(hue>>2, 64, 255);
    color2 = hlsToColor((hue>>3)+128, 64, 255);

    // Move light
    cx += xs;
    cy += ys;
    xs -= (cx-(float)(xc))/1377.;
//    ys -= (cy-(float)(yc))/1077.;
    ys -= (cy-(float)(yc))/617.;

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-(float)(xc))/1437.;
    ys2 -= (cy2-(float)(yc))/937.;

//    int c = uclock()+(UCLOCKS_PER_SEC>>5);
//    int y;
//    for( y = 0; y<yRes; y++ )
//      putXLineDirect(0, y, xRes, bc);
    drawLight((int)cx, (int)cy, SIZE, color1);
    drawLight((int)cx2, (int)cy2, SIZE, color2);
    flipGfxPage();
//    while( uclock()<c )
//      ;

x1 = x2;

__dpmi_regs reg;
/* Call VBE function 05h */
reg.x.ax = 0x4f05;
reg.x.bx = 0x0100;
__dpmi_int(0x10, &reg);

x2 = reg.x.dx;
if( x2<x1 )
;//break;

  }
//  getKey();

  __dpmi_regs reg;
  /* Call VBE function 05h */
  reg.x.ax = 0x4f05;
  reg.x.bx = 0x0100;
  __dpmi_int(0x10, &reg);

char* s = NULL;
vbeSetMode(0);
printf("%s\n", uintToCstr(reg.x.dx, 16, s));

getKey();
return 0;

  return 0;

}

