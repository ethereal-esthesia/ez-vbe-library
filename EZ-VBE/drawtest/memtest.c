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
**  MEMTEST.C
*/

#include <stdio.h>
#include <sys/farptr.h>   /* For far pointer routines */
#include "../gfx.h"
#include "../supio.h"


int main( int argc, char *argv[] )
{

  int xRes = 800;
  int yRes = 600;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  setGfxMode(xRes, yRes, 15);

  int t1, t2, t3, t4;
  t1 = 0x00123456;
  t2 = 0x0056789a;
  t3 = 0x00345678;
  t4 = 0x00789abc;

  extern int vbeLinearSelector;

  _farsetsel(vbeLinearSelector);
  _farnspokel(0, t1);
  _farnspokel(1, t2);
  _farnspokel(2, t3);
  _farnspokel(3, t4);

  int k;
  for( k = 0; ; k += 0x10000 ){

//    printf("%iK\n", k>>10);
//    getKey();
    _farnspokel(k, t1);
    if( _farnspeekl(k)!=t1 )
      break;

  }

  vbeSetMode(0);
  printf("Result of memory test: %iK\n", k>>10);
  getKey();

  return 0;

}
