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
**  GRADIENT.C
**  Plot test
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>  /* For rand functions */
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


void setGreyPalette()
{

  /* Grey-scale palette */
  union vbeColor pal[256];
  int k;
  for( k = 0; k<256; k++ )
    pal[k].dWord = k|(k<<8)|(k<<16);
  vbePutPalette(0, 256, pal);

}

char i( int i )
{

  return i;

}

int main( int argc, char *argv[] )
{

  int xRes = 1280;
  int yRes = 960;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10);
    yRes = cstrToInt(argv[2], 10);

  }

  setGfxMode(xRes, yRes, 8);
  setGreyPalette();

//      putPixelIndexed(x, y, 255-(abs(255*((x/xRes)+(y/yRes))-255)));

  float x, y;

/*

  for( y = 0; y<yRes; y++ )
    for( x = 0; x<xRes/3; x++ )
      putPixelIndexed(x, y, 255*(y/yRes));
  for( y = 0; y<yRes; y++ )
    for( x = xRes/3; x<2*xRes/3; x++ )
      putPixelIndexed(x, y, min(255,255*(y/yRes)*2));
  for( y = 0; y<yRes; y++ )
    for( x = 2*xRes/3; x<xRes; x++ )
      putPixelIndexed(x, y, min(255,255*(y/yRes)*1));

*/

  int totalLines = min(256, xRes/5-1);
  int lineInc = (256<<8)/totalLines;
  int line;

  for( x = 0, line = 0; x<totalLines; x++, line += lineInc ){
    for( y = 0; y<960; y++ ){
      putPixelIndexed(x*5, y, (line>>8));
      putPixelIndexed(5+x*5+1, y, 255-(line>>8));
    }
  }

  getKey();

  return 0;

}
