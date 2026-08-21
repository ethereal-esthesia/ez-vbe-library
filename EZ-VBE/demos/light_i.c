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
**  LIGHT_I.C
*/

#include <math.h>
#include "../graphics.h"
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

  setGraphicsMode(xRes, yRes, 8);

  int x = 0;
  int y = 0;

  while( y!=yRes )
  {

    putPixelIndex(x, y, (int)(sqrt((double)(pow(abs(x-xRes/2),2)+pow(abs(y-yRes/2),2))))/12%216+32);
    x++;
    if( x==xRes ){
      y++;
      x = 0;
    }

  }

  getKey();

  return 0;

}
