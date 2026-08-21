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
**  GRID.CPP
*/

#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <pc.h>
#include <time.h>
#include "../supio.h"
#include "../graphics.h"

using namespace std;

#define _linear

const int BG_COLOR = 0;
int SCREEN_WIDTH;
int SCREEN_HIEGHT;

class bug{

public:
  int
    color,
    dir,
    repro,
    xPos,
    yPos;

  bug(){

    xPos = SCREEN_WIDTH/2;
    yPos = SCREEN_HIEGHT/2;
    color = 15;
    dir = 0;

  }
  void exec();
  // Animates bug and places on display buffer

} nanite;


unsigned char getPixelIndex8( int x, int y )
{ return vbeGetPixel8(x, y); }

unsigned char getPixelIndex15( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndex16( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndex24( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndex32( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndexLinear8( int x, int y )
{ return vbeGetPixelLinear8(x, y); }

unsigned char getPixelIndexLinear15( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndexLinear16( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndexLinear24( int x, int y )
{ /* STUB */ return '\0'; }

unsigned char getPixelIndexLinear32( int x, int y )
{ /* STUB */ return '\0'; }


void putPixelIndex8( int x, int y, unsigned char index )
{ vbePutPixel8(x, y, index); }

void putPixelIndex15( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndex16( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndex24( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndex32( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndexLinear8( int x, int y, unsigned char index )
{ vbePutPixelLinear8(x, y, index); }

void putPixelIndexLinear15( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndexLinear16( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndexLinear24( int x, int y, unsigned char index )
{ /* STUB */ }

void putPixelIndexLinear32( int x, int y, unsigned char index )
{ /* STUB */ }


void putXLineIndex8( int x, int y, int length, unsigned char index )
{ vbePutXLine8(x, y, length, index); }

void putXLineIndex15( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndex16( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndex24( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndex32( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndexLinear8( int x, int y, int length, unsigned char index )
{ vbePutXLineLinear8(x, y, length, index); }

void putXLineIndexLinear15( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndexLinear16( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndexLinear24( int x, int y, int length, unsigned char index )
{ /* STUB */ }

void putXLineIndexLinear32( int x, int y, int length, unsigned char index )
{ /* STUB */ }


void setMode( int xRes, int yRes, int bpp, int linear )
{

  struct vbeInfoBlock vbeInfo;

  if( vbeGetInfo(&vbeInfo) ){
    printf("VBE driver not available\n\n");
    exit(1);
  }

  unsigned short origMode = vbeGetMode();

  /* Find and set specified mode */
  int mode;
  int register k;
  struct vbeModeInfoBlock modeInfo;
  for( k = 0; (mode = vbeInfo.videoModePtr[k])!=0xffff; k++){

    if( vbeGetModeInfo(&modeInfo, mode) )
      continue;
    if( modeInfo.xResolution==xRes && modeInfo.yResolution==yRes && modeInfo.bitsPerPixel==bpp )
      break;

  }

  __dpmi_error = 555;

  if( linear )
    mode |= 0x4000;
  if( vbeSetMode(mode) ){

    vbeSetMode(origMode);
    printf("Error setting graphics mode\n");
    exit(1);

  }

  if( vbeInitMode() ){

    vbeSetMode(origMode);
    printf("DPMI Error: %i\n", __dpmi_error);
    exit(1);

  }

  if( linear ){

    if( bpp==8 ){
      getPixelIndex = getPixelIndexLinear8;
      putPixelIndex = putPixelIndexLinear8;
      putXLineIndex = putXLineIndexLinear8;
    }
    else if( bpp==15 ){
      getPixelIndex = getPixelIndexLinear15;
      putPixelIndex = putPixelIndexLinear15;
      putXLineIndex = putXLineIndexLinear15;
    }
    else if( bpp==16 ){
      getPixelIndex = getPixelIndexLinear16;
      putPixelIndex = putPixelIndexLinear16;
      putXLineIndex = putXLineIndexLinear16;
    }
    else if( bpp==24 ){
      getPixelIndex = getPixelIndexLinear24;
      putPixelIndex = putPixelIndexLinear24;
      putXLineIndex = putXLineIndexLinear24;
    }
    else if( bpp==32 ){
      getPixelIndex = getPixelIndexLinear32;
      putPixelIndex = putPixelIndexLinear32;
      putXLineIndex = putXLineIndexLinear32;
    }

  }
  else{

    if( bpp==8 ){
      getPixelIndex = getPixelIndex8;
      putPixelIndex = putPixelIndex8;
      putXLineIndex = putXLineIndex8;
    }
    else if( bpp==15 ){
      getPixelIndex = getPixelIndex15;
      putPixelIndex = putPixelIndex15;
      putXLineIndex = putXLineIndex15;
    }
    else if( bpp==16 ){
      getPixelIndex = getPixelIndex16;
      putPixelIndex = putPixelIndex16;
      putXLineIndex = putXLineIndex16;
    }
    else if( bpp==24 ){
      getPixelIndex = getPixelIndex24;
      putPixelIndex = putPixelIndex24;
      putXLineIndex = putXLineIndex24;
    }
    else if( bpp==32 ){
      getPixelIndex = getPixelIndex32;
      putPixelIndex = putPixelIndex32;
      putXLineIndex = putXLineIndex32;
    }

  }

}


int main( int argc, char *argv[] )
{

  struct vbeInfoBlock vbeInfo;

  if( vbeGetInfo(&vbeInfo) ){
    printf("VBE driver not available\n\n");
    return 1;
  }


  int xRes = 640;
  int yRes = 480;

  if( argc>2 ){

    xRes = cstrToInt(argv[1], 10),
    yRes = cstrToInt(argv[2], 10);

  }

  SCREEN_WIDTH = xRes;
  SCREEN_HIEGHT = yRes;

  unsigned short origMode = vbeGetMode();

  #ifdef _linear
  setMode(xRes, yRes, 8, 1);
  #else
  setMode(xRes, yRes, 8, 0);
  #endif

  while( !keyPress() )
    nanite.exec();
  getKey();

  vbeSetMode(origMode);

  return 0;

}

void bug::exec()
{
  dir = (++dir)%4;
  int oldXPos = xPos;
  int oldYPos = yPos;

  // Move first
  switch(dir){

  case 0: // Right
    if(xPos==0)
      xPos = SCREEN_WIDTH;
    xPos++;
    break;

  case 1: // Down
    yPos++;
      yPos %= SCREEN_HIEGHT;
    break;

  case 2: // Left
    xPos--;
      xPos %= SCREEN_WIDTH;
    break;

  case 3: // Up
    if(yPos==0)
      yPos = SCREEN_HIEGHT;
    yPos--;
      break;

  }

  // See if new spot is occupied
  if( getPixelIndex(xPos, yPos) != BG_COLOR ){
    xPos = oldXPos;
    yPos = oldYPos;
  }

  // draw Nanite
  putPixelIndex(xPos, yPos, int(sqrt(double(abs(xPos-SCREEN_WIDTH/2)+abs(yPos-SCREEN_HIEGHT/2))))%216+32);

}
