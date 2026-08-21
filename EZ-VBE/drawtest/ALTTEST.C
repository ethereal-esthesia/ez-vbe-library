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
**  ALTTEST.C
**  Alternate plot test
*/

#include <stdio.h>
#include <time.h>
#include <math.h>
#include "../gfx.h"
#include "../supio.h"

#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))


int radius = 5;

void drawLight( int x, int y, unsigned long color )
{

  unsigned long c;
  float div = (float)radius/256.;

  int k, l;
  for( k = 1; k<radius; k++ ){
    for( l = 1; l<radius; l++ ){

      float intensity = (255.5-sqrt(k*k+l*l)/div);
      if( intensity<0. )
        intensity = 0.;
      unsigned short intensityW = (unsigned short)intensity;
      c = ((intensityW*(color&0xff))>>8);
      c = ((intensityW*(color&0xff))>>8)<<8;
      c = ((intensityW*(color&0xff))>>8)<<16;
      if( pixelValid(x-k, y-l) )
        transposePixelDirect(x-k, y-l, c);
      if( pixelValid(x+k-1, y-l) )
        transposePixelDirect(x+k-1, y-l, c);
      if( pixelValid(x-k, y+l-1) )
        transposePixelDirect(x-k, y+l-1, c);
      if( pixelValid(x+k-1, y+l-l) )
        transposePixelDirect(x+k-1, y+l-1, c);

    }
  }

}


void drawBox()
{

  unsigned long c88;
  c88 = 0x00880000;
  putLineDirect(10, 10, 49, 10, c88);
  putLineDirect(49, 10, 49, 49, c88);
  putLineDirect(49, 49, 10, 49, c88);
  putLineDirect(10, 49, 10, 10, c88);

}


int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  setGfxMode(xRes, yRes, 24);

  unsigned long c0;
  c0 = 0x00000000;
  unsigned long c77;
  c77 = 0x00887700;

  drawBox();
  putLineDirect(0, 0, xRes-1, 0, c77);
  putLineDirect(xRes-1, 0, xRes-1, yRes-1, c77);
  putLineDirect(xRes-1, yRes-1, 0, yRes-1, c77);
  putLineDirect(0, yRes-1, 0, 0, c77);

  drawBox();
  int k;
  for( k = 0; k<50; k++ ){
    putLineDirect(10, 10, 49, 49-k, c77);
    putLineDirect(10, 49, 49, 10+k, c77);
    getKey();
    putLineDirect(10, 10, 49, 49-k, c0);
    putLineDirect(10, 49, 49, 10+k, c0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineDirect(10, 10+k, 49, 49, c77);
    putLineDirect(10, 49-k, 49, 10, c77);
    getKey();
    putLineDirect(10, 10+k, 49, 49, c0);
    putLineDirect(10, 49-k, 49, 10, c0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineDirect(10+k, 10, 49, 49, c77);
    putLineDirect(10+k, 49, 49, 10, c77);
    getKey();
    putLineDirect(10+k, 10, 49, 49, c0);
    putLineDirect(10+k, 49, 49, 10, c0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineDirect(10, 10, 49-k, 49, c77);
    putLineDirect(10, 49, 49-k, 10, c77);
    getKey();
    putLineDirect(10, 10, 49-k, 49, c0);
    putLineDirect(10, 49, 49-k, 10, c0);
  }

  return 0;

}
