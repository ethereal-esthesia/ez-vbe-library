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
**  HMOIRE.C
**  Plot test
*/

#include <time.h>
#include "../gfx.h"
#include "../supio.h"


int nabs(int n)
{
  if(n<-2147483647l)
   return 0;
  if(n<0)
    return -1*n;
  return n;
}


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
  int mNum = 3;
  unsigned char color;
  int lightness = 2;

  int l, x, y;
  for( l = mNum; !keyPress(); l += mNum ){

    for( y=0; y<yRes; y++ ){
      for( x=0; x<xRes; x++ ){
        color = nabs((y*x*(xRes-x)*(yRes-y)*l))%mNum+16+lightness;
        putPixelIndexed(x, y, color);
      }
    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }
  getKey();
return 0;
  page = 0;
  for( l = mNum; !keyPress(); l += mNum ){

    for( y = 0; y<yRes; y++ ){
      for( x = 0; x<xRes; x++ ){
        color = nabs((y*x*(xRes-x)*(yRes-y)*l))%mNum+16+lightness;
        vbePutPixel8(x, y, color);
      }
    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }
  getKey();

  supressLinearGfx = 0;
  setGfxMode(xRes, yRes, 8);
  for( l = mNum; !keyPress(); l += mNum ){

    for( y=0; y<yRes; y++ ){
      for( x=0; x<xRes; x++ ){
        color = nabs((y*x*(xRes-x)*(yRes-y)*l))%mNum+16+lightness;
        putPixelIndexed(x, y, color);
      }
    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }
  getKey();

  page = 0;
  for( l = mNum; !keyPress(); l += mNum ){

    for( y = 0; y<yRes; y++ ){
      for( x = 0; x<xRes; x++ ){
        color = nabs((y*x*(xRes-x)*(yRes-y)*l))%mNum+16+lightness;
        vbePutPixelLinear8(x, y, color);
      }
    }

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }


  return 0;

}
