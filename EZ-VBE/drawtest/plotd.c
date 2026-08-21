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
**  PLOTD.C
**  Direct-plot test
*/

#include <time.h>
#include "../gfx.h"
#include "../supio.h"


void demo( int xRes, int yRes )
{

  /* unsigned int lastClock = clock(); */

  int x, y, z, zt;
  union vbeColor color;

  int page = 0;
  vbeSetWritePage(1);

  uclock();

  for( z = 0; !keyPress(); z = (uclock()<<8)/UCLOCKS_PER_SEC ){

    zt = (z%0x1fe)-0xff;
    color.component.b = zt<0 ? -zt:zt;

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ ){

        color.component.r = x;
        color.component.g = y;

        putPixelDirect(x, y, color);

      }

    }

    vbeSetWritePage(page);
    vbeFlipPage(page = !page);

  }
  getKey();

}


int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  supressLinearGraphics = 1;
  setGraphicsMode(xRes, yRes, 15);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 16);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 24);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 32);
  demo(xRes, yRes);

  supressLinearGraphics = 1;
  setGraphicsMode(xRes, yRes, 15);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 16);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 24);
  demo(xRes, yRes);
  setGraphicsMode(xRes, yRes, 32);
  demo(xRes, yRes);

  return 0;

}
