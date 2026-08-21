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
**  XLINED.C
**  Direct-plot x-line test
*/

#include <time.h>
#include "../gfx.h"
#include "../supio.h"

void demo( int xRes, int yRes )
{

  vbeClearVideo(2);
  unsigned int lastClock = clock();
  unsigned int pace = 3;
  int y, z, col;
  union vbeColor color;

  int page = 0;
//  vbeSetWritePage(1);

  for( z = 0; !keyPress(); z+=(clock()-lastClock)/pace ){

    lastClock = clock();
    for( y = 0; y<yRes; y++ ){

      col = (y)/(xRes/320)+z;
      color.component.r = z+y;
      color.component.g = y-z;
      color.component.b = 50+z;
      putXLineDirect(y, y, y>>2, color);
      putXLineDirect(xRes-y-(y>>2), y, y>>2, color);

    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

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

  supressLinearGraphics = 0;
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
