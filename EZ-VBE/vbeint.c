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


#include "vbeint.h"
#include "stdlib.h"

#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))

int supressLinearGfx = 0;

static struct{

  int mode;
  void* stateBuffer;

} gfxModeRestore = {0, NULL};

static vbeVideoBuffer* vbeIntBuffer;
static int vbeIntBufferBpp;
static int gfxFlipPages;
static int gfxWritePage;
static int gfxViewPage;
static int maxIndexEntries;
static vbeModeInfoBlock gfxModeInfoBlock;

unsigned char (*getPixelIndexed)( int x, int y );
void (*putPixelIndexed)( int x, int y, unsigned char index );
void (*putXLineIndexed)( int x, int y, int length, unsigned char index );
unsigned long (*getPixelDirect)( int x, int y );
void (*putPixelDirect)( int x, int y, unsigned long color );
void (*putXLineDirect)( int x, int y, int length, unsigned long color );

void (*putPixelIndexedPrimary)( int x, int y, unsigned char index );
void (*putXLineIndexedPrimary)( int x, int y, int length, unsigned char index );
void (*putPixelDirectPrimary)( int x, int y, unsigned long color );
void (*putXLineDirectPrimary)( int x, int y, int length, unsigned long color );

unsigned char (*getPixelIndexedVideo)( int x, int y );
void (*putPixelIndexedVideo)( int x, int y, unsigned char index );
void (*putXLineIndexedVideo)( int x, int y, int length, unsigned char index );
unsigned long (*getPixelDirectVideo)( int x, int y );
void (*putPixelDirectVideo)( int x, int y, unsigned long color );
void (*putXLineDirectVideo)( int x, int y, int length, unsigned long color );


/* 15/16 bit conversions */

unsigned long getPixelDirect15( int x, int y )
{
  return _15ToRgb(vbeGetPixel16(x, y));
}

unsigned long getPixelDirectLinear15( int x, int y )
{
  return _15ToRgb(vbeGetPixelLinear16(x, y));
}

void putPixelDirect15( int x, int y, unsigned long color )
{
  vbePutPixel16(x, y, rgbTo15(color));
}

void putPixelDirectLinear15( int x, int y, unsigned long color )
{
  vbePutPixelLinear16(x, y, rgbTo15(color));
}

void putXLineDirect15( int x, int y, int length, unsigned long color )
{
  vbePutXLine16(x, y, length, rgbTo15(color));
}

void putXLineDirectLinear15( int x, int y, int length, unsigned long color )
{
  vbePutXLineLinear16(x, y, length, rgbTo15(color));
}


unsigned long getPixelDirect16( int x, int y )
{
  return _16ToRgb(vbeGetPixel16(x, y));
}

unsigned long getPixelDirectLinear16( int x, int y )
{
  return _16ToRgb(vbeGetPixelLinear16(x, y));
}

void putPixelDirect16( int x, int y, unsigned long color )
{
  vbePutPixel16(x, y, rgbTo16(color));
}

void putPixelDirectLinear16( int x, int y, unsigned long color )
{
  vbePutPixelLinear16(x, y, rgbTo16(color));
}

void putXLineDirect16( int x, int y, int length, unsigned long color )
{
  vbePutXLine16(x, y, length, rgbTo16(color));
}

void putXLineDirectLinear16( int x, int y, int length, unsigned long color )
{
  vbePutXLineLinear16(x, y, length, rgbTo16(color));
}


/* Buffer routines */


unsigned char getPixelBufferIndexed8( int x, int y )
{
  return vbeGetPixelBuffer8(x, y, vbeIntBuffer);
}

void putPixelBufferIndexed8( int x, int y, unsigned char index )
{
  vbePutPixelBuffer8(x, y, index, vbeIntBuffer);
}

void putXLineBufferIndexed8( int x, int y, int length, unsigned char index )
{
  vbePutXLineBuffer8(x, y, length, index, vbeIntBuffer);
}

