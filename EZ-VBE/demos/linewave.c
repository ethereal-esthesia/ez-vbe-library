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
**  LINEWAVE.C
**  Line test
*/

#include <time.h>
#include "../supio.h"
#include "../gfx.h"


const int PACE = 16;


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

  int page = 0;
  vbeSetWritePage(1);

  int xs, xe, ys, colOff;
  unsigned char col;
  xs = (xRes>>1)-1;
  ys = (yRes>>1)-1;

  for( colOff = 0; !kbhit(); colOff = uclock()*PACE/UCLOCKS_PER_SEC ){

    for( xe = 0; xe<xRes; xe++ ){

      col = ((xe>>4)+colOff)&0xff;
      putLineIndexed(xs, ys, xRes-1-xe, yRes-1, col);
      putLineIndexed(xs, ys, 0, xe*yRes/xRes, col);
      putLineIndexed(xs, ys, xe, 0, col);
      putLineIndexed(xs, ys, xRes-1, yRes-1-(xe*yRes/xRes), col);

    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }
  getKey();

  return 0;

}
