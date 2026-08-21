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
**  SPEED.C
*/

#include <stdio.h>
#include <stdlib.h>  /* For rand functions */
#include <time.h>
#include "../gfx.h"
#include "../supio.h"

#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))

int rnd()
{

  int r = 0;
  int k;

  for( k = 0; k<30; k+=5 )
    r ^= ((rand()/3+random()))<<k;

  r &= 0x7fffffff;

  return r;

}

unsigned long transpose( color, color2 )
{
  unsigned long sum;

  sum = (color&0x007f7f7f)+(color2&0x007f7f7f);
  color &= 0x00808080;
  color2 &= 0x00808080;
  color += color2;
  color2 = color;
  color2 &= 0x01010100;
  color2 >>= 8;
  color -= color2;
  sum |= color;
  color2 += 0x77777777;
  return sum;
}

unsigned long transpose2( color, color2 )
{
  unsigned long sum;

  /* Add r and b components */
  sum = (color2&0x00ff00ff) + (color&0x00ff00ff);
  if( sum&0x01000000 )
    sum |= 0x00ff0000;
  if( sum&0x00000100 )
    sum |= 0x000000ff;
  sum &= 0x00ff00ff;

  /* Add g component */
  color &= 0x0000ff00;
  color2 &= 0x0000ff00;
  color += color2;
  if( color&0x00010000 )
    color = 0x0000ff00;

  sum |= color;
  return sum;
}

int main()
{

  uclock();
  long long times = 0;
  long long c;



  c = uclock();
  while( !keyPress() ){

    unsigned long color = 0x00ffffff;
    unsigned long color2 = 0x00ffffff;
    transpose(color, color2);
    times++;

  }
  c = uclock()-c;

  getKey();
  printf("%f\n", times/((float)c/UCLOCKS_PER_SEC));

  times = 0;

  c = uclock();
  while( !keyPress() ){

    unsigned long color = 0x00ffffff;
    unsigned long color2 = 0x00ffffff;
    transpose2(color, color2);
    times++;

  }
  c = uclock()-c;

  getKey();
  printf("%f\n", times/((float)c/UCLOCKS_PER_SEC));

  return 0;

}
