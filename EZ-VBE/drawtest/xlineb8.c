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
**  XLINEB8.C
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

  if( setGraphicsMode(xRes, yRes, 8) )
    return 1;

  struct vbeVideoBuffer buffer;
  vbeAllocateBuffer(xRes, yRes, 8, &buffer);
  vbeClearBuffer(&buffer);

  int register y;
  int z;
  int col;

  unsigned int lastClock = clock();
  unsigned int pace = 3;
  int page = 0;
  int off = 64;

  for( z = 0; !keyPress(); z+=(clock()-lastClock)/pace ){
        off--;
    lastClock = clock();
    for( y = 0; y<yRes; y++ ){

      col = (y)/(xRes/320)+z;
      vbePutXLineBuffer8(y, y, y>>2, col, &buffer);
      vbePutXLineBuffer8(xRes-y-(y>>2), y, y>>2, col, &buffer);

    }

#ifdef linear
    vbePutBufferLinear(0, 0, xRes, yRes, 0, 0, &buffer);
#else
    vbePutBuffer(0, 0, xRes, yRes, 0, 0, &buffer);
#endif

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }

  return 0;

}
