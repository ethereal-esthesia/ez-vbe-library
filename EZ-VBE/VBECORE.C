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


#include <pc.h>           /* For port access */
#include <sys/farptr.h>   /* For far pointer routines */
#include <go32.h>         /* For "_dos_ds" & "__tb" */
#include <dpmi.h>         /* For DPMI functions */
#include <string.h>       /* For "strncomp" & "NULL" definition */
#include <stdlib.h>       /* For "strncomp" & "NULL" definition */
#include <time.h>         /* For "uclock" */
#include <math.h>         /* For "log" */
#include "vbecore.h"

#define vbeSegToPhys(addr) (((addr)&0xffff0000)>>12)+((addr)&0x0000ffff)
#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))

int vbeReturnCode;

/* VBE Variables */
static int vbeMode = -1;
static unsigned int vbeScreenOffset;
static unsigned int vbePageOffset;
static int vbeBytesPerPixel;
static int vbeInfoInit = 0;
static int vbeXRes = 0;
static int vbeYRes = 0;
static int vbeBitsPerPrimary;

/* Bank-mode variables */
static void vbeSetBankA( unsigned short bank );
static void vbeSetBankB( unsigned short bank );
static void (*vbeSetWriteBank)( unsigned short bank );
static void (*vbeSetReadBank)( unsigned short bank );
static int vbeWriteSegment;
static int vbeReadSegment;
static unsigned short vbeBankA;
static unsigned short vbeBankB;
static unsigned int vbeGranularityShift;

/* Linear-mode variables */
static __dpmi_meminfo vbeLinearMapping;
static int vbeLinearSelector = NULL;

static vbeInfoBlock vbeInfoBuffer;
static vbeModeInfoBlock vbeModeInfoBuffer;

static void vgaWaitVerticalRefresh();

static void vgaWaitVerticalRefresh()
{

  while( (inportb(0x3da)&0x08) )   /* If trace is already off, wait for next cycle */
    ;
  while( !(inportb(0x3da)&0x08) )  /* Wait for screen-trace to finish */
    ;

}

void vbeWaitVerticalRefresh()
{

  if( !(vbeInfoBuffer.capabilities&0x02) ){  /* VGA-compatability flag */

    vgaWaitVerticalRefresh();
    return;

  }

  __dpmi_regs reg;

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0001;  /* Get display start */
  __dpmi_int(0x10, &reg);

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0080;  /* Set display start during retrace */
  __dpmi_int(0x10, &reg);

}

static void vbeSetBankA( unsigned short bank )
{

  if( bank==vbeBankA )
    return;

  __dpmi_regs reg;

  /* Call VBE function 05h */
  reg.x.ax = 0x4f05;
  reg.x.bx = 0x0000;
  reg.x.dx = bank<<vbeGranularityShift;
  __dpmi_int(0x10, &reg);

  vbeBankA = bank;

}

static void vbeSetBankB( unsigned short bank )
{

  if( bank==vbeBankB )
    return;

  __dpmi_regs reg;

  /* Call VBE function 05h */
  reg.x.ax = 0x4f05;
  reg.x.bx = 0x0001;
  reg.x.dx = bank<<vbeGranularityShift;
  __dpmi_int(0x10, &reg);

  vbeBankB = bank;

}

static char* vbeCopySegString( char* ptr, char* strBuf )
{

  int register k;

  if((unsigned long) ptr==0)
    return NULL;

  unsigned long farPtr = vbeSegToPhys((unsigned long) ptr);
  _farsetsel(_dos_ds);

  ptr = strBuf;

  for( k = 0; k<255; k++ ){
    ptr[k] = _farnspeekb(farPtr+k);
    if( !ptr[k] )
      break;
  }

  return ptr;

}

int vbeGetInfo( vbeInfoBlock* infoBlock )
{

  vbeReturnCode = 0;

  if( vbeInfoInit ){

    if( infoBlock==&vbeInfoBuffer )
      return 0;

    /* Copy current controller information block */
    memcpy(infoBlock, &vbeInfoBuffer, sizeof(vbeInfoBuffer));
    return 0;

  }

  int register k;
  /* Conventional memory transfer buffer */
  unsigned long dosBuffer = __tb&0x000fffff;

  __dpmi_regs reg;

  /* Initialize buffer to zero */
  _farsetsel(_dos_ds);
  for( k = 0; k<512; k++ )
  _farnspokeb(dosBuffer+k, 0);

  dosmemput("VBE2", 4, dosBuffer);

  /* Call VBE function 00h */
  reg.x.ax = 0x4f00;
  reg.x.di = dosBuffer&0x000f;
  reg.x.es = (dosBuffer>>4)&0xffff;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

  /* Copy resulting data to physical memory */
  dosmemget(dosBuffer, 512, &vbeInfoBuffer);

  /* Quit if BIOS call was not supported */
  if( vbeReturnCode!=0x004f || strncmp(vbeInfoBuffer.vbeSignature, "VESA", 4) )
    return 1;

  /* Store information for reference */
  vbeInfoBuffer.vbeVersion = vbeInfoBuffer.vbeVersion;
  vbeInfoBuffer.totalMemory = vbeInfoBuffer.totalMemory;

  /* Copy conventional memory string values to physical memory */
  vbeInfoBuffer.oemStringPtr = vbeCopySegString(vbeInfoBuffer.oemStringPtr, vbeInfoBuffer.stringBuffer);
  vbeInfoBuffer.oemVendorNamePtr = vbeCopySegString(vbeInfoBuffer.oemVendorNamePtr, vbeInfoBuffer.stringBuffer+256);
  vbeInfoBuffer.oemProductNamePtr = vbeCopySegString(vbeInfoBuffer.oemProductNamePtr, vbeInfoBuffer.stringBuffer+512);
  vbeInfoBuffer.oemProductRevPtr = vbeCopySegString(vbeInfoBuffer.oemProductRevPtr, vbeInfoBuffer.stringBuffer+768);

  /* Copy mode list table to physical memory */
  unsigned long farPtr = vbeSegToPhys((unsigned long) vbeInfoBuffer.videoModePtr);
  vbeInfoBuffer.videoModePtr = vbeInfoBuffer.videoModeBuffer;
  unsigned short mode;
  _farsetsel(_dos_ds);

  for( k = 0; k<255 && (mode = _farnspeekw(farPtr+(k<<1)))!=0xffff; k++ )
    vbeInfoBuffer.videoModeBuffer[k] = mode;
  vbeInfoBuffer.videoModeBuffer[k] = 0xffff;

  /* Copy "vbeInfoBuffer" to "infoBlock" and set "vbeInfoInit" flag */
  memcpy(infoBlock, &vbeInfoBuffer, sizeof(vbeInfoBuffer));
  vbeInfoInit = 1;

  return 0;

}

