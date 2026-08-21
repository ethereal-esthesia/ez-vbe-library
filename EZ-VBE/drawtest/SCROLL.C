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
**  SCROLL.C
*/

#include "../gfx.h"
#include "../supio.h"

int writePage = 1;
int viewPage = 0;
int toViewPage = -1;

#define vbeVerticalRefresh (inportb(0x3da)&0x08)    /* Vertical refresh in effect if nonzero */

void flipViewPage()
{
//  if( toViewPage==-1 )
//    return;
  vbeFlipPage(toViewPage);
  viewPage = toViewPage;
  toViewPage = -1;
}

void flipWritePage()
{
  toViewPage = writePage;
  writePage++;
  if( writePage==3 )
    writePage = 0;
  if( writePage==viewPage ){
    writePage++;
    if( writePage==3 )
      writePage = 0;
  }
  vbeSetWritePage(writePage);
}

void flipViewPage3()
{
  viewPage++;
  if( viewPage==3 )
    viewPage = 0;
  vbeFlipPage(viewPage);
  toViewPage = -1;
}

void flipWritePage3()
{
  if( toViewPage==1 ){
    while( !vbeVerticalRefresh )
      ;
    flipViewPage3();
  }
  writePage++;
  if( writePage==3 )
    writePage = 0;
  vbeSetWritePage(writePage);
  toViewPage = 1;
}


int main( int argc, char *argv[] )
{

  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  //supressLinearGraphics = 1;
  if( setGfxMode(xRes, yRes, 8) )
    return 1;
  setGfxPaging(2);

  int register x;
  int register y;
  int z;

  /* Multi-buffering */
  for( z = 0; !keyPress(); z += 16 ){

    for( y = 0; y<yRes; y++ ){

      if( toViewPage!=-1 )
        if( vbeVerticalRefresh )
          flipViewPage();

      for( x = 0; x<xRes; x++ )
//        putPixelIndexed(x, y, (((y+z)>>3)&7)==7 ? 15:0);
        putPixelIndexed(x, y, y+z);

    }
    flipGfxPage();

  }
  getKey();

  /* Triple-buffering */
  viewPage = 0;
  writePage = 1;
  toViewPage = -1;
  vbeFlipPage(0);
  vbeSetWritePage(1);
  for( z = 0; !keyPress(); z += 16 ){

    for( y = 0; y<yRes; y++ ){

      if( toViewPage!=-1 )
        if( vbeVerticalRefresh )
          flipViewPage3();

      for( x = 0; x<xRes; x++ )
//        putPixelIndexed(x, y, (((y+z)>>3)&7)==7 ? 15:0);
        putPixelIndexed(x, y, y+z);
    }
    flipWritePage3();

  }
  getKey();

  /* Double-buffering */
  int page = 0;
  vbeSetWritePage(1);

  for( z = 0; !keyPress(); z += 16 ){

    for( y = 0; y<yRes; y++ ){

      for( x = 0; x<xRes; x++ )
//        putPixelIndexed(x, y, (((y+z)>>3)&7)==7 ? 15:0);
        putPixelIndexed(x, y, y+z);

    }
    vbeSetWritePage(page);
    vbeFlipPageDouble(page = !page);

  }

  return 0;

}
