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
**  LINE.C
**  Line test
*/

#include <time.h>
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

  setGfxMode(xRes, yRes, 8);

  int k, i, j;

  for( k = 0; k<=20; k++ ){

    i = k*(yRes-1)/40;
    j = k*(xRes-1)/40;
    putLineIndexed((xRes>>1)+j, yRes-1, xRes-1, yRes-1-i, 32+k);
    putLineIndexed((xRes>>1)+j, 0, xRes-1, i, 32+k);
    putLineIndexed((xRes>>1)-j, yRes-1, 0, yRes-1-i, 32+k);
    putLineIndexed((xRes>>1)-j, 0, 0, i, 32+k);

  }
/*  for( k = 0; k<yRes; k +=40 ){

    putLineIndex(0, 0,  xRes-1, k, 15);

  }
*/
  getKey();

  return 0;

}