int vbeGetModeInfo( vbeModeInfoBlock* infoBlock, unsigned short mode )
{

  vbeReturnCode = 0;

  mode &= 0x1ff;

  __dpmi_regs reg;
  int register k;

  /* Conventional memory transfer buffer */
  unsigned long dosBuffer = __tb&0xfffff;

  /* Initialize buffer to zero */
  _farsetsel(_dos_ds);
  for( k = 0; k<256; k++ )
    _farnspokeb(dosBuffer+k, 0);

  /* Manually update VBE mode info for mode 13h */
  if( (mode&0x17f)==0x13 ){

    infoBlock->modeAttributes = 0x001e;
    infoBlock->winAAttributes = 0x06;
    infoBlock->winBAttributes = 0x00;
    infoBlock->winGranularity = 64;
    infoBlock->winSize = 64;
    infoBlock->winASegment = 0xa000;
    infoBlock->winBSegment = 0x0000;
    infoBlock->winFuncPtr = NULL;
    infoBlock->bytesPerScanLine = 320;
    infoBlock->xResolution = 320;
    infoBlock->yResolution = 200;
    infoBlock->xCharSize = 8;
    infoBlock->yCharSize = 8;
    infoBlock->numberOfPlanes = 1;
    infoBlock->bitsPerPixel = 8;
    infoBlock->numberOfBanks = 1;
    infoBlock->memoryModel = 4;
    infoBlock->bankSize = 0;
    infoBlock->numberOfImagePages = 0;
    infoBlock->reservedPageFunction = 1;

    return 0;

  }

  /* Call VBE function 01h */
  reg.x.ax = 0x4f01;
  reg.x.di = dosBuffer&0x000f;
  reg.x.es = (dosBuffer>>4)&0xffff;
  reg.x.cx = mode&0x1ff;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

  /* Return error if call was not successful */
  if( vbeReturnCode!=0x004f )
    return 1;

  /* Copy resulting data to physical memory */
  dosmemget(dosBuffer, 256, infoBlock);

  /* Verify "vbeInfoBuffer" is initialized */
  vbeGetInfo(&vbeInfoBuffer);

  if( !(infoBlock->modeAttributes&0x10) )  /* Graphics mode flag */
    return 0;

  /* Update VBE 1.0 and VBE 1.1 information to VBE 1.2 specification */

  if( (vbeInfoBuffer.vbeVersion)<0x0102 ){

    /* Update optional information */
    if( !((infoBlock->modeAttributes)&0x02) ){

      /* Turn D1 (optional information present) on */
      infoBlock->modeAttributes |= 0x0001;
      /* Turn D2 (text output support) off because character sizes are undefined */
      infoBlock->modeAttributes &= 0xfffb;

      switch( mode&0x1ff )
      {

        case 0x100:

          infoBlock->xResolution = 640;
          infoBlock->yResolution = 400;
          infoBlock->numberOfPlanes = 1;
          infoBlock->bitsPerPixel = 8;
          infoBlock->memoryModel = 4;

          break;

        case 0x101:

          infoBlock->xResolution = 640;
          infoBlock->yResolution = 480;
          infoBlock->numberOfPlanes = 1;
          infoBlock->bitsPerPixel = 8;
          infoBlock->memoryModel = 4;

          break;

        case 0x102:

          infoBlock->xResolution = 800;
          infoBlock->yResolution = 600;
          infoBlock->numberOfPlanes = 4;
          infoBlock->bitsPerPixel = 4;
          infoBlock->memoryModel = 3;

          break;

        case 0x103:

          infoBlock->xResolution = 800;
          infoBlock->yResolution = 600;
          infoBlock->numberOfPlanes = 1;
          infoBlock->bitsPerPixel = 8;
          infoBlock->memoryModel = 4;

          break;

        case 0x104:

          infoBlock->xResolution = 1024;
          infoBlock->yResolution = 768;
          infoBlock->numberOfPlanes = 4;
          infoBlock->bitsPerPixel = 4;
          infoBlock->memoryModel = 3;

          break;

        case 0x105:

          infoBlock->xResolution = 1024;
          infoBlock->yResolution = 768;
          infoBlock->numberOfPlanes = 1;
          infoBlock->bitsPerPixel = 8;
          infoBlock->memoryModel = 4;

          break;

        case 0x106:

          infoBlock->xResolution = 1280;
          infoBlock->yResolution = 1024;
          infoBlock->numberOfPlanes = 4;
          infoBlock->bitsPerPixel = 4;
          infoBlock->memoryModel = 3;

          break;

        case 0x107:

          infoBlock->xResolution = 1280;
          infoBlock->yResolution = 1024;
          infoBlock->numberOfPlanes = 1;
          infoBlock->bitsPerPixel = 8;
          infoBlock->memoryModel = 4;

          break;

        default:
          return 1;

      }

      infoBlock->xCharSize = 0;
      infoBlock->yCharSize = 0;
      infoBlock->numberOfBanks = 1;
      infoBlock->bankSize = 0;
      infoBlock->reservedPageFunction = 1;

      /* It is possible to calculate "numberOfImagePages" for VBE 1.1 by testing
           for "totalMemory" in "getVbeInfo," however the default value of 0
           (1 image page) is used here since VBE 1.1 was supported on very few
           controllers */

    }

    /* Update packed pixel definition for VBE 1.0 and 1.1 */
    if( infoBlock->memoryModel==4 ){

      if( infoBlock->bitsPerPixel==16 ){

        infoBlock->bitsPerPixel = 15;
        infoBlock->redMaskSize = 5;
        infoBlock->redFieldPosition = 10;
        infoBlock->greenMaskSize = 5;
        infoBlock->greenFieldPosition = 5;
        infoBlock->blueMaskSize = 5;
        infoBlock->blueFieldPosition = 0;
        infoBlock->memoryModel = 6;

      }

      if( infoBlock->bitsPerPixel==24 || infoBlock->bitsPerPixel==32 ){

        infoBlock->redMaskSize = 8;
        infoBlock->redFieldPosition = 16;
        infoBlock->greenMaskSize = 8;
        infoBlock->greenFieldPosition = 8;
        infoBlock->blueMaskSize = 8;
        infoBlock->blueFieldPosition = 0;
        infoBlock->memoryModel = 6;

      }

    }

  }

  /* Update VBE 1.2 and 2.0 information to VBE 3.0 specification */

  if( vbeInfoBuffer.vbeVersion<0x0300 ){

    int d6 = (infoBlock->modeAttributes)&0x40;
    int d7 = (infoBlock->modeAttributes)&0x80;

    /* Update banked mode information */
    if( (!d6 && !d7) || (!d6 && d7) )
      infoBlock->bnkNumberOfImagePages = infoBlock->numberOfImagePages;

    /* Update linear mode information */
    if( (d6 && d7) || (!d6 && d7) ){

      infoBlock->linBytesPerScanLine = infoBlock->bytesPerScanLine;
      infoBlock->linNumberOfImagePages = infoBlock->numberOfImagePages;
      infoBlock->linRedMaskSize = infoBlock->redMaskSize;
      infoBlock->linRedFieldPosition = infoBlock->redFieldPosition;
      infoBlock->linGreenMaskSize = infoBlock->greenMaskSize;
      infoBlock->linGreenFieldPosition = infoBlock->greenFieldPosition;
      infoBlock->linBlueMaskSize = infoBlock->blueMaskSize;
      infoBlock->linBlueFieldPosition = infoBlock->blueFieldPosition;
      infoBlock->linRsvdMaskSize = infoBlock->rsvdMaskSize;
      infoBlock->linRsvdFieldPosition = infoBlock->rsvdFieldPosition;

    }

  }

  /* Update "numImagePages" fields for controllers that do not report this */

  if( (vbeInfoBuffer.vbeVersion)>=0x0102 ){

    int divisor = (int)(infoBlock->yResolution)*(infoBlock->bytesPerScanLine);
    divisor /= infoBlock->numberOfPlanes;

    int maxImagePages = ((int)(vbeInfoBuffer.totalMemory)<<16)/divisor - 1;

    if( maxImagePages==-1 ){
      maxImagePages = 0;
      infoBlock->modeAttributes &= 0xfffe;  /* Report that mode is not supported */
    }

    /* "maxImagePages" may refer to more pages than are addressable by flip-routine */
    int maxFlipPages = (0xffff+(infoBlock->yResolution))/(infoBlock->yResolution);
    maxFlipPages--;
    if( maxImagePages>maxFlipPages )
      maxImagePages = maxFlipPages;

    if( infoBlock->numberOfImagePages>maxImagePages )
      infoBlock->numberOfImagePages = maxImagePages;
    if( infoBlock->linNumberOfImagePages>maxImagePages )
      infoBlock->linNumberOfImagePages = maxImagePages;

    /* Addressable banked image-pages may be fewer still */
    long long maxBankedImagePages = 0xffff0000/infoBlock->winGranularity/divisor;  //********
    maxBankedImagePages--;
    if( (int)maxBankedImagePages<maxImagePages )
      maxImagePages = (int)maxBankedImagePages;

    if( infoBlock->bnkNumberOfImagePages>maxImagePages )
      infoBlock->bnkNumberOfImagePages = maxImagePages;

  }

  return 0;

}