unsigned long getPixelBufferDirect15( int x, int y )
{
  return _15ToRgb(vbeGetPixelBuffer16(x, y, vbeIntBuffer));
}

void putPixelBufferDirect15( int x, int y, unsigned long color )
{
  vbePutPixelBuffer16(x, y, rgbTo15(color), vbeIntBuffer);
}

void putXLineBufferDirect15( int x, int y, int length, unsigned long color )
{
  vbePutXLineBuffer16(x, y, length, rgbTo15(color), vbeIntBuffer);
}

unsigned long getPixelBufferDirect16( int x, int y )
{
  return _16ToRgb(vbeGetPixelBuffer16(x, y, vbeIntBuffer));
}

void putPixelBufferDirect16( int x, int y, unsigned long color )
{
  vbePutPixelBuffer16(x, y, rgbTo16(color), vbeIntBuffer);
}

void putXLineBufferDirect16( int x, int y, int length, unsigned long color )
{
  vbePutXLineBuffer16(x, y, length, rgbTo16(color), vbeIntBuffer);
}

unsigned long getPixelBufferDirect24( int x, int y )
{
  return vbeGetPixelBuffer24(x, y, vbeIntBuffer);
}

void putPixelBufferDirect24( int x, int y, unsigned long color )
{
  vbePutPixelBuffer24(x, y, color, vbeIntBuffer);
}

void putXLineBufferDirect24( int x, int y, int length, unsigned long color )
{
  vbePutXLineBuffer24(x, y, length, color, vbeIntBuffer);
}

unsigned long getPixelBufferDirect32( int x, int y )
{
  return vbeGetPixelBuffer32(x, y, vbeIntBuffer);
}

void putPixelBufferDirect32( int x, int y, unsigned long color )
{
  vbePutPixelBuffer32(x, y, color, vbeIntBuffer);
}

void putXLineBufferDirect32( int x, int y, int length, unsigned long color )
{
  vbePutXLineBuffer32(x, y, length, color, vbeIntBuffer);
}



/* Indexed/direct-draw conversions */

unsigned long getPixelIndexedToDirect( int x, int y )
{
  /* STUB */
  unsigned long r;
  r = 0x00000000;
  return r;
  /* return gfxPalette[getPixelIndexed(x, y)]; */
}

void putPixelIndexedToDirect( int x, int y, unsigned char index )
{
  /* STUB */
  /* putPixelDirect(x, y, gfxPalette[index]); */
}

void putXLineIndexedToDirect( int x, int y, int length, unsigned char index )
{
  /* STUB */
  /* putXLineDirect(x, y, gfxPalette[index]); */
}

void putPixelIndexedToDirect16( int x, int y, unsigned char index )
{
  /* STUB */
  /* vbePutPixel16(x, y, gfxPalette16[index]); */
}

void putXLineIndexedToDirect16( int x, int y, int length, unsigned char index )
{
  /* STUB */
  /* vbePutXLine16(x, y, gfxPalette16[index]); */
}

void putPixelIndexedToDirectLinear16( int x, int y, unsigned char index )
{
  /* STUB */
  /* vbePutPixelLinear16(x, y, gfxPalette16[index]); */
}

void putXLineIndexedToDirectLinear16( int x, int y, int length, unsigned char index )
{
  /* STUB */
  /* vbePutXLineLinear16(x, y, gfxPalette16[index]); */
}

unsigned char getPixelDirectToIndexed( int x, int y )
{
  /* STUB */ return '\0';
  /* return rgbToIndex(getPixelDirect(x, y)); */
}

void putPixelDirectToIndexed( int x, int y, unsigned long color )
{
  /* STUB */
  /* putPixelIndexed(x, y, rgbToIndex(color)); */
}

void putXLineDirectToIndexed( int x, int y, int length, unsigned long color )
{
  /* STUB */
  /* putXLineIndexed(x, y, rgbToIndex(color)); */
}


