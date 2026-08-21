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
**  VBEINFO.C
*/

#include <stdio.h>
#include <stdlib.h>
#include <pc.h>
#include "vbecore.h"
#include "supio.h"

void showModes( unsigned short* modePtr )
{

  int register k;
  vbeModeInfoBlock modeInfo;

  for( k = 0; modePtr[k]!=0xffff; k++ ){

    if( vbeGetModeInfo(&modeInfo, modePtr[k]) )
      continue;  // No return information for mode
    if( !(modeInfo.modeAttributes&0x01) )
      // Mode not supported under current configuration
      printf("0x%x*\t%ix%i    \t%ibpp\t\t", modePtr[k], modeInfo.xResolution, modeInfo.yResolution, modeInfo.bitsPerPixel);
    else
      printf("0x%x\t%ix%i    \t%ibpp\t\t", modePtr[k], modeInfo.xResolution, modeInfo.yResolution, modeInfo.bitsPerPixel);

  }

  printf("\n * Mode not supported\n");

}

int main( int argc, char *argv[] )
{

  vbeInfoBlock vbeInfo;

  if( vbeGetInfo(&vbeInfo) ){
    printf("VBE driver not available\n\n");
    return 1;
  }

  if( argc==1 ){

    // Show VBE Info
    printf("VBE %i.%i\n", (int)vbeInfo.vbeVersion/256, (int)vbeInfo.vbeVersion&255);
    printf("OEM Information: %s", vbeInfo.oemStringPtr);
    printf(" revision %i.%i\n", (int)vbeInfo.oemSoftwareRev/256, (int)vbeInfo.oemSoftwareRev&255);
    if( vbeInfo.vbeVersion>=0x200 ){
      printf("Vendor: %s\n", vbeInfo.oemVendorNamePtr);
      printf("Product Name: %s", vbeInfo.oemProductNamePtr);
      printf(" revision %s\n", vbeInfo.oemProductRevPtr);
    }
    printf("\nCapabilities:\n");
    if( vbeInfo.vbeVersion>=0x101 ){
      if( vbeInfo.totalMemory>=16 )
        printf("  %iMB video RAM\n", (int)vbeInfo.totalMemory/16);
      else
        printf("  %iK video RAM\n", (int)64*vbeInfo.totalMemory);
    }
    if( !(vbeInfo.capabilities&1) )
      printf("  DAC width is fixed at 6 bits per primary color\n");
    else
      printf("  DAC width can be set to 8 bits per primary color\n");
    if( !(vbeInfo.capabilities&2) )
      printf("  VGA-compatable\n");
    else
      printf("  Not VGA-compatable\n");
    if( !(vbeInfo.capabilities&4) )
      printf("  RAMDAC does not display \x22snow\x22 during pallette changes\n");
    else
      printf("  Palette changes should be made during retrace to avoid \x22snow\x22\n");
    if( !(vbeInfo.capabilities&8) )
      printf("  No hardware stereoscopic signaling support\n");
    else
      printf("  Hardware stereoscopic signaling supported\n");
    if( !(vbeInfo.capabilities&16) )
      printf("  Stereo signaling supported by external VESA stereo connector\n");
    else
      printf("  Stereo signaling supported by VESA EVC connector\n");

    printf("\n");
    showModes(vbeInfo.videoModePtr);

  }
  else{

    int mode;
    mode = cstrToInt(argv[1], 10);
    vbeModeInfoBlock modeInfo;
    vbeGetModeInfo(&modeInfo, mode);

    printf("Mode: 0x%x\n\n", mode);

    char* s = NULL;
    printf("modeAttributes:         0b%s\n", uintToCstr(modeInfo.modeAttributes+0x10000, 2, s)+1);
    printf("winAAttributes:         0b%s\n", uintToCstr(modeInfo.winAAttributes+0x100, 2, s)+1);
    printf("winBAttributes:         0b%s\n", uintToCstr(modeInfo.winBAttributes+0x100, 2, s)+1);
    printf("winGranularity:         %i\n", modeInfo.winGranularity);
    printf("winSize:                %i\n", modeInfo.winSize);
    printf("winASegment:            0x%x\n", modeInfo.winASegment);
    printf("winBSegment:            0x%x\n", modeInfo.winBSegment);
    printf("winFuncPtr:             0x%x\n", (unsigned int)modeInfo.winFuncPtr);
    printf("bytesPerScanLine:       %i\n", modeInfo.bytesPerScanLine);
    printf("xResolution:            %i\n", modeInfo.xResolution);
    printf("yResolution:            %i\n", modeInfo.yResolution);
    printf("xCharSize:              %i\n", modeInfo.xCharSize);
    printf("yCharSize:              %i\n", modeInfo.yCharSize);
    printf("numberOfPlanes:         %i\n", modeInfo.numberOfPlanes);
    printf("bitsPerPixel:           %i\n", modeInfo.bitsPerPixel);
    printf("numberOfBanks:          %i\n", modeInfo.numberOfBanks);
    printf("memoryModel:            %i\n", modeInfo.memoryModel);
    printf("bankSize:               %i\n", modeInfo.bankSize);
    printf("numberOfImagePages:     %i\n", modeInfo.numberOfImagePages);
    printf("reservedPageFunction:   %i\n", modeInfo.reservedPageFunction);
    printf("redMaskSize:            %i\n", modeInfo.redMaskSize);
    printf("\nPress any Key . . .");
    getKey();
    printf("\n");
    printf("redFieldPosition:       %i\n", modeInfo.redFieldPosition);
    printf("greenMaskSize:          %i\n", modeInfo.greenMaskSize);
    printf("greenFieldPosition:     %i\n", modeInfo.greenFieldPosition);
    printf("blueMaskSize:           %i\n", modeInfo.blueMaskSize);
    printf("blueFieldPosition:      %i\n", modeInfo.blueFieldPosition);
    printf("rsvdMaskSize:           %i\n", modeInfo.rsvdMaskSize);
    printf("rsvdFieldPosition:      %i\n", modeInfo.rsvdFieldPosition);
    printf("directColorModeInfo:    %i\n", modeInfo.directColorModeInfo);
    printf("physBasePtr:            0x%x\n", (unsigned int)modeInfo.physBasePtr);
    printf("omittedA:               0x%x\n", (unsigned int)modeInfo.omittedA);
    printf("omittedB:               %i\n", modeInfo.omittedB);
    printf("linBytesPerScanLine:    %i\n", modeInfo.linBytesPerScanLine);
    printf("bnkNumberOfImagePages:  %i\n", modeInfo.bnkNumberOfImagePages);
    printf("linNumberOfImagePages:  %i\n", modeInfo.linNumberOfImagePages);
    printf("linRedMaskSize:         %i\n", modeInfo.linRedMaskSize);
    printf("linRedFieldPosition:    %i\n", modeInfo.linRedFieldPosition);
    printf("linGreenMaskSize:       %i\n", modeInfo.linGreenMaskSize);
    printf("linGreenFieldPosition:  %i\n", modeInfo.linGreenFieldPosition);
    printf("linBlueMaskSize:        %i\n", modeInfo.linBlueMaskSize);
    printf("linBlueFieldPosition:   %i\n", modeInfo.linBlueFieldPosition);
    printf("linRsvdMaskSize:        %i\n", modeInfo.linRsvdMaskSize);
    printf("linRsvdFieldPosition:   %i\n", modeInfo.linRsvdFieldPosition);
    printf("maxPixelClock:          %u\n", (unsigned int)modeInfo.maxPixelClock);
    printf("\n");

  }

  printf("Press any Key . . .");
  getKey();
  printf("\n");

  return 0;

}
