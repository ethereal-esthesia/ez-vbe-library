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
**  LINETEST.C
**  Line test
*/

#include <time.h>
#include "../supio.h"
#include "../gfx.h"


void drawBox()
{

  putLineIndexed(10, 10, 49, 10, 88);
  putLineIndexed(49, 10, 49, 49, 88);
  putLineIndexed(49, 49, 10, 49, 88);
  putLineIndexed(10, 49, 10, 10, 88);

}


int main( int argc, char *argv[] )
{

  int xRes = 320;
  int yRes = 240;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  setGraphicsMode(xRes, yRes, 8);
  vbeSetWritePage(0);

  putLineIndexed(0, 0, xRes-1, 0, 77);
  putLineIndexed(xRes-1, 0, xRes-1, yRes-1, 77);
  putLineIndexed(xRes-1, yRes-1, 0, yRes-1, 77);
  putLineIndexed(0, yRes-1, 0, 0, 77);

  drawBox();
  int k;
  for( k = 0; k<50; k++ ){
    putLineIndexed(10, 10, 49, 49-k, 77);
    putLineIndexed(10, 49, 49, 10+k, 77);
    getKey();
    putLineIndexed(10, 10, 49, 49-k, 0);
    putLineIndexed(10, 49, 49, 10+k, 0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineIndexed(10, 10+k, 49, 49, 77);
    putLineIndexed(10, 49-k, 49, 10, 77);
    getKey();
    putLineIndexed(10, 10+k, 49, 49, 0);
    putLineIndexed(10, 49-k, 49, 10, 0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineIndexed(10+k, 10, 49, 49, 77);
    putLineIndexed(10+k, 49, 49, 10, 77);
    getKey();
    putLineIndexed(10+k, 10, 49, 49, 0);
    putLineIndexed(10+k, 49, 49, 10, 0);
  }
  drawBox();
  for( k = 0; k<50; k++ ){
    putLineIndexed(10, 10, 49-k, 49, 77);
    putLineIndexed(10, 49, 49-k, 10, 77);
    getKey();
    putLineIndexed(10, 10, 49-k, 49, 0);
    putLineIndexed(10, 49, 49-k, 10, 0);
  }

  return 0;
}
