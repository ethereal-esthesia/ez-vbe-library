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
**  FLOW.C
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

  int xRes = 800;
  int yRes = 600;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  setGfxMode(xRes, yRes, 8);

  unsigned int register x;
  unsigned int register y;

  unsigned int mNum = 3;
  int color;
  int zoom = 1;
  int move = 6;
  int key;
  unsigned int z=1;
  unsigned int add=3;
  int page = 0;
  vbeSetWritePage(1);

  int xOff = 0, yOff = 0, cOff = 1;

  for(;;){
    for( ; !keyPress(); z+=add ){
      for( y = 0; y<yRes; y++ ){
        for( x = 0; x<xRes;x++ ){
          color = nabs(((yOff+((int)y-yRes/2)*zoom))*((xOff+((int)x-xRes/2)*zoom))*((-(yOff+((int)y-yRes/2)*zoom))+z)*mNum)%mNum;
          putPixelIndexed(x, y, (color)*72+32+cOff%24);
        }
      }
      vbeSetWritePage(page);
      vbeFlipPageDouble(page = !page);

    }
    key = getKey();

    switch (key){

    case 27: // Escape
      return 0;
      break;

    case '<':
      add--;
      break;

    case '>':
      add++;
      break;

    case 'C':
    case 'c':
      cOff++;
      break;

    case 'H':
    case 'h':
      yOff = 0;
      xOff = 0;
      break;

    case 'R':
    case 'r':
      yOff = 0;
      xOff = 0;
      move = 6;
      zoom = 1;
      z = 1;
      add = 3;
      break;

    case '-':
      zoom++;
      break;

    case '+':
    case '=':
      if( zoom>1 )
        zoom--;
      break;

    case 328: // Up Arrow
      yOff -= zoom*move;
      break;

    case 336: // Down Arrow
      yOff += zoom*move;
      break;

    case 329: // Page Up
      yOff -= zoom*yRes;
      break;

    case 337: // Page Down
      yOff += zoom*yRes;
      break;

    case 331: // Left Arrow
      xOff -= zoom*move;
      break;

    case 333: // Right Arrow
      xOff += zoom*move;
      break;

    }

  }

  return 0;

}