/* Alternate x-line calls for use with wrapper functions */
void putXLineIndexedAlternate( int x, int y, int length, unsigned char index )
{
  int k;
  for( k = 0; k<length; k++ )
    putPixelIndexed(x+k, y, index);
}

void putXLineDirectAlternate( int x, int y, int length, unsigned long color )
{
  int k;
  for( k = 0; k<length; k++ )
    putPixelDirect(x+k, y, color);
}


void gfxExit()
{

  vbeSetMode(gfxModeRestore.mode);
  vbeSetState(&gfxModeRestore.stateBuffer);

}

int setGfxMode( int xRes, int yRes, int bpp )
{

  vbeInfoBlock vbeInfo;

  if( vbeGetInfo(&vbeInfo) )
    return 1;

  unsigned short origMode = vbeGetMode();
  /* Make sure that main program restores original mode setting on exit */
  if( gfxModeRestore.stateBuffer==NULL ){

    gfxModeRestore.mode = origMode;
    vbeGetState(&gfxModeRestore.stateBuffer);
    atexit(gfxExit);

  }

  /* Find specified mode */
  int
    mode,
    bestMatch = -1;
  unsigned int
    screenSize,
    smallest = (unsigned int) -1;
  int register k;
  vbeModeInfoBlock modeInfo;

  for( k = 0; (mode = vbeInfo.videoModePtr[k])!=0xffff; k++ ){

    if( vbeGetModeInfo(&modeInfo, mode) )
      continue;  /* Mode-info not available */
    if( modeInfo.modeAttributes&0x0001 &&  /* Mode-supported flag */
        modeInfo.xResolution>=xRes && modeInfo.yResolution>=yRes &&
        (modeInfo.memoryModel==4 || modeInfo.memoryModel==6) &&
        modeInfo.bitsPerPixel==bpp ){

      /* Check that mode-type is smallest possible fit for size requested */
      if( (screenSize = modeInfo.xResolution*modeInfo.yResolution)<smallest ){
       smallest = screenSize;
       bestMatch = mode;
      }

    }

  }
  mode = bestMatch;
  if( mode==-1 )
    return 2;
  vbeGetModeInfo(&modeInfo, mode);

  mode |= 0x8000;  /* Do-not-clear-memory flag */

  /* Set mode */
  if( modeInfo.modeAttributes&0x0080 &&  /* Linear buffering support flag */
      !supressLinearGfx ){

    mode |= 0x4000;
    if( vbeSetMode(mode) ){

      mode &= ~0x4000;
      if( vbeSetMode(mode) )
        return 2;

    }

  }
  else{

    if( vbeSetMode(mode) )
      return 2;

  }

  /* Initiate mode */
  if( vbeInitMode() ){

    mode &= ~0x4000;
    if( vbeSetMode(mode) ){
      vbeSetMode(origMode);
      vbeInitMode();
      return 3;
    }

  }

  /* Set usable screen-size */
  vbeSetActiveScreenSize(xRes, yRes);

  /* Set up draw routines */
  if( mode&0x4000 ){

    switch( bpp ){

    case 8:
      getPixelIndexedVideo = vbeGetPixelLinear8;
      putPixelIndexedVideo = vbePutPixelLinear8;
      putXLineIndexedVideo = vbePutXLineLinear8;
      getPixelDirectVideo = getPixelIndexedToDirect;
      putPixelDirectVideo = putPixelDirectToIndexed;
      putXLineDirectVideo = putXLineDirectToIndexed;
      break;

    case 15:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirectLinear16;
      putXLineIndexedVideo = putXLineIndexedToDirectLinear16;
      getPixelDirectVideo = getPixelDirectLinear15;
      putPixelDirectVideo = putPixelDirectLinear15;
      putXLineDirectVideo = putXLineDirectLinear15;
      break;

    case 16:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirectLinear16;
      putXLineIndexedVideo = putXLineIndexedToDirectLinear16;
      getPixelDirectVideo = getPixelDirectLinear16;
      putPixelDirectVideo = putPixelDirectLinear16;
      putXLineDirectVideo = putXLineDirectLinear16;
      break;

    case 24:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect;
      putXLineIndexedVideo = putXLineIndexedToDirect;
      getPixelDirectVideo = vbeGetPixelLinear24;
      putPixelDirectVideo = vbePutPixelLinear24;
      putXLineDirectVideo = vbePutXLineLinear24;
      break;

    case 32:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect;
      putXLineIndexedVideo = putXLineIndexedToDirect;
      getPixelDirectVideo = vbeGetPixelLinear32;
      putPixelDirectVideo = vbePutPixelLinear32;
      putXLineDirectVideo = vbePutXLineLinear32;
      break;


    }

  }
  else{

    switch( bpp ){

    case 8:
      getPixelIndexedVideo = vbeGetPixel8;
      putPixelIndexedVideo = vbePutPixel8;
      putXLineIndexedVideo = vbePutXLine8;
      getPixelDirectVideo = getPixelIndexedToDirect;
      putPixelDirectVideo = putPixelDirectToIndexed;
      putXLineDirectVideo = putXLineDirectToIndexed;
      break;

    case 15:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect16;
      putXLineIndexedVideo = putXLineIndexedToDirect16;
      getPixelDirectVideo = getPixelDirect15;
      putPixelDirectVideo = putPixelDirect15;
      putXLineDirectVideo = putXLineDirect15;
      break;

    case 16:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect16;
      putXLineIndexedVideo = putXLineIndexedToDirect16;
      getPixelDirectVideo = getPixelDirect16;
      putPixelDirectVideo = putPixelDirect16;
      putXLineDirectVideo = putXLineDirect16;
      break;

    case 24:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect;
      putXLineIndexedVideo = putXLineIndexedToDirect;
      getPixelDirectVideo = vbeGetPixel24;
      putPixelDirectVideo = vbePutPixel24;
      putXLineDirectVideo = vbePutXLine24;
      break;

    case 32:
      getPixelIndexedVideo = getPixelDirectToIndexed;
      putPixelIndexedVideo = putPixelIndexedToDirect;
      putXLineIndexedVideo = putXLineIndexedToDirect;
      getPixelDirectVideo = vbeGetPixel32;
      putPixelDirectVideo = vbePutPixel32;
      putXLineDirectVideo = vbePutXLine32;
      break;

    }

  }

  /* Set primary = video routines defined above */
  setVideoDraw();

  /* Set wrapper = primary */
  resetGfxWrapper();

  /* Set video-paging to single-buffering */
  setGfxPaging(1);

  vbeGetModeInfo(&gfxModeInfoBlock, mode);
  maxIndexEntries = 256;

  return 0;

}

