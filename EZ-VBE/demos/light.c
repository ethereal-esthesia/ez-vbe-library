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
**  LIGHT.C
**  Plot test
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


void drawLight( int x, int y, int radius, union vbeColor color )
{

  union vbeColor c;
  float div = (float)radius/256.;

  int k, l;
  for( k = 1; k<radius; k++ ){
    for( l = 1; l<radius; l++ ){

      float intensity = (255.5-sqrt(k*k+l*l)/div);
      if( intensity<0. )
        intensity = 0.;
      unsigned short intensityW = (unsigned short)intensity;
      c.component.r = (intensityW*color.component.r)>>8;
      c.component.g = (intensityW*color.component.g)>>8;
      c.component.b = (intensityW*color.component.b)>>8;
      transposePixelDirect(x-k, y-l, c);
      transposePixelDirect(x+k-1, y-l, c);
      transposePixelDirect(x-k, y+l-1, c);
      transposePixelDirect(x+k-1, y+l-1, c);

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

  setGfxMode(xRes, yRes, 24);
  setGfxPaging(3);

  int xc = xRes>>1;
  int yc = yRes>>1;
  union vbeColor color1, color2, bc;
  color1.dWord = 0x00f196ad;
  color2.dWord = 0x0096adf1;
  bc.dWord = 0x00003030;

  int k;
  for( k = 10; k<100; k++ ){

    int c = clock()+(CLOCKS_PER_SEC>>6);
    int y;
    for( y = 0; y<yRes; y++ )
      putXLineDirect(0, y, xRes, bc);
    drawLight(xc-50, yc, k, color1);
    drawLight(xc+50, yc, k, color2);
    flipGfxPage();
    while( clock()<c )
      ;

  }

  getKey();

  return 0;

}
