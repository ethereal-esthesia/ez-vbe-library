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
**  Core VESA BIOS Extension support
*/


#ifndef _VBECORE_H
#define _VBECORE_H

#ifdef __cplusplus
extern "C" {
#endif


//#define


/* VBE information routines */

typedef struct
{

  char             vbeSignature[4];
  unsigned short   vbeVersion;
  char*            oemStringPtr;
  unsigned long    capabilities;
  unsigned short*  videoModePtr;

  /* Introduced in VBE 1.1 */
  unsigned short   totalMemory;

  /* Introduced in VBE 2.0 */
  unsigned short   oemSoftwareRev;
  char*            oemVendorNamePtr;
  char*            oemProductNamePtr;
  char*            oemProductRevPtr;
  unsigned char    reserved[222];
  unsigned char    oemData[256];

  /* Array buffers */
  unsigned char    stringBuffer[1024];
  unsigned short   videoModeBuffer[256];

} __attribute__ ((packed))  vbeInfoBlock;

int vbeGetInfo( vbeInfoBlock* infoBlock );

  /* Puts VESA BIOS Extension information into "infoBlock" */
  /* Returns 0 if successful */
  /* Returns 1 if hardware is not VBE-compliant */
  /* All pointers are redirected to valid 32-bit addresses */
  /* Return information for graphic modes is modified as necessary to
       comply with the VBE 3.0 standard with the following exceptions:
         "vbeVersion" is not modified
         0 is returned in "totalMemory" field for VBE 1.0
         Pointers to OEM strings are null for VBE 1.2 and earlier */
  /* See VBE 3.0 standard for more information on "vbeInfoBlock" data */

typedef struct
{

  unsigned short   modeAttributes;
  unsigned char    winAAttributes;
  unsigned char    winBAttributes;
  unsigned short   winGranularity;
  unsigned short   winSize;
  unsigned short   winASegment;
  unsigned short   winBSegment;
  unsigned long    winFuncPtr;
  unsigned short   bytesPerScanLine;

  /* Mandatory information as of VBE 1.2 */
  unsigned short   xResolution;
  unsigned short   yResolution;
  unsigned char    xCharSize;
  unsigned char    yCharSize;
  unsigned char    numberOfPlanes;
  unsigned char    bitsPerPixel;
  unsigned char    numberOfBanks;
  unsigned char    memoryModel;
  unsigned char    bankSize;

  /* Introduced in VBE 1.1 */
  unsigned char    numberOfImagePages;
  unsigned char    reservedPageFunction;

  /* Introduced in VBE 1.2 */
  unsigned char    redMaskSize;
  unsigned char    redFieldPosition;
  unsigned char    greenMaskSize;
  unsigned char    greenFieldPosition;
  unsigned char    blueMaskSize;
  unsigned char    blueFieldPosition;
  unsigned char    rsvdMaskSize;
  unsigned char    rsvdFieldPosition;
  unsigned char    directColorModeInfo;

  /* Introduced in VBE 2.0 */
  unsigned long    physBasePtr;
  unsigned long    omittedA;
  unsigned short   omittedB;

  /* Introduced in VBE 3.0 */
  unsigned short   linBytesPerScanLine;
  unsigned char    bnkNumberOfImagePages;
  unsigned char    linNumberOfImagePages;
  unsigned char    linRedMaskSize;
  unsigned char    linRedFieldPosition;
  unsigned char    linGreenMaskSize;
  unsigned char    linGreenFieldPosition;
  unsigned char    linBlueMaskSize;
  unsigned char    linBlueFieldPosition;
  unsigned char    linRsvdMaskSize;
  unsigned char    linRsvdFieldPosition;
  unsigned long    maxPixelClock;
  unsigned char    reserved[190];

} __attribute__ ((packed))  vbeModeInfoBlock;


extern int vbeReturnCode;

int vbeGetModeInfo( vbeModeInfoBlock* infoBlock, unsigned short mode );

  /* Puts VESA BIOS Extension mode-specific information into "infoBlock" */
  /* Returns 0 if successful */
  /* Returns 1 if mode is not supported */
  /* All return information for graphics modes is modified as necessary to
       comply with the VBE 3.0 standard */
  /* See VBE 3.0 standard for more information on "vbeInfoBlock" data */


/* Mode-setting routines */

unsigned short vbeGetMode();

  /* Returns current VESA or VGA mode */

typedef struct
{

  unsigned short  horizontalTotal;
  unsigned short  horizontalSyncStart;
  unsigned short  horizontalSyncEnd;
  unsigned short  verticalTotal;
  unsigned short  verticalSyncStart;
  unsigned short  verticalSyncEnd;
  unsigned char   flags;
  unsigned long   pixelClock;
  unsigned short  refreshRate;
  char            reserved[40];

} __attribute__ ((packed))  vbeCrtcInfoBlock;

extern vbeCrtcInfoBlock vbeCrtcInfo;

int vbeSetMode( unsigned short mode );

  /* Sets specified VESA or VGA mode */
  /* When bit D14 of "mode" is set for VBE modes, linear memory-mapping is used (available
       as of VBE 2.0) */
  /* When bit D11 is set for VBE modes, the timing values in "vbeCrtcInfo" are used rather
       than the default BIOS values (available as of VBE 3.0) */
  /* A call to "vbeInitMode" will be required before using any draw routines */
  /* The draw routines in this header file support 8, 15, 16, and 32-bit graphics modes */
  /* Returns 0 if successful */
  /* Returns 1 if mode is not supported */

int vbeInitMode();

  /* Should be called after a call to "vbeSetMode" */
  /* Initializes draw settings for current VESA graphics mode */
  /* Indexed modes are upgraded to 8-bits-per-primary when possible */
  /* Returns 0 if successful */
  /* Returns 1 if linear buffering was requested but linear mapping is not
       supported by the current environment */
  /* Returns 2 if mode-type does not use a standard direct or indexed-draw
       memory model */

float vbeGetRefreshRate();

  /* Returns current refresh rate in frames-per-second accurate to about 3 decimal places */

void vbeSetActiveScreenSize( int xRes, int yRes );

  /* Sets up virtual screen window within current screen mode */
  /* Virtual resolution can not be larger than screen resolution */

void vbeSetInactiveBorderIndex( unsigned char index );

  /* Sets color index of border outside of virtual window */
  /* Useful when index 0 needs to be changed to a color other than black */

void vbeGetState( void* stateBuffer );

  /* Allocates memory for and stores VBE controller-state information in "stateBuffer" */
  /* Useful when restoring original screen mode after an application is finished */

void vbeSetState( void* stateBuffer );

  /* Restores VBE state information from previous call to "vbeStoreState" */
  /* Should be called after appropriate call to "vbeSetMode" */


/* Color manipulation routines */

#define redComponent(color)  ((unsigned char)(color>>16))
#define greenComponent(color)  ((unsigned char)(color>>8))
#define blueComponent(color)  ((unsigned char)color)
#define rgbToColor(r, g, b)  ( ((unsigned long)r<<16) | ((unsigned long)g<<8) | ((unsigned long)b) )

unsigned short rgbTo15( unsigned long color );
unsigned long _15ToRgb( unsigned short color );
unsigned short rgbTo16( unsigned long color );
unsigned long _16ToRgb( unsigned short color );


/* Banked-mode draw-routines */

unsigned char vbeGetPixel8( int x, int y );
unsigned short vbeGetPixel16( int x, int y );
unsigned long vbeGetPixel24( int x, int y );
unsigned long vbeGetPixel32( int x, int y );

void vbePutPixel8( int x, int y, unsigned char index );
void vbePutPixel16( int x, int y, unsigned short color );
void vbePutPixel24( int x, int y, unsigned long color );
void vbePutPixel32( int x, int y, unsigned long color );

void vbePutXLine8( int x, int y, int length, unsigned char index );
void vbePutXLine16( int x, int y, int length, unsigned short color );
void vbePutXLine24( int x, int y, int length, unsigned long color );
void vbePutXLine32( int x, int y, int length, unsigned long color );


/* Linear-mode draw-routines */

unsigned char vbeGetPixelLinear8( int x, int y );
unsigned short vbeGetPixelLinear16( int x, int y );
unsigned long vbeGetPixelLinear24( int x, int y );
unsigned long vbeGetPixelLinear32( int x, int y );

void vbePutPixelLinear8( int x, int y, unsigned char index );
void vbePutPixelLinear16( int x, int y, unsigned short color );
void vbePutPixelLinear24( int x, int y, unsigned long color );
void vbePutPixelLinear32( int x, int y, unsigned long color );

void vbePutXLineLinear8( int x, int y, int length, unsigned char index );
void vbePutXLineLinear16( int x, int y, int length, unsigned short color );
void vbePutXLineLinear24( int x, int y, int length, unsigned long color );
void vbePutXLineLinear32( int x, int y, int length, unsigned long color );


/* Buffer-draw routines */

typedef struct
{

  int xSizeBytes;
  int xSize;
  int ySize;
  unsigned long* buffer;

} vbeVideoBuffer;

int vbeAllocateBuffer( int newXSize, int newYSize, int bpp, vbeVideoBuffer* buffer );

  /* Allocates buffer for use with buffer-draw functions */
  /* Returns 0 if successful */
  /* Returns 1 if unable to allocate memory */

void vbeClearBuffer( vbeVideoBuffer* buffer );

  /* Clears entire contents of buffer to black */

void vbeCopyBuffer( int xStart, int yStart, int xSize, int ySize, int sourceXStart, int sourceYStart, vbeVideoBuffer* destination, vbeVideoBuffer* source );

unsigned char vbeGetPixelBuffer8( int x, int y, vbeVideoBuffer* buffer );
unsigned short vbeGetPixelBuffer16( int x, int y, vbeVideoBuffer* buffer );
unsigned long vbeGetPixelBuffer24( int x, int y, vbeVideoBuffer* buffer );
unsigned long vbeGetPixelBuffer32( int x, int y, vbeVideoBuffer* buffer );

void vbePutPixelBuffer8( int x, int y, unsigned char index, vbeVideoBuffer* buffer );
void vbePutPixelBuffer16( int x, int y, unsigned short color, vbeVideoBuffer* buffer );
void vbePutPixelBuffer24( int x, int y, unsigned long color, vbeVideoBuffer* buffer );
void vbePutPixelBuffer32( int x, int y, unsigned long color, vbeVideoBuffer* buffer );

void vbePutXLineBuffer8( int x, int y, int length, unsigned char index, vbeVideoBuffer* buffer );
void vbePutXLineBuffer16( int x, int y, int length, unsigned short color, vbeVideoBuffer* buffer );
void vbePutXLineBuffer24( int x, int y, int length, unsigned long color, vbeVideoBuffer* buffer );
void vbePutXLineBuffer32( int x, int y, int length, unsigned long color, vbeVideoBuffer* buffer );


/* Buffer-commit routines */

void vbeGetBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer );
void vbePutBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer );

