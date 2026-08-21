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
**  GETD.C
**  Direct-plot get-pixel test
*/

#include <time.h>
#include <math.h>
#include "../gfx.h"
#include "../supio.h"


void demo( int xRes, int yRes )
{

  int x, y, z, zt, xc, yc;

//  int page = 0;
  union vbeColor color;
  union vbeColor gColor;

//  uclock();

  for( z = 1; !keyPress(); z++ ){

    zt = (z%0x1fe)-0xff;
    color.component.b = zt<0 ? -zt:zt;
    color.component.b = 0;

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ ){

        xc = z<<1; yc = z<<1;
        float a = (float)(x-(xc));
        float b = (float)(y-(yc));
        float c = pow(a*a+b*b,60./(float)z)+.5;
        if(c>255.) c = 255.;
        color.component.r = ~(unsigned char)c;
        color.component.g = color.component.r*(int)((float)z/20);
        color.component.b = color.component.g;
//        color.component.g =0;
        color.component.b =0;

        gColor = getPixelDirect(x, y);

        color.component.r = color.component.r+gColor.component.r>255 ? 255:color.component.r+gColor.component.r;
        color.component.g = color.component.g+gColor.component.g>255 ? 255:color.component.g+gColor.component.g;
        color.component.b = color.component.b+gColor.component.b>255 ? 255:color.component.b+gColor.component.b;

        putPixelDirect(x, y, color);

      }

    }

//    vbeSetWritePage(page);
//    vbeFlipPage(page = !page);

  }
  getKey();

}


int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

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
