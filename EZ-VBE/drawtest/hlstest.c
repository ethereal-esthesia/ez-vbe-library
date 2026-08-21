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
**  HLSTEST.C
*/

#include <time.h>
#include "../gfx.h"
#include "../supio.h"


#define bankedmode

#undef min
#undef max
#undef abs
#define min(x, y) ((x)<(y) ? (x):(y))
#define max(x, y) ((x)>(y) ? (x):(y))
#define abs(x)    ((x)>=0 ? (x):-(x))


union vbeColor getHls( unsigned char index, unsigned char hue, unsigned char lum, unsigned char sat )
{

  int r, g, b;
  int iLum = lum-0x80;

  // Set hue
  r = 0x2ff-((int)(hue)*6);
  r = max( 0, min( 0xff, abs(r)-0x100 ) );
  g = 0x2ff-((((int)(hue)-0x55)&0xff)*6);
  g = max( 0, min( 0xff, abs(g)-0x100 ) );
  b = 0x2ff-((((int)(hue)-0xaa)&0xff)*6);
  b = max( 0, min( 0xff, abs(b)-0x100 ) );

  // Set luminescence
  r += (iLum*(iLum<0 ? r:(0xff^r)))>>7;
  g += (iLum*(iLum<0 ? g:(0xff^g)))>>7;
  b += (iLum*(iLum<0 ? b:(0xff^b)))>>7;

  // Set saturation
  r += ((int)(0xff^sat)*((int)(lum)-(int)(r)))>>8;
  g += ((int)(0xff^sat)*((int)(lum)-(int)(g)))>>8;
  b += ((int)(0xff^sat)*((int)(lum)-(int)(b)))>>8;

  union vbeColor c;
  c.component.r = (unsigned char)r;
  c.component.g = (unsigned char)g;
  c.component.b = (unsigned char)b;
  return c;

}

union vbeColor getHsb( unsigned char index, unsigned char hue, unsigned char sat, unsigned char bri )
{

  int r, g, b;

  // Set hue
  r = 0x2ff-((int)(hue)*6);
  r = max( 0, min( 0xff, abs(r)-0x100 ) );
  g = 0x2ff-((((int)(hue)-0x55)&0xff)*6);
  g = max( 0, min( 0xff, abs(g)-0x100 ) );
  b = 0x2ff-((((int)(hue)-0xaa)&0xff)*6);
  b = max( 0, min( 0xff, abs(b)-0x100 ) );

  // Set brightness
  r = (bri*r)>>8;
  g = (bri*g)>>8;
  b = (bri*b)>>8;

  // Set saturation
  r += ((int)(0xff^sat)*((int)(bri)-(int)(r)))>>8;
  g += ((int)(0xff^sat)*((int)(bri)-(int)(g)))>>8;
  b += ((int)(0xff^sat)*((int)(bri)-(int)(b)))>>8;

  union vbeColor c;
  c.component.r = (unsigned char)r;
  c.component.g = (unsigned char)g;
  c.component.b = (unsigned char)b;
  return c;

}

void test( int xRes, int yRes )
{

  union vbeColor pal[256];

  int x, y, k;

  for( y = 0; y<yRes; y++ )
    for( x = 0; x<xRes; x++ )
      putPixelIndexed(x, y, (x<<8)/xRes);

  unsigned char l = 0;

  for( ; !keyPress(); l++ ){

    for( k = 1; k<256; k++ )
      pal[k] = getHls(k, k+l, k, 255);

    vbePutPaletteSynced(1, 255, pal);

  }
  getKey();

  for( ; !keyPress(); l++ ){

    for( k = 1; k<256; k++ )
      pal[k] = getHls(k, k+l, 128, k);

    vbePutPaletteSynced(1, 255, pal);

  }

  getKey();

}


int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){
    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);
  }

  if( setGraphicsMode(xRes, yRes, 8) )
    return 1;

  test(xRes, yRes);

  return 0;

}