void setVideoDraw()
{

  int wrapperIndexed = 0;
  int wrapperDirect = 0;
  if( putPixelIndexed!=putPixelIndexedPrimary )
    wrapperIndexed = 1;
  if( putPixelDirect!=putPixelDirectPrimary )
    wrapperDirect = 1;

  getPixelIndexed = getPixelIndexedVideo;
  putPixelIndexedPrimary = putPixelIndexedVideo;
  putXLineIndexedPrimary = putXLineIndexedVideo;
  getPixelDirect = getPixelDirectVideo;
  putPixelDirectPrimary = putPixelDirectVideo;
  putXLineDirectPrimary = putXLineDirectVideo;

  if( !wrapperIndexed ){
    putPixelIndexed = putPixelIndexedPrimary;
    putXLineIndexed = putXLineIndexedPrimary;
  }
  if( !wrapperDirect ){
    putPixelDirect = putPixelDirectPrimary;
    putXLineDirect = putXLineDirectPrimary;
  }

  vbeIntBufferBpp = 0;

}

void setBufferDraw( videoBuffer* buffer )
{

  int wrapperIndexed = 0;
  int wrapperDirect = 0;
  if( putPixelIndexed!=putPixelIndexedPrimary )
    wrapperIndexed = 1;
  if( putPixelDirect!=putPixelDirectPrimary )
    wrapperDirect = 1;


  switch( buffer->bpp ){

  case 8:

    getPixelIndexed = getPixelBufferIndexed8;
    putPixelIndexedPrimary = putPixelBufferIndexed8;
    putXLineIndexedPrimary = putXLineBufferIndexed8;
    getPixelDirect = getPixelIndexedToDirect;
    putPixelDirectPrimary = putPixelDirectToIndexed;
    putXLineDirectPrimary = putXLineDirectToIndexed;
    break;

  case 15:

    getPixelIndexed = getPixelDirectToIndexed;
    putPixelIndexedPrimary = putPixelIndexedToDirect;
    putXLineIndexedPrimary = putXLineIndexedToDirect;
    getPixelDirect = getPixelBufferDirect15;
    putPixelDirectPrimary = putPixelBufferDirect15;
    putXLineDirectPrimary = putXLineBufferDirect15;
    break;

  case 16:

    getPixelIndexed = getPixelDirectToIndexed;
    putPixelIndexedPrimary = putPixelIndexedToDirect16;
    putXLineIndexedPrimary = putXLineIndexedToDirect16;
    getPixelDirect = getPixelBufferDirect16;
    putPixelDirectPrimary = putPixelBufferDirect16;
    putXLineDirectPrimary = putXLineBufferDirect16;
    break;

  case 24:

    getPixelIndexed = getPixelDirectToIndexed;
    putPixelIndexedPrimary = putPixelIndexedToDirect;
    putXLineIndexedPrimary = putXLineIndexedToDirect;
    getPixelDirect = getPixelBufferDirect24;
    putPixelDirectPrimary = putPixelBufferDirect24;
    putXLineDirectPrimary = putXLineBufferDirect24;
    break;

  case 32:

    getPixelIndexed = getPixelDirectToIndexed;
    putPixelIndexedPrimary = putPixelIndexedToDirect;
    putXLineIndexedPrimary = putXLineIndexedToDirect;
    getPixelDirect = getPixelBufferDirect32;
    putPixelDirectPrimary = putPixelBufferDirect32;
    putXLineDirectPrimary = putXLineBufferDirect32;
    break;

  }

  if( !wrapperIndexed ){
    putPixelIndexed = putPixelIndexedPrimary;
    putXLineIndexed = putXLineIndexedPrimary;
  }
  if( !wrapperDirect ){
    putPixelDirect = putPixelDirectPrimary;
    putXLineDirect = putXLineDirectPrimary;
  }

  vbeIntBuffer = &(buffer->vbeBuffer);
  vbeIntBufferBpp = buffer->bpp;

}