unsigned short vbeGetMode()
{

  vbeReturnCode = 0;

  if( vbeMode==-1 ){

    __dpmi_regs reg;

    /* Call VBE function 03h */
    reg.x.ax = 0x4f03;
    __dpmi_int(0x10, &reg);

    vbeMode = reg.x.bx&0x7fff;  /* Set VBE memory-clear flag to default of 0 */

    if( !(vbeMode&0x0100) )  /* VBE mode flag */
      vbeMode &= 0x7f;  /* Set VGA memory-clear flag to default of 0 */

  }

  return vbeMode;

}

int vbeSetMode( unsigned short mode )
{

  vbeReturnCode = 0;

  /* Verify "vbeInfoBuffer" is initialized */
  vbeGetInfo(&vbeInfoBuffer);

  /* Make sure settings from a previous mode-set are reset */
  if( vbeLinearSelector!=NULL ){
    __dpmi_free_physical_address_mapping(&vbeLinearMapping);
    __dpmi_free_ldt_descriptor(vbeLinearSelector);
    vbeLinearSelector = NULL;
  }

  /* Check if mode is a VGA mode */
  if( !(mode&0x0100) ){

    if( vbeInfoBuffer.capabilities&0x02 )  /* VGA-compatability bit */
      return 1;

    /* Call VGA function 00h */
    __dpmi_regs reg;
    reg.h.ah = 0x00;
    reg.h.al = mode;
    __dpmi_int(0x10, &reg);

    /* It is assumed that the call was successful */
    vbeMode = mode&0x7f;
    return 0;

  }

//Note*** should scan-test for invalid mode just in case






  __dpmi_regs reg;

  /* Call VBE function 02h */
  reg.x.ax = 0x4f02;
  reg.x.bx = mode;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

  if( vbeReturnCode!=0x004f )
    return 1;
  vbeMode = mode&0x7fff;
  return 0;

}

int vbeInitMode()
{

  vbeReturnCode = 0;

  /* Make sure settings from a previous mode-set are reset */
  if( vbeLinearSelector!=NULL ){
    __dpmi_free_physical_address_mapping(&vbeLinearMapping);
    __dpmi_free_ldt_descriptor(vbeLinearSelector);
    vbeLinearSelector = NULL;
  }
  /* Verify "vbeInfoBuffer" is initialized */
  vbeGetInfo(&vbeInfoBuffer);

  int mode = vbeMode;
  if( vbeGetModeInfo(&vbeModeInfoBuffer, mode) )
    return 2;
  if( ( vbeModeInfoBuffer.memoryModel!=4   &&
        vbeModeInfoBuffer.memoryModel!=6 ) ||
      ( vbeModeInfoBuffer.bitsPerPixel!=8  &&
        vbeModeInfoBuffer.bitsPerPixel!=15 &&
        vbeModeInfoBuffer.bitsPerPixel!=16 &&
        vbeModeInfoBuffer.bitsPerPixel!=24 &&
        vbeModeInfoBuffer.bitsPerPixel!=32 ) )
    return 2;

  int register k;

  /* Check linear-mode bit */
  if( !(mode&0x4000) ){

    /* Initialize banking variables */
    vbeGranularityShift = 0;
    for( k = vbeModeInfoBuffer.winGranularity; k<vbeModeInfoBuffer.winSize; k <<= 1 )
      vbeGranularityShift++;

    /* By default, force bank-set calls below to set initial bank state */
    vbeBankA = 1;
    vbeBankB = 1;

    if( vbeModeInfoBuffer.winAAttributes==0 && vbeModeInfoBuffer.winBAttributes==0 ){

      /* No banking support */
      vbeSetWriteBank = &vbeSetBankA;
      vbeSetReadBank = &vbeSetBankA;
      vbeWriteSegment = 0xa0000;
      vbeReadSegment = 0xa0000;
      /* Do not set initial bank settings */
      vbeBankA = 0;
      vbeBankB = 0;

    }
    if( vbeModeInfoBuffer.winBAttributes||0x02 ){

      /* Window B is readable */
      vbeSetReadBank = &vbeSetBankB;
      vbeReadSegment = vbeModeInfoBuffer.winBSegment<<4;

    }
    if( vbeModeInfoBuffer.winBAttributes||0x04 ){

      /* Window B is writable */
      vbeSetWriteBank = &vbeSetBankB;
      vbeWriteSegment = vbeModeInfoBuffer.winBSegment<<4;

    }
    if( vbeModeInfoBuffer.winAAttributes||0x02 ){

      /* Window A is readable */
      vbeSetReadBank = &vbeSetBankA;
      vbeReadSegment = vbeModeInfoBuffer.winASegment<<4;

    }
    if( vbeModeInfoBuffer.winAAttributes||0x04 ){

      /* Window A is writable */
      vbeSetWriteBank = &vbeSetBankA;
      vbeWriteSegment = vbeModeInfoBuffer.winASegment<<4;

    }

    vbeSetWriteBank(0);
    vbeSetReadBank(0);

  }
  else{

    /* Initialize linear-mode variables */
    vbeLinearMapping.address = vbeModeInfoBuffer.physBasePtr;
    vbeLinearMapping.size = vbeInfoBuffer.totalMemory<<16;
    if( __dpmi_physical_address_mapping(&vbeLinearMapping) )
      return 1;

    /* Allocate LDT descriptor */
    vbeLinearSelector = __dpmi_allocate_ldt_descriptors(1);
    if( vbeLinearSelector<0 ){
      __dpmi_free_physical_address_mapping(&vbeLinearMapping);
      return 1;
    }

    /* Set descriptor location and size */
    __dpmi_set_segment_base_address(vbeLinearSelector, vbeLinearMapping.address);
    __dpmi_set_segment_limit(vbeLinearSelector, vbeLinearMapping.size-1);

  }

  vbePageOffset = 0;
  vbeScreenOffset = 0;
  vbeBytesPerPixel = (vbeModeInfoBuffer.bitsPerPixel+1)>>3;
  vbeXRes = vbeModeInfoBuffer.xResolution;
  vbeYRes = vbeModeInfoBuffer.yResolution;

  /* Upgrade to 8-bits-per-primary if possible */

  if( vbeInfoBuffer.capabilities&0x01 )
  {

    /* Call VBE function 08h */
    __dpmi_regs reg;
    reg.x.ax = 0x4f08;
    reg.x.bx = 0x0800;
    __dpmi_int(0x10, &reg);
    vbeReturnCode = reg.x.ax;

    if( vbeReturnCode!=0x004f)
      vbeBitsPerPrimary = 6;
    else{
      reg.h.bl = 0x01;
      __dpmi_int(0x10, &reg);
        vbeBitsPerPrimary = reg.h.bh;
    }

  }
  else
  {
    vbeBitsPerPrimary = 6;
  }


  /********************/
  /* Should accept alternate info for settings in VBE 3.0 like double scan */



  return 0;

}

void vbeSetActiveScreenSize( int xRes, int yRes )
{

  vbeScreenOffset = ((vbeModeInfoBuffer.xResolution-xRes)>>1)*vbeBytesPerPixel+
                    ((vbeModeInfoBuffer.yResolution-yRes)>>1)*
                    vbeModeInfoBuffer.bytesPerScanLine;
  vbeXRes = xRes;
  vbeYRes = yRes;
  vbeFlipPage(0);
  vbeSetWritePage(0);

}

void vbeGetState( void* stateBuffer )
{

}

void vbeSetState( void* stateBuffer )
{

}

unsigned short rgbTo15( unsigned long color )
{

  unsigned short r = 0;
  unsigned long t;

  color &= 0x00fcfcfc;
  color += 0x00040404;
  t = color;
  t &= 0x01010100;
  t >>= 6;
  color -= t;

  r |= (color>>3)&0x0000001f;
  r |= (color>>6)&0x000003e0;
  r |= (color>>9)&0x00007c00;

  return r;

}

unsigned short rgbTo16( unsigned long color )
{

  unsigned short r = 0;
  unsigned long t;

  color &= 0x00fcfefc;
  color += 0x00040204;

  t =  color&0x01010100;

  /* Line up r, g, and b */
  t += 0x01000100;
  t &= 0x02010200;

  color -= t>>7;

  r |= (color>>3)&0x0000001f;
  r |= (color>>5)&0x000007e0;
  r |= (color>>8)&0x0000f800;

  return r;

}

