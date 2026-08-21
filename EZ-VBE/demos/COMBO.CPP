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


// Tests Mode-X resolutions and line-draw routines

#include "planar.h"

using namespace std;

int main(int argc, char* argv[])
{
  int
    screenWidth,
    screenHight;

  if(
    argc<=2 ||
    !cstrToVal(argv[1], screenWidth, 10) ||
    !cstrToVal(argv[2], screenHight, 10)
    )
  {
     putString("Combination Demo\n");
     putString("Usage: COMBO [SCREEN WIDTH  SCREEN HIGHT]\n");
     putString("  Accepted resolutions are:");
     putString("    320 * 200");
     putString("    320 * 240");
     putString("    400 * 300");
     putString("    512 * 384\n");
     putString("  The last two do not work properly on some hardware.\n");

     return 1;
  }

  if(setModePlanar(screenWidth, screenHight))
  {
    putString("Mode not supported.");
    return 1;
  }

  int tail = 60;  // Tail length
  int index = 0;
  int k;
  int xc = screenWidth/2-1;
  int yc = screenHight/2-1;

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

  xo = screenWidth/2-1;
  yo = screenHight/2-1;
  barWidth = screenWidth*17/320;          // Width is 17 pixels at 320*x
  barSpeed = float(screenWidth)*1./320.;  // Travels 1 pixel at a time at 320*x

  for(aOffset = .5; !keyPress(); aOffset += barSpeed)
  {
    // Draw background
    if(aOffset>1000000)     // Overflow cap
      aOffset = .5;
    offset = (int) aOffset;

    for(p = 0; p<screenWidth; p++)
    {
      bColor = abs(int(((p+offset)/barWidth)%30)-15)+16;
      putLineBuffer(xo, yo, screenWidth-1-p, screenHight-1, bColor);
      putLineBuffer(xo, yo, 0, p*screenHight/screenWidth, bColor);
      putLineBuffer(xo, yo, p, 0, bColor);
      putLineBuffer(xo, yo, screenWidth-1, screenHight-1-(p*screenHight/screenWidth), bColor);
    }

    // Comets
    color += 1./colorLen;
    color2 += 1./colorLen2;
    if(color>=240)
      color = 16.;

    // Move origin
    cx += xs;
    cy += ys;
    xs -= (cx-float(xc))/1107.;
    ys -= (cy-float(yc))/907.;
    x[index] = int(cx+.5);
    y[index] = int(cy+.5);

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-float(xc))/353.;
    ys2 -= (cy2-float(yc))/487.;
    x2[index] = int(cx2+.5);
    y2[index] = int(cy2+.5);

//    putLineBuffer(x[(index+1)%tail], y[(index+1)%tail], x[(index+2)%tail], y[(index+2)%tail], 0);
//    putLineBuffer(x2[(index+1)%tail], y2[(index+1)%tail], x2[(index+2)%tail], y2[(index+2)%tail], 0);

    cColor = color;
    cColor2 = color2;
    for(k = (index+2)%tail; k!=index; k=(k+1)%tail){
      putLineBuffer(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], cColor);
      putLineBuffer(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], cColor2);
      cColor += 1./colorLen/3;
      cColor2 += 1./colorLen2/3;
    }

    index = (1+index)%tail;

    sendBufferPlanar();
  }

  waitKey();

  vga.restore();  // Restore VGA settings at program start

  return 0;
}
