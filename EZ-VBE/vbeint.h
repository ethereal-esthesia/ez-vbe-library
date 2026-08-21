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
**  Simplified VBE Core function interface.
**  Written for use with the DJGPP compiler.
*/


#ifndef _VBEINT_H
#define _VBEINT_H


#ifdef __cplusplus
extern "C" {
#endif


#include "vbecore.h"


typedef struct
{

  int xRes;
  int yRes;
  unsigned char maxPages;
  float maxFrameRate;

}  gfxModeInfo;

void getGfxModes( int bpp, gfxModeInfo* modeList );

  /* Returns all supported graphics modes for "bpp" bits-per-pixel */
  /* Valid values for "bpp" are 8, 15, 16, 24, 32 */
  /* Memory used by "modeList" is dynamically allocated by this function and it is the
       responsibility of the calling function to free the memory used before and
       after a call to this function */

extern int supressLinearGfx;

  /* When set, linear frame buffering will not be used during mode-sets */
  /* Otherwise, linear-buffering is used when available */

int setGfxMode( int xRes, int yRes, int bpp );

  /* Sets specified graphics mode */
  /* Valid values for "bpp" are 8, 15, 16, 24, 32 */
  /* Original screen mode is reset on "exit" or on a "return" from "main" */
  /* Returns 0 if call is successful */
  /* Returns 1 if hardware is not VBE-compliant */
  /* Returns 2 if no suitable match was found for specified graphics mode */
  /* Returns 3 if the current operating system does not provide access to video-memory */

float setRefreshRate( float fps );

  /* Requests that following call to "vbeSetMode" sets specified refresh rate */
  /* When possible, the closest available match will be used */
  /* "fps" is measured in frames-per-second */

unsigned int setGfxPaging( unsigned int pages );

  /* Sets specified number of pages to be used for video memory paging */
  /* Page-flipping is performed by a call to "flipGraphicsPage" */
  /* A value of 1 is set by default after a call to "setGfxMode" */
  /* If "0" is specified then all draw-routines are directed to a memory buffer which
       is then used to update the screen during calls to "flipGraphicsPage" */
  /* A memory buffer is also used if double-buffering is requested, but not available */
  /* Returns number of buffers that will be written to by draw routines */

  /* Chart for common buffering schemes:

       Requested  Available  Used       Returned
       1*         1          1          1
       "          2          1          1
       "          3          1          1

       2          1          1+mem-buf  1
       "          2          2          2
       "          3          2          2

       3          1          1+mem-buf  1
       "          2          2          2
       "          3          3          3

       0          1          1+mem-buf  1
       "          2          2+mem-buf  1
       "          3          3+mem-buf  1
       "          4          3+mem-buf  1

     * If single buffering is requested then all changes to video memory are
         immediately visible and calls to "flipGraphicsPage" have no effect

   */

void flipGfxPage();

  /* Flips current graphics write-page and viewing page */
  /* This function allows double, triple, and higher video-buffering */
  /* When hardware triple-buffering is not supported by the current VBE driver, three
       buffers are used with a regular wait-for-retrace loop (as with double-buffering) */

typedef struct
{

  int bpp;
  int blankIndexFlag;         /* 0 if blank index is used, 1 if not */
  unsigned char blankIndex;   /* Determines blank index */
  unsigned char paletteSize;  /* Determines the number of valid palette entries */
  unsigned long* palette;
  vbeVideoBuffer vbeBuffer;

} videoBuffer;

int allocateVideoBuffer( int newXSize, int newYSize, int bpp, videoBuffer* buffer );

  /* Allocates a video buffer in the range specified */
  /* Allocates maximum number of palette entries in "buffer.palette" (up to 256) */
  /* Supported values for "bpp" are 8, 15, 16, 24, 32 */
  /* All other data in the "videoBuffer" struct is set to 0 */

void deallocateVideoBuffer( videoBuffer* buffer );

  /* Frees video buffer memory for "buffer" */

void setBufferDraw( videoBuffer* buffer );

  /* This function assigns the specified buffer for use with calls to the draw functions
       below */

void setVideoDraw();

  /* This function assigns video memory to the draw functions below */


/* Draw functions */

int getXSize();
int getYSize();
int getBpp();

void getVideoBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, videoBuffer* buffer );
void putVideoBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, videoBuffer* buffer );

unsigned char extern (*getPixelIndexed)( int x, int y );
void extern (*putPixelIndexed)( int x, int y, unsigned char index );
void extern (*putXLineIndexed)( int x, int y, int length, unsigned char index );

unsigned long extern (*getPixelDirect)( int x, int y );
void extern (*putPixelDirect)( int x, int y, unsigned long color );
void extern (*putXLineDirect)( int x, int y, int length, unsigned long color );

/* Macros for pixel-clipping */
#define pixelValid(x, y)  ((unsigned int)(x)<getXSize() && (unsigned int)(y)<getYSize())
#define clipPixel(x, y, color, func)  if( (unsigned int)(x)<getXSize() && (unsigned int)(y)<getYSize() ) func(x, y, color);


/* Palette functions */

void putPalette( int palStart, int entries, unsigned long* palette );

  /* Sets current draw-palette entries to entries in "palette" */
  /* Starts with entry, "palStart" and copies "numEntries" entries */

void setDirectPalette( int entries, unsigned char (*directToIndex)( unsigned long color ) );

  /* "entries" must be a power of 2 from 2 to 256 */

void removeDirectPalette();

void setGreyDirectPalette( int entries );

  /* "entries" must be a power of 2 from 2 to 256 */


/* Graphic effects */

void extern (*putPixelIndexedPrimary)( int x, int y, unsigned char index );
void extern (*putXLineIndexedPrimary)( int x, int y, int length, unsigned char index );
void extern (*putPixelDirectPrimary)( int x, int y, unsigned long color );
void extern (*putXLineDirectPrimary)( int x, int y, int length, unsigned long color );

void resetGfxWrapper();

void setGfxWrapperIndexed( void (*function)( int, int, unsigned char ) );

void setGfxWrapperDirect( void (*function)( int, int, unsigned long ) );


/* Indexed-draw effects */

void clipPixelIndexed( int x, int y, unsigned char index );

  /* Only places pixel if valid coordinates are given */

void xorPixelIndexed( int x, int y, unsigned char index );

  /* Xor's index of pixel with "index" */


/* Direct-draw effects */

void clipPixelDirect( int x, int y, unsigned long color );

  /* Only places pixel if valid coordinates are given */

void xorPixelDirect( int x, int y, unsigned long color );

  /* Xor's color of pixel with "color" */

void transposePixelDirect( int x, int y, unsigned long color );

  /* Transposes "color" onto pixel */

void putGreyScalePixelDirect( int x, int y, unsigned long color );

  /* Draws grey-scale value of "color" */


#ifdef __cplusplus
}
#endif


#endif