unsigned long _15ToRgb( unsigned short color )
{
  unsigned long r;

  r = (color<<9)&0xf80000;
  r |= (color<<6)&0x00f800;
  r |= (color<<3)&0x0000f8;

  return r;
}

unsigned long _16ToRgb( unsigned short color )
{
  unsigned long r;

  r = (color<<8)&0xf80000;
  r |= (color<<5)&0x00fc00;
  r |= (color<<3)&0x0000f8;

  return r;
}

unsigned char vbeGetPixel8( int x, int y )
{

  unsigned char r;
  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetReadBank(offset>>16);
  r = _farpeekb(_dos_ds, vbeWriteSegment+(unsigned short)offset);
  return r;

}

unsigned short vbeGetPixel16( int x, int y )
{

  unsigned short r;
  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetReadBank(offset>>16);
  r = _farpeekw(_dos_ds, vbeWriteSegment+(unsigned short)offset);
  return r;

}

unsigned long vbeGetPixel24( int x, int y )
{

  unsigned long r;
  unsigned int offset = x+(x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farsetsel(_dos_ds);

  if( offset&0x01 ){
    vbeSetReadBank(++offset>>16);
    r = _farnspeekw(vbeWriteSegment+(unsigned short)offset)<<8;
    vbeSetReadBank(--offset>>16);
    r |= _farnspeekb(vbeWriteSegment+(unsigned short)offset);
  }
  else{
    vbeSetReadBank(offset>>16);
    r = _farnspeekw(vbeWriteSegment+(unsigned short)offset);
    vbeSetReadBank((offset+=2)>>16);
    r |= _farnspeekb(vbeWriteSegment+(unsigned short)offset)<<16;
  }

  return r;

}

unsigned long vbeGetPixel32( int x, int y )
{

  unsigned long r;
  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetReadBank(offset>>16);
  r = _farpeekl(_dos_ds, vbeWriteSegment+(unsigned short)offset);
  return r;

}

void vbePutPixel8( int x, int y, unsigned char index )
{

  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetWriteBank(offset>>16);
  _farpokeb(_dos_ds, vbeWriteSegment+(unsigned short)offset, index);

}

void vbePutPixel16( int x, int y, unsigned short color )
{

  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetWriteBank(offset>>16);
  _farpokew(_dos_ds, vbeWriteSegment+(unsigned short)offset, color);

}

void vbePutPixel24( int x, int y, unsigned long color )
{

  unsigned int offset = x+(x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetWriteBank(offset>>16);
  _farsetsel(_dos_ds);
  if( offset&0x01 ){
    _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)color);
    vbeSetWriteBank(++offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)(color>>8));
  }
  else{
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)color);
    vbeSetWriteBank((offset+=2)>>16);
    _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)(color>>16));
  }

}

void vbePutPixel32( int x, int y, unsigned long color )
{

  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  vbeSetWriteBank(offset>>16);
  _farpokel(_dos_ds, vbeWriteSegment+(unsigned short)offset, color);

}

void vbePutXLine8( int x, int y, int length, unsigned char index )
{

  if( length==0 )
    return;

  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long indexDWord = index;
  indexDWord |= indexDWord<<8;
  indexDWord |= indexDWord<<16;

  _farsetsel(_dos_ds);

  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  if( offset&0x03 ){

    /* First word */
    if( offset&0x01 ){
      vbeSetWriteBank(offset>>16);
      _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)indexDWord);
      offset++;
      length--;
    }
    else{
      if( length==1 ){
        vbeSetWriteBank(offset>>16);
        _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)indexDWord);
        return;
      }
      vbeSetWriteBank(offset>>16);
      _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)indexDWord);
      offset += 2;
      length -= 2;
    }

    if( length==0 )
      return;

    /* Second word */
    if( offset&0x02 ){

      if( length==1 ){
        vbeSetWriteBank(offset>>16);
        _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)indexDWord);
        return;
      }
      vbeSetWriteBank(offset>>16);
      _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)indexDWord);
      offset += 2;
      length -= 2;

    }

    if( length==0 )
      return;

  }

  /* Full d-words */
  while( length>=4 ){

    vbeSetWriteBank(offset>>16);
    _farnspokel(vbeWriteSegment+(unsigned short)offset, indexDWord);
    offset += 4;
    length -= 4;

  }

  /* Last partial d-word */
  if( length>=2 ){
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)indexDWord);
    offset += 2;
    length -= 2;
  }

  if( length==0 )
    return;

  vbeSetWriteBank(offset>>16);
  _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)indexDWord);

}

void vbePutXLine16( int x, int y, int length, unsigned short color )
{

  if( length==0 )
    return;

  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long colorDWord = color|(color<<16);

  _farsetsel(_dos_ds);

  if( offset&0x02 ){
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, color);
    offset += 2;
    length--;
  }

  while( length>=2 ){
    vbeSetWriteBank(offset>>16);
    _farnspokel(vbeWriteSegment+(unsigned short)offset, colorDWord);
    offset += 4;
    length -= 2;
  }

  if( length ){
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, color);
    offset += 2;
  }

}

void vbePutXLine24( int x, int y, int length, unsigned long color )
{

  if( length==0 )
    return;

  x += (x<<1);
  length += length<<1;
  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long colorDWord = color;
  colorDWord &= 0x00ffffff;

  _farsetsel(_dos_ds);
  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  switch( offset&0x03 ){

  case 0:
    colorDWord |= colorDWord<<24;
    break;

  case 1:
    colorDWord = (colorDWord<<8)|(colorDWord>>16);
    vbeSetWriteBank(offset>>16);
    _farnspokeb(vbeWriteSegment+(unsigned short)(offset++), (unsigned char)(colorDWord>>8));
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)(colorDWord>>16));
    offset += 2;
    length -= 3;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 2:
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)(colorDWord>>16));
    offset += 2;
    length -= 2;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 3:
    colorDWord |= colorDWord>>24;
    vbeSetWriteBank(offset>>16);
    _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)colorDWord);
    offset++;
    length--;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  }

  /* Full d-words */
  while( length>=4 ){

    vbeSetWriteBank(offset>>16);
    _farnspokel(vbeWriteSegment+(unsigned short)offset, colorDWord);
    offset += 4;
    length -= 4;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);

  }

  /* Last partial d-word */
  switch( length ){

  case 1:
    vbeSetWriteBank(offset>>16);
    _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)colorDWord);
    break;

  case 2:
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)colorDWord);
    break;

  case 3:
    vbeSetWriteBank(offset>>16);
    _farnspokew(vbeWriteSegment+(unsigned short)offset, (unsigned short)colorDWord);
    vbeSetWriteBank((offset += 2)>>16);
    _farnspokeb(vbeWriteSegment+(unsigned short)offset, (unsigned char)(colorDWord>>16));
    break;

  }

}

void vbePutXLine32( int x, int y, int length, unsigned long color )
{

  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farsetsel(_dos_ds);

  while( length-- ){
    vbeSetWriteBank(offset>>16);
    _farnspokel(vbeWriteSegment+(unsigned short)offset, color);
    offset += 4;
  }

}

unsigned char vbeGetPixelLinear8( int x, int y )
{

  unsigned char r;
  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  r = _farpeekb(vbeLinearSelector, offset);
  return r;

}

unsigned short vbeGetPixelLinear16( int x, int y )
{

  unsigned short r;
  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  r = _farpeekw(vbeLinearSelector, offset);
  return r;

}

