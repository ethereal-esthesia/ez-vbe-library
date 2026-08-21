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
**  LIGHTB8.C
*/

#include <time.h>
#include <math.h>
#include "../gfx.h"
#include "../supio.h"

//#define linear

int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }



  #ifndef linear
    supressLinearGraphics = 1;
  #endif
  setGraphicsMode(xRes, yRes, 8);

  struct vbeVideoBuffer buffer;
  vbeAllocateBuffer( xRes, yRes, 8, &buffer );
  struct vbeVideoBuffer buffer2;
  vbeAllocateBuffer( xRes, yRes, 8, &buffer2 );

  int register x;
  int register y;
  float f;
  unsigned int c, c2;
  int z, zt;
  int page = 0;

  vbeFlipPageDouble(page = !page);

//  uclock();

float m=1.;float q=100.;

int xca = xRes/2, yca = yRes/2;

//do{
  for( z = 10; !keyPress(); z++ ){

    zt = (z%0x1fe)-0xff;

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ ){

        f = pow((x-xca)*(x-xca)+(y-yca)*(y-yca), q/(float)z)+.5;
        c = (unsigned int)(f>15. ? 15.:f);
        c2 = c + 0x10;
        c = 0x0f-c;
        c += 0x10;

        vbePutPixelBuffer8(x, y, c, &buffer);
        vbePutPixelBuffer8(x, y, c2, &buffer2);

      }

    }

#ifdef linear
    vbePutBufferLinear(0, 0, xRes, yRes, 0, 0, &buffer);
    vbePutBufferLinear(z/5, z/7, xRes-(z/11), yRes-(z/13), 0, 0, &buffer2);
#else
    vbePutBuffer(0, 0, xRes, yRes, 0, 0, &buffer);
//    vbePutBuffer(z/5, z/7, xRes-(z/11), yRes-(z/13), 0, 0, &buffer2);
#endif

//getKey();

    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }

  m++;

//} while ( getKey() != '\x20' );

//  printf("%f\n", (float)uclock()/UCLOCKS_PER_SEC);

  return 0;

}