int allocateVideoBuffer( int newXSize, int newYSize, int bpp, videoBuffer* buffer )
{

  buffer->palette = (unsigned long*)malloc( min(256, (1<<bpp)) );
  if( buffer->palette==NULL )
    return 1;
  if( vbeAllocateBuffer(newXSize, newYSize, bpp, &(buffer->vbeBuffer)) ){
    free(buffer->palette);
    return 1;
  }
  vbeClearBuffer(&(buffer->vbeBuffer));
  buffer->bpp = bpp;
  buffer->paletteSize = 0;
  return 0;

}

void deallocateVideoBuffer( videoBuffer* buffer )
{

  free(buffer->vbeBuffer.buffer);
  free(buffer->palette);

}

void putVideoBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, videoBuffer* buffer )
{

  int vbeMode = vbeGetMode();

  /* Perform clipping */

  /*** STUB ***/


  /* Check linear mode bit of current mode setting */
  if( !(vbeMode&0x4000) )
    vbePutBuffer(xStart, yStart, xSize, ySize, bufferXStart, bufferYStart, &buffer->vbeBuffer);
  else
    vbePutBufferLinear(xStart, yStart, xSize, ySize, bufferXStart, bufferYStart, &buffer->vbeBuffer);

}

void getVideoBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, videoBuffer* buffer )
{

  int vbeMode = vbeGetMode();

  /* Perform clipping */

  /*** STUB ***/


  /* Check linear mode bit of current mode setting */
  if( !(vbeMode&0x4000) )
    vbeGetBuffer(xStart, yStart, xSize, ySize, bufferXStart, bufferYStart, &buffer->vbeBuffer);
  else
    vbeGetBufferLinear(xStart, yStart, xSize, ySize, bufferXStart, bufferYStart, &buffer->vbeBuffer);

}