unsigned long vbeGetPixelLinear24( int x, int y )
{

  unsigned long r;
  unsigned int offset = x+(x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farsetsel(vbeLinearSelector);

  if(offset&0x01){
    r = _farnspeekw(++offset)<<8;
    r |= _farnspeekb(--offset);
  }
  else{
    r = _farnspeekw(offset);
    r |= _farnspeekb(offset+2)<<16;
  }

  return r;

}

unsigned long vbeGetPixelLinear32( int x, int y )
{

  unsigned long r;
  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  r = _farpeekl(vbeLinearSelector, offset);
  return r;

}

void vbePutPixelLinear8( int x, int y, unsigned char index )
{

  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farpokeb(vbeLinearSelector, offset, index);

}

void vbePutPixelLinear16( int x, int y, unsigned short color )
{

  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farpokew(vbeLinearSelector, offset, color);

}

void vbePutPixelLinear24( int x, int y, unsigned long color )
{

  unsigned int offset = x+(x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farsetsel(vbeLinearSelector);
  if(offset&0x01){
    _farnspokeb(offset, (unsigned char)color);
    _farnspokew(++offset, (unsigned short)(color>>8));
  }
  else{
    _farnspokew(offset, (unsigned short)color);
    _farnspokeb(offset+2, (unsigned char)(color>>16));
  }

}

void vbePutPixelLinear32( int x, int y, unsigned long color )
{

  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farpokel(vbeLinearSelector, offset, color);

}

void vbePutXLineLinear8( int x, int y, int length, unsigned char index )
{

  if( length==0 )
    return;

  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long indexDWord = index;
  indexDWord |= indexDWord<<8;
  indexDWord |= indexDWord<<16;

  _farsetsel(vbeLinearSelector);

  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  if( offset&0x03 ){

    /* First word */
    if( offset&0x01 ){
      _farnspokeb(offset, (unsigned char)indexDWord);
      offset++;
      length--;
    }
    else{
      if( length==1 ){
        _farnspokeb(offset, (unsigned char)indexDWord);
        return;
      }
      _farnspokew(offset, (unsigned short)indexDWord);
      offset += 2;
      length -= 2;
    }

    if( length==0 )
      return;

    /* Second word */
    if( offset&0x02 ){

      if( length==1 ){
        _farnspokeb(offset, (unsigned char)indexDWord);
        return;
      }
      _farnspokew(offset, (unsigned short)indexDWord);
      offset += 2;
      length -= 2;

    }

    if( length==0 )
      return;

  }

  /* Full d-words */
  while( length>=4 ){

    _farnspokel(offset, indexDWord);
    offset += 4;
    length -= 4;

  }

  /* Last partial d-word */
  if( length>=2 ){
    _farnspokew(offset, (unsigned short)indexDWord);
    offset += 2;
    length -= 2;
  }

  if( length==0 )
    return;

  _farnspokeb(offset, (unsigned char)indexDWord);

}

void vbePutXLineLinear16( int x, int y, int length, unsigned short color )
{

  if( length==0 )
    return;

  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long colorDWord = color|(color<<16);

  _farsetsel(vbeLinearSelector);

  if( offset&0x02 ){
    _farnspokew(offset, color);
    offset += 2;
    length--;
  }

  while( length>=2 ){
    _farnspokel(offset, colorDWord);
    offset += 4;
    length -= 2;
  }

  if( length ){
    _farnspokew(offset, color);
    offset += 2;
  }

}

void vbePutXLineLinear24( int x, int y, int length, unsigned long color )
{

  if( length==0 )
    return;

  x += (x<<1);
  length += length<<1;
  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned long colorDWord = color;
  colorDWord &= 0x00ffffff;

  _farsetsel(vbeLinearSelector);
  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  switch( offset&0x03 ){

  case 0:
    colorDWord |= colorDWord<<24;
    break;

  case 1:
    colorDWord = (colorDWord<<8)|(colorDWord>>16);
    _farnspokeb(offset++, (unsigned char)(colorDWord>>8));
    _farnspokew(offset, (unsigned short)(colorDWord>>16));
    offset += 2;
    length -= 3;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 2:
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    _farnspokew(offset, (unsigned short)(colorDWord>>16));
    offset += 2;
    length -= 2;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 3:
    colorDWord |= colorDWord>>24;
    _farnspokeb(offset, (unsigned char)colorDWord);
    offset++;
    length--;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  }

  /* Full d-words */
  while( length>=4 ){

    _farnspokel(offset, colorDWord);
    offset += 4;
    length -= 4;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);

  }

  /* Last partial d-word */
  switch( length ){

  case 1:
    _farnspokeb(offset, (unsigned char)colorDWord);
    break;

  case 2:
    _farnspokew(offset, (unsigned short)colorDWord);
    break;

  case 3:
    _farnspokew(offset, (unsigned short)colorDWord);
    _farnspokeb(offset+2, (unsigned char)(colorDWord>>16));
    break;

  }

}

void vbePutXLineLinear32( int x, int y, int length, unsigned long color )
{

  unsigned int offset = (x<<2)+y*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  _farsetsel(vbeLinearSelector);

  while( length-- ){
    _farnspokel(offset, color);
    offset += 4;
  }

}

int vbeAllocateBuffer( int newXSize, int newYSize, int bpp, vbeVideoBuffer* buffer )
{

  bpp++;
  int size = newXSize*newYSize*(bpp>>3);
  size = (size+3)&(~3l);  /* Size rounded to next highest 4 */
  unsigned long* newBuffer = (unsigned long*)malloc(size);
  if( newBuffer==NULL ){
    buffer->xSize = 0;
    buffer->xSizeBytes = 0;
    buffer->ySize = 0;
    return 1;
  }
  buffer->buffer = newBuffer;
  buffer->xSize = newXSize;
  buffer->xSizeBytes = newXSize*(bpp>>3);
  buffer->ySize = newYSize;

  return 0;

}

void vbeClearBuffer( vbeVideoBuffer* buffer )
{

  int register k;
  for( k = ((buffer->xSizeBytes)*(buffer->ySize)>>2)-1; k>=0; k-- )
    buffer->buffer[k] = 0ul;
  return;

}

void vbeCopyBuffer( int xStart, int yStart, int xSize, int ySize, int sourceXStart, int sourceYStart, vbeVideoBuffer* destination, vbeVideoBuffer* source )
{

  if( xSize<=0 )
    return;

  switch( vbeBytesPerPixel ){

  case 2:  /* Multiply by 2 */
    xSize <<= 1;
    xStart <<= 1;
    sourceXStart <<= 1;
    break;

  case 3:  /* Multiply by 3 */
    xSize += xSize<<1;
    xStart += xStart<<1;
    sourceXStart += sourceXStart<<1;
    break;

  case 4:  /* Multiply by 4 */
    xSize <<= 2;
    xStart <<= 2;
    sourceXStart <<= 2;
    break;

  }

  unsigned int srcYOffset = sourceXStart+sourceYStart*(source->xSizeBytes);
  unsigned int destYOffset = xStart+yStart*(destination->xSizeBytes);

  int y;

  for( y = ySize; y>0; y--, srcYOffset += source->xSizeBytes, destYOffset += destination->xSizeBytes )
    memcpy((void*)(source->buffer)+srcYOffset, (void*)(destination->buffer)+destYOffset, xSize);

}

unsigned char vbeGetPixelBuffer8( int x, int y,  vbeVideoBuffer* buffer )
{

  return ((unsigned char*)buffer->buffer)[x+y*(buffer->xSize)];

}

unsigned short vbeGetPixelBuffer16( int x, int y, vbeVideoBuffer* buffer )
{

  return ((unsigned short*)buffer->buffer)[x+y*(buffer->xSize)];

}

unsigned long vbeGetPixelBuffer24( int x, int y, vbeVideoBuffer* buffer )
{

  unsigned long r;
  unsigned int offset = x+y*(buffer->xSize);
  offset += offset<<1;  /* Multiply by 3 */
  memcpy(&r, (void*)(buffer->buffer)+offset, 3);
  return r;

}

unsigned long vbeGetPixelBuffer32( int x, int y, vbeVideoBuffer* buffer )
{

  unsigned long r;
  r = buffer->buffer[x+y*(buffer->xSize)];
  return r;

}
void vbePutPixelBuffer8( int x, int y, unsigned char index, vbeVideoBuffer* buffer )
{

  ((unsigned char*)buffer->buffer)[x+y*(buffer->xSize)] = index;

}

void vbePutPixelBuffer16( int x, int y, unsigned short color, vbeVideoBuffer* buffer )
{

  ((unsigned short*)buffer->buffer)[x+y*(buffer->xSize)] = color;

}

void vbePutPixelBuffer24( int x, int y, unsigned long color, vbeVideoBuffer* buffer )
{

  unsigned int offset = x+y*(buffer->xSize);
  offset += offset<<1;  /* Multiply by 3 */

  memcpy((void*)(buffer->buffer)+offset, &color, 3);

}

void vbePutPixelBuffer32( int x, int y, unsigned long color, vbeVideoBuffer* buffer )
{

  buffer->buffer[x+y*(buffer->xSize)] = color;

}

void vbePutXLineBuffer8( int x, int y, int length, unsigned char index, vbeVideoBuffer* buffer )
{

  if( length==0 )
    return;

  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine;
  unsigned long indexDWord = index;
  indexDWord |= indexDWord<<8;
  indexDWord |= indexDWord<<16;

  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  if( offset&0x03 ){

    /* First word */
    if( offset&0x01 ){
      ((unsigned char*)buffer->buffer)[offset] = (unsigned char)indexDWord;
      offset++;
      length--;
    }
    else{
      if( length==1 ){
        ((unsigned char*)buffer->buffer)[offset] = (unsigned char)indexDWord;
        return;
      }
      ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)indexDWord;
      offset += 2;
      length -= 2;
    }

    if( length==0 )
      return;

    /* Second word */
    if( offset&0x02 ){

      if( length==1 ){
        ((unsigned char*)buffer->buffer)[offset] = (unsigned char)indexDWord;
        return;
      }
      ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)indexDWord;
      offset += 2;
      length -= 2;

    }

    if( length==0 )
      return;

  }

  /* Full d-words */
  while( length>=4 ){

    buffer->buffer[offset>>2] = indexDWord;
    offset += 4;
    length -= 4;

  }

  /* Last partial d-word */
  if( length>=2 ){
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)indexDWord;
    offset += 2;
    length -= 2;
  }

  if( length==0 )
    return;

  ((unsigned char*)buffer->buffer)[offset] = (unsigned char)indexDWord;

}

