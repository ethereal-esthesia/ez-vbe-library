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
**  COMETX.C
**  Line test
*/

#include <time.h>
#include "../supio.h"
#include "../gfx.h"

#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))

int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  setGfxMode(xRes, yRes, 8);
  int page = 0;
  vbeSetWritePage(1);

  int tail = 60;  // Tail length
  int index = 0;
  int k;
  int xc = xRes/2-1;
  int yc = yRes/2-1;

  float
    axs = 1./(float)xRes,
    ays = 2./(float)yRes,
    bxs = 3./(float)xRes,
    bys = 4./(float)yRes;
  float color = 16.;
  float colorLen = 32.;
  float cColor;
  float xs = 0.;
  float ys = 0.;
  int x[tail];
  int y[tail];
  float cx = 0.;
  float cy = 0.;

  float color2 = 16.;
  float colorLen2 = 40.;
  float cColor2;
  float xs2 = 0.;
  float ys2 = 0.;
  int x2[tail];
  int y2[tail];
  float cx2 = 0.;
  float cy2 = 0.;

  for(k = 0; k<tail; k++){
    x[k] = 0;
    y[k] = 0;
    x2[k] = 0;
    y2[k] = 0;
  }

  unsigned int
    xo,         // X origin
    yo,         // Y origin
    p,          // Plot destination
    bColor,      // Line color
    offset,     // Integer of outer-loop color offset
    barWidth;   // Width at ends of color bars
  float
    barSpeed,   // Number of pixels skipped by color bars
    aOffset;    // Actual outer-loop color offset

  xo = xRes/2-1;
  yo = yRes/2-1;
  barWidth = xRes*17/320;          // Width is 17 pixels at 320*x
  barSpeed = 70.*(float)(xRes)*1./320.;  // Travels 1 pixel per frame at 320*x

  float cl;

  while( !keyPress() )
  {
    cl = (float)uclock()/(float)UCLOCKS_PER_SEC;

    aOffset = barSpeed*cl;

    // Draw background
    if(aOffset>1000000)     // Overflow cap
      aOffset = .5;
    offset = (int) aOffset;

    for(p = 0; p<xRes; p++)
    {
      bColor = abs((int)(((p+offset)/barWidth)%30)-15)+16;
      putLineIndexed(xo, yo, xRes-1-p, yRes-1, bColor);
      putLineIndexed(xo, yo, 0, p*yRes/xRes, bColor);
      putLineIndexed(xo, yo, p, 0, bColor);
      putLineIndexed(xo, yo, xRes-1, yRes-1-(p*yRes/xRes), bColor);
    }

    // Comets
    color += 1./colorLen;
    color2 += 1./colorLen2;
    if(color>=240)
      color = 16.;

    // Move origin
    cx += xs;
    cy += ys;
    xs -= (cx-(float)(xc))*axs;
    ys -= (cy-(float)(yc))*ays;
    x[index] = (int)(cx+.5);
    y[index] = (int)(cy+.5);

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-(float)(xc))*bxs;
    ys2 -= (cy2-(float)(yc))*bys;
    x2[index] = (int)(cx2+.5);
    y2[index] = (int)(cy2+.5);

//    putLineIndex(x[(index+1)%tail], y[(index+1)%tail], x[(index+2)%tail], y[(index+2)%tail], 0);
//    putLineIndex(x2[(index+1)%tail], y2[(index+1)%tail], x2[(index+2)%tail], y2[(index+2)%tail], 0);

    cColor = color;
    cColor2 = color2;
    for(k = (index+2)%tail; k!=index; k=(k+1)%tail){
      putLineIndexed(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], cColor);
      putLineIndexed(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], cColor2);
      cColor += 1./colorLen/3;
      cColor2 += 1./colorLen2/3;
    }

    index = (1+index)%tail;

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }

  getKey();

  return 0;

}