int getXSize()
{

  if( vbeIntBufferBpp )
    return vbeIntBuffer->xSize;
  return gfxModeInfoBlock.xResolution;

}

int getYSize()
{

  if( vbeIntBufferBpp )
    return vbeIntBuffer->ySize;
  return gfxModeInfoBlock.yResolution;

}

int getBpp()
{

  if( vbeIntBufferBpp )
    return vbeIntBufferBpp;
  return gfxModeInfoBlock.bitsPerPixel;

}

unsigned int setGfxPaging( unsigned int pages )
{

//  if( pages==0 )

  unsigned int maxPages;
  /* Check linear mode bit of current mode setting */
  if( !(vbeGetMode()&0x4000) )
    maxPages = gfxModeInfoBlock.bnkNumberOfImagePages+1;
  else
    maxPages = gfxModeInfoBlock.linNumberOfImagePages+1;
  if( pages>maxPages )
    pages = maxPages;

  gfxFlipPages = pages;
  gfxWritePage = min(1, pages-1);
  gfxViewPage = 0;

  vbeClearVideo(pages);
  vbeFlipPage(gfxViewPage);
  vbeSetWritePage(gfxWritePage);

  return pages;

}

void flipGfxPage()
{

//  extern vbeModeInfoBlock vbeModeInfoBuffer;

//  if( gfxFlipPages>2 &&
//        vbeModeInfoBuffer.modeAttributes&0x400 ){  /* Triple-buffering support flag */

    /* Triple-buffering */

//    if( not done with last yet ... )
//    vbeFlipPageTriple(gfxWritePage)

//    }
//  else{

    /* Double-buffering */

    gfxWritePage++;
    gfxWritePage %= gfxFlipPages;
    gfxViewPage++;
    gfxViewPage %= gfxFlipPages;

    vbeFlipPageDouble(gfxViewPage);
    vbeSetWritePage(gfxWritePage);

//  }

}

void resetGfxWrapper()
{

  putPixelDirect = putPixelDirectPrimary;
  putXLineDirect = putXLineDirectPrimary;
  putPixelIndexed = putPixelIndexedPrimary;
  putXLineIndexed = putXLineIndexedPrimary;

}

void setGfxWrapperIndexed( void (*function)( int, int, unsigned char ) )
{
  putPixelIndexed = function;
  putXLineIndexed = putXLineIndexedAlternate;
}

void setGfxWrapperDirect( void (*function)( int, int, unsigned long ) )
{
  putPixelDirect = function;
  putXLineDirect = putXLineDirectAlternate;
}

void transposePixelDirect( int x, int y, unsigned long color )
{

  unsigned long color2 = getPixelDirect(x, y);
  unsigned long sum;//, carry;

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


//  sum = (color&0x007f7f7f)+(color2&0x007f7f7f);
//  carry = (color&0x00808080)+(color2&0x00808080);
//  carry -= (carry&0x01010100)>>8;
//  sum |= carry;

  putPixelDirectPrimary(x, y, sum);

}

void setDirectPalette( int entries, unsigned char (*directToIndex)( unsigned long color ) )
{

  entries = min(256, entries);
  maxIndexEntries = 256-entries;

}

void removeDirectPalette()
{

  maxIndexEntries = 256;

}

void putPalette( int palStart, int entries, unsigned long* palette )
{

  vbePutPalette(palStart, min(maxIndexEntries-palStart, entries), palette );

}