void vbePutXLineBuffer16( int x, int y, int length, unsigned short color, vbeVideoBuffer* buffer )
{

  if( length==0 )
    return;

  unsigned int offset = (x<<1)+y*vbeModeInfoBuffer.bytesPerScanLine;
  unsigned long colorDWord = color|(color<<16);

  if( offset&0x02 ){
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)colorDWord;
    offset += 2;
    length--;
  }

  while( length>=2 ){
    buffer->buffer[offset>>2] = colorDWord;
    offset += 4;
    length -= 2;
  }

  if( length ){
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)colorDWord;
    offset += 2;
  }

}

void vbePutXLineBuffer24( int x, int y, int length, unsigned long color, vbeVideoBuffer* buffer )
{

  if( length==0 )
    return;

  x += (x<<1);
  length += length<<1;
  unsigned int offset = x+y*vbeModeInfoBuffer.bytesPerScanLine;
  unsigned long colorDWord = color;
  colorDWord &= 0x00ffffff;

  /* Speed-optimized placement for horizontal scan */

  /* First partial d-word */
  switch( offset&0x03 ){

  case 0:
    colorDWord |= colorDWord<<24;
    break;

  case 1:
    colorDWord = (colorDWord<<8)|(colorDWord>>16);
    ((unsigned char*)buffer->buffer)[offset++] = (unsigned char)(colorDWord>>8);
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)(colorDWord>>16);
    offset += 2;
    length -= 3;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 2:
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)(colorDWord>>16);
    offset += 2;
    length -= 2;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  case 3:
    colorDWord |= colorDWord>>24;
    ((unsigned char*)buffer->buffer)[offset] = (unsigned char)colorDWord;
    offset++;
    length--;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);
    break;

  }

  /* Full d-words */
  while( length>=4 ){

    buffer->buffer[offset>>2] = colorDWord;
    offset += 4;
    length -= 4;
    colorDWord &= 0x00ffffff;
    colorDWord = (colorDWord<<16)|(colorDWord>>8);

  }

  /* Last partial d-word */
  switch( length ){

  case 1:
    ((unsigned char*)buffer->buffer)[offset] = (unsigned char)colorDWord;
    break;

  case 2:
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)colorDWord;
    break;

  case 3:
    ((unsigned short*)buffer->buffer)[offset>>1] = (unsigned short)colorDWord;
    ((unsigned char*)buffer->buffer)[offset+2] = (unsigned char)(colorDWord>>16);
    break;

  }

}

void vbePutXLineBuffer32( int x, int y, int length, unsigned long color, vbeVideoBuffer* buffer )
{

  unsigned int offset = x+y*(buffer->xSize);
  while( length-- ){
    buffer->buffer[offset] = color;
    offset++;
  }

}

void vbeGetBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer )
{

  if( xSize<=0 )
    return;

  switch( vbeBytesPerPixel ){

  case 2:  /* Multiply by 2 */
    xSize <<= 1;
    xStart <<= 1;
    bufferXStart <<= 1;
    break;

  case 3:  /* Multiply by 3 */
    xSize += xSize<<1;
    xStart += xStart<<1;
    bufferXStart += bufferXStart<<1;
    break;

  case 4:  /* Multiply by 4 */
    xSize <<= 2;
    xStart <<= 2;
    bufferXStart <<= 2;
    break;

  }

  unsigned int yOffset = xStart+yStart*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned int offset;
  unsigned int remSize = 0;
  unsigned int bufferYOffset = bufferXStart+bufferYStart*(buffer->xSizeBytes);
  unsigned int bufferOffset;
  int size;
  int y;
  _farsetsel(_dos_ds);

  for( y = ySize; y>0; y--, yOffset += vbeModeInfoBuffer.bytesPerScanLine, bufferYOffset += buffer->xSizeBytes ){

    size = xSize;
    offset = yOffset;
    bufferOffset = bufferYOffset;

    /* Speed-optimized placement for horizontal scan */

    do{

      if( remSize!=0 ){
        size = remSize;
        remSize = 0;
      }

      vbeSetWriteBank(offset>>16);

      /* Handle scanline crossing bank boundary */
      if( (offset>>16)!=((offset+size)>>16) ){
        unsigned int newSize = (0x10000-(offset&0xffff));
        remSize = size-newSize;
        size = newSize;
      }

      /* First partial d-word */
      if( bufferOffset&0x03 ){

        /* First word */
        if( bufferOffset&0x01 ){
          ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(vbeWriteSegment+(unsigned short)offset);
          offset++;
          bufferOffset++;
          size--;
        }
        else{
          if( size==1 ){
            ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(vbeWriteSegment+(unsigned short)offset);
            continue;
          }
          ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(vbeWriteSegment+(unsigned short)offset);
          offset += 2;
          bufferOffset += 2;
          size -= 2;
        }

        if( size==0 )
          continue;

        /* Second word */
        if( bufferOffset&0x02 ){

          if( size==1 ){
            ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(vbeWriteSegment+(unsigned short)offset);
            continue;
          }
          ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(vbeWriteSegment+(unsigned short)offset);
          offset += 2;
          bufferOffset += 2;
          size -= 2;

        }

        if( size==0 )
          continue;

      }

      /* Full d-words */
      while( size>=4 ){

        buffer->buffer[bufferOffset>>2] = _farnspeekl(vbeWriteSegment+(unsigned short)offset);
        offset += 4;
        bufferOffset += 4;
        size -= 4;

      }

      /* Last partial d-word */
      if( size>=2 ){
        ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(vbeWriteSegment+(unsigned short)offset);
        offset += 2;
        bufferOffset += 2;
        size -= 2;
      }

      if( size!=0 ){
        ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(vbeWriteSegment+(unsigned short)offset);
        offset++;
        bufferOffset++;
      }

    } while( remSize!=0 );

  }

}

