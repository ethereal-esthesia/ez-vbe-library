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
**  SINEPULS.C
**  Line test
*/

#include <time.h>
#include <math.h>
#include "../supio.h"
#include "../gfx.h"

const int GRAPH_COLOR = 16;
const int AXIS_COLOR = 3;
const int BG_COLOR = 0;

#undef abs
#define abs(x)  ((x)>=0 ? (x):-(x))


int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  supressLinearGfx = 1;

  setGfxMode(xRes, yRes, 8);

  int page = 0;
  vbeSetWritePage(1);

  float k, x, y = 0., t;

  float xStart = -3;
  float xEnd = 3;

  float yStart = -(xEnd-xStart)*3/8;
  float yEnd = -yStart;

  int q=4;
  int q2;

  for(q2=0;!keyPress();q2++)
  {
    for(k=0;k<xRes;k++)
    {
      t = y;
      x = k*(xEnd-xStart)/(xRes-1)+xStart;

      // Change this line to evaluated expression
      y = cos(x*(float)(q))*cos((float)(k+2*q2)/150)+cos((float)(2*k+2*q2)/300);

      y = (int)(yRes-(y-yStart)/(yEnd-yStart)*yRes-.5);
      if(y<0)
        y = 0;
      if(y>=yRes)
        y = yRes-1;
      if(k)
        putLineIndexed(k-1, t, k, y, 16+abs((q2>>1)%30-15));
    }
    for(k=0;k<xRes;k++)
    {
      t = y;
      x = k*(xEnd-xStart)/(xRes-1)+xStart;

      // Change this line to evaluated expression
      y = cos(x*(float)(q))*cos((float)(k+3*q2)/150)+cos((float)(2*k+2*q2)/150);

      y = (int)(yRes-(y-yStart)/(yEnd-yStart)*yRes-.5);

      if(y<0)
        y = 0;
      if(y>=yRes)
        y = yRes-1;
      if(k)
        putLineIndexed(k-1, t, k, y, 16+abs((q2>>2)%30-15));
    }
    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);
    for( k = 0; k<yRes; k++ )
      putXLineIndexed(0, k, xRes, 0);

  }
  getKey();

  return 0;

}
