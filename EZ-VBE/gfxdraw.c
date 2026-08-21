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


#include "stdlib.h"
#include "stdio.h"
#include "supio.h"





#include "gfxdraw.h"

#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))

unsigned long hlsToColor( unsigned char hue, unsigned char lum, unsigned char sat )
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

  return (r<<16)|(g<<8)|b;

}

unsigned long hsbToColor( unsigned char hue, unsigned char sat, unsigned char bri )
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

  return (r<<16)|(g<<8)|b;

}

void putLineIndexed( int xStart, int yStart, int xEnd, int yEnd, unsigned char index )
{

  /* Always start with lesser X value */
  if( xEnd<xStart )
  {

    int t;

    t = xStart;
    xStart = xEnd;
    xEnd = t;

    t = yStart;
    yStart = yEnd;
    yEnd = t;

  }

  int x = xStart;
  int den = yEnd>yStart ? yEnd-yStart:yStart-yEnd;
  den++;
  int addNum = xEnd-xStart;
  addNum++;
  int addInt = addNum/den;
  addNum %= den;
  int segNum = 0;

  int y;

  if( yStart<yEnd ){

    /* Incremental y-orientation */
    for( y = yStart; y<=yEnd; y++ )
    {

      int length = addInt;
      length++;
      int lastX = x;
      x += addInt;
      segNum += addNum;

      if( segNum==den ){
        segNum = 0;
        x++;
      }
      else if( segNum==0 ){
        length--;
      }
      else if( segNum>den ){
        segNum -= den;
        length++;
        x++;
      }

      putXLineIndexed(lastX, y, length, index);

    }

  }
  else{

    /* Decremental y-orientation */
    for( y = yStart; y>=yEnd; y-- )
    {

      int length = addInt;
      length++;
      int lastX = x;
      x += addInt;
      segNum += addNum;

      if( segNum==den ){
        segNum = 0;
        x++;
      }
      else if( segNum==0 ){
        length--;
      }
      else if( segNum>den ){
        segNum -= den;
        length++;
        x++;
      }

      putXLineIndexed(lastX, y, length, index);

    }

  }

}

void putLineDirect( int xStart, int yStart, int xEnd, int yEnd, unsigned long color )
{

  /* Always start with lesser X value */
  if( xEnd<xStart )
  {

    int t;

    t = xStart;
    xStart = xEnd;
    xEnd = t;

    t = yStart;
    yStart = yEnd;
    yEnd = t;

  }

  int x = xStart;
  int den = yEnd>yStart ? yEnd-yStart:yStart-yEnd;
  den++;
  int addNum = xEnd-xStart;
  addNum++;
  int addInt = addNum/den;
  addNum %= den;
  int segNum = 0;

  int y;

  if( yStart<yEnd ){

    /* Incremental y-orientation */
    for( y = yStart; y<=yEnd; y++ )
    {

      int length = addInt;
      length++;
      int lastX = x;
      x += addInt;
      segNum += addNum;

      if( segNum==den ){
        segNum = 0;
        x++;
      }
      else if( segNum==0 ){
        length--;
      }
      else if( segNum>den ){
        segNum -= den;
        length++;
        x++;
      }

      putXLineDirect(lastX, y, length, color);

    }

  }
  else{

    /* Decremental y-orientation */
    for( y = yStart; y>=yEnd; y-- )
    {

      int length = addInt;
      length++;
      int lastX = x;
      x += addInt;
      segNum += addNum;

      if( segNum==den ){
        segNum = 0;
        x++;
      }
      else if( segNum==0 ){
        length--;
      }
      else if( segNum>den ){
        segNum -= den;
        length++;
        x++;
      }

      putXLineDirect(lastX, y, length, color);

    }

  }

}