void vbePutBuffer( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer )
{

  if( xSize<=0 )
    return;

  switch( vbeBytesPerPixel ){

  case 2:  /* Multiply by 2 */
    xSize <<= 1;
    xStart <<= 1;
    bufferXStart <<= 1;
    break;

  case 3:  /* Multiply by 3 */
    xSize += xSize<<1;
    xStart += xStart<<1;
    bufferXStart += bufferXStart<<1;
    break;

  case 4:  /* Multiply by 4 */
    xSize <<= 2;
    xStart <<= 2;
    bufferXStart <<= 2;
    break;

  }

  unsigned int yOffset = xStart+yStart*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned int offset;
  unsigned int remSize = 0;
  unsigned int bufferYOffset = bufferXStart+bufferYStart*(buffer->xSizeBytes);
  unsigned int bufferOffset;
  int size;
  int y;
  _farsetsel(_dos_ds);

  for( y = ySize; y>0; y--, yOffset += vbeModeInfoBuffer.bytesPerScanLine, bufferYOffset += buffer->xSizeBytes ){

    size = xSize;
    offset = yOffset;
    bufferOffset = bufferYOffset;

    /* Speed-optimized placement for horizontal scan */

    do{

      if( remSize!=0 ){
        size = remSize;
        remSize = 0;
      }

      vbeSetWriteBank(offset>>16);

      /* Handle scanline crossing bank boundary */
      if( (offset>>16)!=((offset+size)>>16) ){
        unsigned int newSize = (0x10000-(offset&0xffff));
        remSize = size-newSize;
        size = newSize;
      }

      /* First partial d-word */
      if( bufferOffset&0x03 ){

        /* First word */
        if( bufferOffset&0x01 ){
          _farnspokeb(vbeWriteSegment+(unsigned short)offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
          offset++;
          bufferOffset++;
          size--;
        }
        else{
          if( size==1 ){
            _farnspokeb(vbeWriteSegment+(unsigned short)offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
            continue;
          }
          _farnspokew(vbeWriteSegment+(unsigned short)offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
          offset += 2;
          bufferOffset += 2;
          size -= 2;
        }

        if( size==0 )
          continue;

        /* Second word */
        if( bufferOffset&0x02 ){

          if( size==1 ){
            _farnspokeb(vbeWriteSegment+(unsigned short)offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
            continue;
          }
          _farnspokew(vbeWriteSegment+(unsigned short)offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
          offset += 2;
          bufferOffset += 2;
          size -= 2;

        }

        if( size==0 )
          continue;

      }

      /* Full d-words */
      while( size>=4 ){

        _farnspokel(vbeWriteSegment+(unsigned short)offset, buffer->buffer[bufferOffset>>2]);
        offset += 4;
        bufferOffset += 4;
        size -= 4;

      }

      /* Last partial d-word */
      if( size>=2 ){
        _farnspokew(vbeWriteSegment+(unsigned short)offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
        offset += 2;
        bufferOffset += 2;
        size -= 2;
      }

      if( size!=0 ){
        _farnspokeb(vbeWriteSegment+(unsigned short)offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
        offset++;
        bufferOffset++;
      }

    } while( remSize!=0 );

  }

}

void vbeGetBufferLinear( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer )
{

  if( xSize<=0 )
    return;

  switch( vbeBytesPerPixel ){

  case 2:  /* Multiply by 2 */
    xSize <<= 1;
    xStart <<= 1;
    bufferXStart <<= 1;
    break;

  case 3:  /* Multiply by 3 */
    xSize += xSize<<1;
    xStart += xStart<<1;
    bufferXStart += bufferXStart<<1;
    break;

  case 4:  /* Multiply by 4 */
    xSize <<= 2;
    xStart <<= 2;
    bufferXStart <<= 2;
    break;

  }

  unsigned int yOffset = xStart+yStart*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned int offset;
  unsigned int bufferYOffset = bufferXStart+bufferYStart*(buffer->xSizeBytes);
  unsigned int bufferOffset;
  int size;
  int y;
  _farsetsel(vbeLinearSelector);

  for( y = ySize; y>0; y--, yOffset += vbeModeInfoBuffer.bytesPerScanLine, bufferYOffset += buffer->xSizeBytes ){

    size = xSize;
    offset = yOffset;
    bufferOffset = bufferYOffset;

    /* Speed-optimized placement for horizontal scan */

    /* First partial d-word */
    if( bufferOffset&0x03 ){

      /* First word */
      if( bufferOffset&0x01 ){
        ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(offset);
        offset++;
        bufferOffset++;
        size--;
      }
      else{
        if( size==1 ){
          ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(offset);
          continue;
        }
        ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(offset);
        offset += 2;
        bufferOffset += 2;
        size -= 2;
      }

      if( size==0 )
        continue;

      /* Second word */
      if( bufferOffset&0x02 ){

        if( size==1 ){
           ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(offset);
          continue;
        }
        ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(offset);
        offset += 2;
        bufferOffset += 2;
        size -= 2;

      }

      if( size==0 )
        continue;

    }

    /* Full d-words */
    while( size>=4 ){

      buffer->buffer[bufferOffset>>2] = _farnspeekl(offset);
      offset += 4;
      bufferOffset += 4;
      size -= 4;

    }

    /* Last partial d-word */
    if( size>=2 ){
      ((unsigned short*)(buffer->buffer))[bufferOffset>>1] = _farnspeekw(offset);
      offset += 2;
      bufferOffset += 2;
      size -= 2;
    }

    if( size==0 )
      continue;

    ((unsigned char*)(buffer->buffer))[bufferOffset] = _farnspeekb(offset);

  }

}

void vbePutBufferLinear( int xStart, int yStart, int xSize, int ySize, int bufferXStart, int bufferYStart, vbeVideoBuffer* buffer )
{

  if( xSize<=0 )
    return;

  switch( vbeBytesPerPixel ){

  case 2:  /* Multiply by 2 */
    xSize <<= 1;
    xStart <<= 1;
    bufferXStart <<= 1;
    break;

  case 3:  /* Multiply by 3 */
    xSize += xSize<<1;
    xStart += xStart<<1;
    bufferXStart += bufferXStart<<1;
    break;

  case 4:  /* Multiply by 4 */
    xSize <<= 2;
    xStart <<= 2;
    bufferXStart <<= 2;
    break;

  }

  unsigned int yOffset = xStart+yStart*vbeModeInfoBuffer.bytesPerScanLine+vbePageOffset;
  unsigned int offset;
  unsigned int bufferYOffset = bufferXStart+bufferYStart*(buffer->xSizeBytes);
  unsigned int bufferOffset;
  int size;
  int y;
  _farsetsel(vbeLinearSelector);

  for( y = ySize; y>0; y--, yOffset += vbeModeInfoBuffer.bytesPerScanLine, bufferYOffset += buffer->xSizeBytes ){

    size = xSize;
    offset = yOffset;
    bufferOffset = bufferYOffset;

    /* Speed-optimized placement for horizontal scan */

    /* First partial d-word */
    if( bufferOffset&0x03 ){

      /* First word */
      if( bufferOffset&0x01 ){
        _farnspokeb(offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
        offset++;
        bufferOffset++;
        size--;
      }
      else{
        if( size==1 ){
          _farnspokeb(offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
          continue;
        }
        _farnspokew(offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
        offset += 2;
        bufferOffset += 2;
        size -= 2;
      }

      if( size==0 )
        continue;

      /* Second word */
      if( bufferOffset&0x02 ){

        if( size==1 ){
           _farnspokeb(offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);
          continue;
        }
        _farnspokew(offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
        offset += 2;
        bufferOffset += 2;
        size -= 2;

      }

      if( size==0 )
        continue;

    }

    /* Full d-words */
    while( size>=4 ){

      _farnspokel(offset, buffer->buffer[bufferOffset>>2]);
      offset += 4;
      bufferOffset += 4;
      size -= 4;

    }

    /* Last partial d-word */
    if( size>=2 ){
      _farnspokew(offset, ((unsigned short*)(buffer->buffer))[bufferOffset>>1]);
      offset += 2;
      bufferOffset += 2;
      size -= 2;
    }

    if( size==0 )
      continue;

    _farnspokeb(offset, ((unsigned char*)(buffer->buffer))[bufferOffset]);

  }

}

void vbeSetWritePage( int page )
{

  vbePageOffset = page*vbeModeInfoBuffer.bytesPerScanLine*vbeModeInfoBuffer.yResolution+vbeScreenOffset;

}

void vbeFlipPage( int page )
{

  vbeReturnCode = 0;

  __dpmi_regs reg;

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0080;  /* Set display start */
  reg.x.cx = 0x0000;
  reg.x.dx = page*vbeModeInfoBuffer.yResolution;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

}

void vbeFlipPageDouble( int page )
{

  vbeReturnCode = 0;

  if( vbeInfoBuffer.vbeVersion<0x0200 ){
    vgaWaitVerticalRefresh();
    vbeFlipPage(page);
    return;
  }

  __dpmi_regs reg;

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0080;  /* Set display start during retrace */
  reg.x.cx = 0x0000;
  reg.x.dx = page*vbeModeInfoBuffer.yResolution;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

}

void vbeFlipPageTriple( int page )
{

  vbeReturnCode = 0;

// *** STUB
return;
  __dpmi_regs reg;

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0002;  /* Schedule display start */
  reg.x.cx = 0x0000;
//  reg.x.dx = page*vbeModeInfoBuffer.yResolution;
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

}

int vbeFlipStatus()
{

  vbeReturnCode = 0;

  __dpmi_regs reg;

  /* Call VBE function 07h */
  reg.x.ax = 0x4f07;
  reg.x.bx = 0x0004;  /* Get scheduled-flip status */
  __dpmi_int(0x10, &reg);
  vbeReturnCode = reg.x.ax;

  return reg.x.cx;

}

static void vgaPutPalette( int startIndex, int entries, unsigned long* palette )
{

  int k;
  unsigned long col;

  if( vbeBitsPerPrimary==8 ){

    /* 8-bits per primary */

    for( k = 0; k<entries; k++ ){

      col = palette[k+startIndex];
      outportb(0x3c8, k);  // VGA - write palette entry at "k"
      outportb(0x3c9, (unsigned char)col>>16);
      outportb(0x3c9, (unsigned char)col>>8);
      outportb(0x3c9, (unsigned char)col);

    }

  }
  else{

    /* 6-bits per primary */

    for( k = 0; k<entries; k++ ){

      col = palette[k+startIndex];

      /* Round bit 7 */
      col &= 0x00fcfcfc;  // col &= 0x00fefefe;
//      col += 0x00020202;

      /* col = min(255, col) */
//      unsigned long t = col;
//      t &= 0x01010100;
//      t >>= 7;
//      col -= t;

      col >>= 2;

      outportb(0x3c8, k);  // VGA - write palette entry at "k"
      outportb(0x3c9, (unsigned char)col>>16);
      outportb(0x3c9, (unsigned char)col>>8);
      outportb(0x3c9, (unsigned char)col);

    }

  }

}

void vbePutPalette( int startIndex, int entries, unsigned long* palette )
{

  vbeReturnCode = 0;

  entries = min(256-startIndex, entries);
  if( entries<=0 )
    return;

  unsigned long dosBuffer = __tb&0x000fffff;
  __dpmi_regs reg;

  if( vbeInfoBuffer.vbeVersion>=0x0200 ){

    _farsetsel(_dos_ds);
    int k;
    unsigned long col;

    if( vbeBitsPerPrimary==8 ){

      /* 8-bits per primary */

      for( k = 0; k<entries; k++ ){
        col = palette[k+startIndex];
        _farnspokel(dosBuffer+(k<<2), col);
      }

    }
    else{

      /* 6-bits per primary */

      for( k = 0; k<entries; k++ ){

        col = palette[k+startIndex];

        /* Round bit 7 */
        col &= 0x00fefefe;
        col += 0x00020202;

        /* col = min(255, col) */
        unsigned long t = col;
        t &= 0x01010100;
        t >>= 7;
        col -= t;

        col >>= 2;

        _farnspokel(dosBuffer+(k<<2), col);

      }

    }

    /* Call VBE function 09h */
    reg.x.ax = 0x4f09;
    reg.h.bl = 0x00;
    reg.x.cx = (unsigned short)entries;
    reg.x.dx = (unsigned short)startIndex;
    reg.x.di = dosBuffer&0x000f;
    reg.x.es = (dosBuffer>>4)&0xffff;
    __dpmi_int(0x10, &reg);
    vbeReturnCode = reg.x.ax;

  }

  /* Use VGA palette routine if VBE routine is not supported */
  if( vbeReturnCode!=0x004f ){
    vgaPutPalette(startIndex, entries, palette);
  }

}

void vbePutPaletteSynced( int startIndex, int entries, unsigned long* palette )
{

  vbeReturnCode = 0;

  entries = min(256-startIndex, entries);
  if( entries<=0 )
    return;


  unsigned long dosBuffer = __tb&0x000fffff;
  __dpmi_regs reg;

  if( vbeInfoBuffer.vbeVersion>=0x0200 ){

    _farsetsel(_dos_ds);
    int k;
    unsigned long col;

    if( vbeBitsPerPrimary==8 ){

      /* 8-bits per primary */
      for( k = 0; k<entries; k++ ){
        col = palette[k+startIndex];
        _farnspokel(dosBuffer+(k<<2), col);
      }

    }
    else{

      /* 6-bits per primary */

      for( k = 0; k<entries; k++ ){

        col = palette[k+startIndex];

        /* Round bit 7 */
        col &= 0x00fefefe;
        col += 0x00020202;

        /* col = min(255, col) */
        unsigned long t = col;
        t &= 0x01010100;
        t >>= 7;
        col -= t;

        col >>= 2;

        _farnspokel(dosBuffer+(k<<2), col);

      }

    }

    /* Call VBE function 09h */
    reg.x.ax = 0x4f09;
    reg.h.bl = 0x80;
    reg.x.cx = (unsigned short)entries;
    reg.x.dx = (unsigned short)startIndex;
    reg.x.di = dosBuffer&0x000f;
    reg.x.es = (dosBuffer>>4)&0xffff;
    __dpmi_int(0x10, &reg);
    vbeReturnCode = reg.x.ax;

  }

  /* Use VGA palette routine if VBE routine is not supported */
  if( vbeReturnCode!=0x004f ){
    vgaWaitVerticalRefresh();
    vgaPutPalette(startIndex, entries, palette);
  }

}

void vbeClearVideo( int pages )
{

  long long k = (((long long)vbeModeInfoBuffer.bytesPerScanLine*vbeModeInfoBuffer.yResolution*pages+3)&(~3))-4;

  /* Check linear mode bit */
  if( vbeMode&0x4000 ){

    /* Linear */
    _farsetsel(vbeLinearSelector);
    for( ; k>=0; k -= 4 )
      _farnspokel(k, 0ul);

  }
  else{

    /* Banked */
    _farsetsel(_dos_ds);
k = 0x3FDE000;
    for( ; k>=0; k -= 4 ){

      /* *** STUB *** - should do this once per bank */
      vbeSetWriteBank((unsigned long)k>>16);
      _farnspokel(vbeWriteSegment+(unsigned short)k, 0xfffffffful);

    }

  }

}

float vbeGetRefreshRate()
{

  int time = uclock();  /* *** Should make own timer later on */

  while( uclock()<time+UCLOCKS_PER_SEC/10 )
    ;

  float sample[25];

  int k;
  for( k = 0; k< 25; k++ ){

    int start, finish;
    vgaWaitVerticalRefresh();
    start = uclock();
    vgaWaitVerticalRefresh();
    finish = uclock();
    sample[k] = 1./((float)(finish-start)/(float)(UCLOCKS_PER_SEC));

  }

  /* *** Note this is not really how to get a median I think :\ */

  /* Bubble-sort */
  int l;
  for( k = 0; k<25; k++ )
    for( l = k; l>1; l-- ){
      if( sample[l-1]<sample[l] )
        break;
      float t = sample[l];
      sample[l] = sample[l-1];
      sample[l-1] = t;
    }

  return (sample[11]+sample[12])/2.;

}
