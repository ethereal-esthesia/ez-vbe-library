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
**  PLOT.C
**  Plot test
*/

#include <stdio.h>
#include <time.h>
#include "../gfx.h"
#include "../supio.h"

int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  if( setGfxMode(xRes, yRes, 8) )
    return 1;
  setGfxPaging(2);


  int register x;
  int register y;
  int z, col;

  unsigned int pace = 30;

  for( z = 0; !keyPress(); z = uclock()*pace/UCLOCKS_PER_SEC ){

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ ){
        col = (x+y)/(xRes/320)+z;
        col = col%16-8;
        col = col<0 ? -col:col;
        putPixelIndexed(x, y, col+23);
      }

    }

    flipGfxPage();

  }
  getKey();

  return 0;

}
