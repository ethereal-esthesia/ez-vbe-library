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
**  XLINEB16.C
**  X-Line test
*/

#include <time.h>
#include "../gfx.h"
#include "../supio.h"

#define linear

int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  #ifndef linear
    supressLinearGraphics = 1;
  #endif

  if( setGraphicsMode(xRes, yRes, 16) )
    return 1;

  struct vbeVideoBuffer buffer;
  vbeAllocateBuffer(xRes, yRes, 16, &buffer);
  vbeClearBuffer(&buffer);

  unsigned int lastClock = clock();
  unsigned int pace = 3;
  int y, z, col;
  union vbeColor color;

  int page = 0;
  vbeSetWritePage(1);

  for( z = 0; !keyPress(); z+=(clock()-lastClock)/pace ){

    lastClock = clock();
    for( y = 0; y<yRes; y++ ){

      col = (y)/(xRes/320)+z;
      color.component.r = z+y;
      color.component.g = y-z;
      color.component.b = 50+z;
      vbePutXLineBuffer16(y, y, y>>2, vbeColorTo16(color), &buffer);
      vbePutXLineBuffer16(xRes-y-(y>>2), y, y>>2, vbeColorTo16(color), &buffer);

    }

#ifdef linear
    vbePutBufferLinear(0, 0, xRes, yRes, 0, 0, &buffer);
#else
    vbePutBuffer(0, 0, xRes, yRes, 0, 0, &buffer);
#endif

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }
  getKey();

  return 0;

}
