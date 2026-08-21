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
**  PIXIE.C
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

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  const int SIZE = 30;

  setGfxMode(xRes, yRes, 24);
  setGfxPaging(-1);

  int xc = (xRes>>1)-1;
  int yc = (yRes>>1)-1;

  union vbeColor color1, color2, bc;
  color1.dWord = 0x006d71f6;
  color2.dWord = 0x00db7ddc;
  bc.dWord = 0x00400030;

  float xs = 0.;
  float ys = 0.;
  float cx = SIZE+5;
  float cy = SIZE+5;

  float xs2 = 0.;
  float ys2 = 0.;
  float cx2 = xRes-SIZE-5;
  float cy2 = yRes-SIZE-5;

  while( !keyPress() ){

    // Move pixie
    cx += xs;
    cy += ys;
    xs -= (cx-(float)(xc))/1107.;
    ys -= (cy-(float)(yc))/907.;

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-(float)(xc))/677.;
    ys2 -= (cy2-(float)(yc))/1707.;

    drawLight((int)cx, (int)cy, SIZE, color1);
    drawLight((int)cx2, (int)cy2, SIZE, color2);
    flipGfxPage();

  }
  getKey();

  return 0;

}