void vbeGetBufferLinear( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer );
void vbePutBufferLinear( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer );


/* Draw-state routines */

void vbeSetWritePage( int page );

  /* Sets graphics page that will be written to by draw routines */

void vbeFlipPage( int page );

  /* Flips to specified page without waiting for a screen-refresh sync */

void vbeFlipPageDouble( int page );

  /* Flips to specified page after waiting for a screen-refresh sync */
  /* Used in double buffering */

void vbeFlipPageTriple( int page );

  /* Schedules flip to specified page during screen-refresh sync and returns immediately */
  /* Used in triple buffering */
  /* Function call supported if bit d10 of "vbeModeInfoBlock.modeAttributes" is set */

int vbeFlipStatus();

  /* Returns status of "vbeFlipPageTriple" call */
  /* Returns 0 if flip is still pending */
  /* Returns non-zero value if flip has ocurred */

void vbeWaitVerticalRefresh();

  /* Waits for video's vertical-refresh blank-period to begin */


/* Indexed color palette functions */

void vbePutPalette( int startIndex, int entries, unsigned long* palette );

  /* Sets palette entries */

void vbePutPaletteSynced( int startIndex, int entries, unsigned long* palette );

  /* Sets palette entries after waiting for screen-refresh sync */

void vbeClearVideo();

  /* Clears specified number of pages to black */


#ifdef __cplusplus
}
#endif


#endif
