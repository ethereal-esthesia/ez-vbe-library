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
**  LINEWAVE2.C
*/

#include <math.h>
#include <time.h>
#include "../supio.h"
#include "../gfx.h"


//#define bankedMode


const int PACE = 64;


int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  #ifdef bankedMode
    supressLinearGfx = 1;
  #endif

  if( setGfxMode(xRes, yRes, 32) )
    return 1;
  setGfxPaging(2);

  unsigned long col;
  int xs, xe, ys, colOff;
  xs = (xRes>>1)-1;
  ys = (yRes>>1)-1;
int s, t = 0;
//unsigned char l;

  for( colOff = 0; !kbhit(); colOff = uclock()*PACE/UCLOCKS_PER_SEC ){

t++;
t &= 0x1ff;
if(t>=0x100)
  s = 0x1ff-t;
else
  s = t;

    for( xe = 0; xe<xRes; xe++ ){

//l = cos(xe*3.14/xRes*2.-3.14)*255;

      col = hlsToColor((xe>>1)+colOff, ((xe)<<8)/xRes, s);

      putLineDirect(xs, ys, xRes-1-xe, yRes-1, col);
      putLineDirect(xs, ys, 0, xe*yRes/xRes, col);
      putLineDirect(xs, ys, xe, 0, col);
      putLineDirect(xs, ys, xRes-1, yRes-1-(xe*yRes/xRes), col);

    }

    flipGfxPage();

  }
  getKey();

  return 0;

}
