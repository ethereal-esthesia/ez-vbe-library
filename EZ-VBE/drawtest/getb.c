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
**  GETB.C
*/

#include <time.h>
#include <math.h>
#include "../gfx.h"
#include "../supio.h"

#define linear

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
  setGraphicsMode(xRes, yRes, 24);

  struct vbeVideoBuffer buffer;
  vbeAllocateBuffer( xRes, yRes, 24, &buffer );
  struct vbeVideoBuffer buffer2;
  vbeAllocateBuffer( xRes, yRes, 24, &buffer2 );

  int register x;
  int register y;
  int z, zt;
  int page = 0;

  vbeFlipPageDouble(page = !page);
  union vbeColor color, gColor;

//  uclock();

float m=1.;float q=200.;

int xca = xRes/2, yca = yRes/3;
int xcb = xRes/2-(float)(yRes/2-yRes/3)*sqrt(3.)/2.,
    ycb = yRes/2+(float)(yRes/2-yRes/3)/2.;
int xcc = xRes/2+(float)(yRes/2-yRes/3)*sqrt(3.)/2.,
    ycc = ycb;

//do{
  for( z = 10; !keyPress(); z++ ){

    zt = (z%0x1fe)-0xff;
    color.component.b = zt<0 ? -zt:zt;
    color.component.b = 0;

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ ){

        float a = (float)(x-xca);
        float b = (float)(y-yca);
        float c = pow(a*a+b*b,q/(float)z)+.5;
//        float c = a*b*z+.5;
        if(c>255.) c = 255.;
        color.component.r = ~(unsigned char)c;
        color.component.g = color.component.r;
        color.component.b = color.component.g;
        color.component.g = 0;
color.component.b = 0;
//        color.component.r = (unsigned char)(c-((float)(int)(c/m))*m);

         a = (float)(x-xcb);
         b = (float)(y-ycb);
         c = pow(a*a+b*b,q/(float)z)+.5;
//        float c = a*b*z+.5;
        if(c>255.) c = 255.;
        gColor.component.g = ~(unsigned char)c;
        gColor.component.b = 0;
        gColor.component.r = 0;
//        color.component.r = (unsigned char)(c-((float)(int)(c/m))*m);

        color.component.r = color.component.r+gColor.component.r>255 ? 255:color.component.r+gColor.component.r;
        color.component.g = color.component.g+gColor.component.g>255 ? 255:color.component.g+gColor.component.g;
        color.component.b = color.component.b+gColor.component.b>255 ? 255:color.component.b+gColor.component.b;

         a = (float)(x-xcc);
         b = (float)(y-ycc);
         c = pow(a*a+b*b,q/(float)z)+.5;
//        float c = a*b*z+.5;
        if(c>255.) c = 255.;
        gColor.component.b = ~(unsigned char)c;
        gColor.component.r = 0;
        gColor.component.g = 0;
//        color.component.r = (unsigned char)(c-((float)(int)(c/m))*m);

        color.component.r = color.component.r+gColor.component.r>255 ? 255:color.component.r+gColor.component.r;
        color.component.g = color.component.g+gColor.component.g>255 ? 255:color.component.g+gColor.component.g;
        color.component.b = color.component.b+gColor.component.b>255 ? 255:color.component.b+gColor.component.b;

        vbePutPixelBuffer24(x, y, color, &buffer);
        color.dWord = ~color.dWord;
        vbePutPixelBuffer24(x, y, color, &buffer2);

      }

    }

#ifdef linear
    vbePutBufferLinear(0, 0, xRes, yRes, 0, 0, &buffer);
    vbeGetBufferLinear(z/5, z/7, xRes-(z/11+z/5), yRes-(z/13+z/7), z/5, z/7, &buffer2);
    for( x = (buffer2.ySize*buffer2.xSizeBytes)>>2; x>=0; x-- )
      buffer2.buffer[x] = ~(buffer2.buffer[x]);
    vbePutBufferLinear(z/5, z/7, xRes-(z/11+z/5), yRes-(z/13+z/7), z/5, z/7, &buffer2);
#else
    vbePutBuffer(0, 0, xRes, yRes, 0, 0, &buffer);
    vbeGetBuffer(z/5, z/7, xRes-(z/11+z/5), yRes-(z/13+z/7), z/5, z/7, &buffer2);
    for( x = (buffer2.ySize*buffer2.xSizeBytes)>>2; x>=0; x-- )
      buffer2.buffer[x] = ~(buffer2.buffer[x]);
    vbePutBuffer(z/5, z/7, xRes-(z/11+z/5), yRes-(z/13+z/7), z/5, z/7, &buffer2);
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
