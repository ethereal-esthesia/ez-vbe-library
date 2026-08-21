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
**  RESIZE.C
**  Resize test
*/

#include "../supio.h"
#include "../gfx.h"

int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  xRes <<= 1;
  yRes <<= 1;

  setGraphicsMode(xRes>>1, yRes>>1, 32);
  struct vbeVideoBuffer scale;
  struct vbeVideoBuffer video;
  vbeAllocateBuffer( xRes, yRes, 32, &scale );
  vbeAllocateBuffer( xRes>>1, yRes>>1, 32, &video );

  int tail = 80;  // Tail length
  int index = 0;
  int k;
  int xc = xRes/2-1;
  int yc = yRes/2-1;

  float color = 32.;
  float colorLen = 80.;
  float cColor;
  float xs = 0.;
  float ys = 0.;
  int x[tail];
  int y[tail];
  float cx = 0.;
  float cy = 0.;

  float color2 = 16.;
//  float colorLen2 = 40.;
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

  while( !keyPress() )
  {

    vbeFlipPageDouble(0);

    color += 1./colorLen;
    if(color>=240.)
      color = 32.;

    // Move origin
    cx += xs;
    cy += ys;
    xs -= (cx-(float)(xc))/1107.;
    ys -= (cy-(float)(yc))/907.;
    x[index] = (int)(cx+.5);
    y[index] = (int)(cy+.5);

    cx2 += xs2;
    cy2 += ys2;
    xs2 -= (cx2-(float)(xc))/353.;
    ys2 -= (cy2-(float)(yc))/487.;
    x2[index] = (int)(cx2+.5);
    y2[index] = (int)(cy2+.5);

//    putLineBufferIndexed(x[(index+1)%tail], y[(index+1)%tail], x[(index+2)%tail], y[(index+2)%tail], 0);
    putLineIndexed(x2[(index+1)%tail], y2[(index+1)%tail], x2[(index+2)%tail], y2[(index+2)%tail], 0);

    cColor = color;
    cColor2 = color2;
    for(k = (index+2)%tail; k!=index; k=(k+1)%tail){
      putLineIndexed(x[k], y[k], x[(k+1)%tail], y[(k+1)%tail], cColor);
      putLineIndexed(x2[k], y2[k], x2[(k+1)%tail], y2[(k+1)%tail], cColor2);
      cColor += .2;
      cColor2 += .2;
    }

    index = (1+index)%tail;

  }
  getKey();

  return 0;

}
