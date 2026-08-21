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


#include "gfximage.h"


#undef min
#undef max
#undef abs
#define min(x, y)  ((x)<(y) ? (x):(y))
#define max(x, y)  ((x)>(y) ? (x):(y))
#define abs(x)  ((x)>=0 ? (x):-(x))


struct bitmapFileHeader
{

  char            signature[2];
  unsigned long   fileSize;
  unsigned short  reserved1;
  unsigned short  reserved2;
  unsigned long   bufferOffset;

} __attribute__ ((packed));

struct bitmapInfoHeader
{

  unsigned long   infoSize;
  long            xSize;
  long            ySize;
  unsigned short  planes;
  unsigned short  bitsPerPixel;
  unsigned long   compression;
  unsigned long   imageSize;
  long            xPelsPerMeter;
  long            yPelsPerMeter;
  unsigned long   colorsUsed;
  unsigned long   colorsImportant;

} __attribute__ ((packed));

int loadVideoBuffer( char* fileName, struct vbeVideoBuffer* buffer )
{

  int fileId = open(fileName, O_RDONLY | O_BINARY);
  if( fileId<0 )
    return 1;

  /* Load file-header */
  struct bitmapFileHeader header;
  if( read(fileId, &header, sizeof(header))==-1 )
    return 1;
  /* Check for bitmap signature */
  if( header.signature[0]!='B' || header.signature[1]!='M' )
    return 1;

  int offset = header.bufferOffset-sizeof(header);

  /* Load info-header */
  struct bitmapInfoHeader infoHeader;
  int k;
  for( k = 0; k<sizeof(infoHeader); k++ )
    ((char*)&infoHeader)[k] = 0;
  if( read(fileId, &infoHeader, sizeof(infoHeader.infoSize))==-1 )
    return 1;
  int headerSize = infoHeader.infoSize<sizeof(infoHeader) ? infoHeader.infoSize:sizeof(infoHeader);
  if( read(fileId, &(infoHeader.xSize), headerSize-sizeof(infoHeader.infoSize))==-1 )
    return 1;

  offset -= infoHeader.infoSize;

  int bpp = infoHeader.bitsPerPixel;
  int pBytes = (bpp+7)>>3;

  if( (bpp!=1 && bpp!=4 && bpp!=8 && bpp!=16 && bpp!=24) ||
      infoHeader.compression>2 ||
      ( infoHeader.compression!=0 &&
        ( (bpp!=4 && infoHeader.compression==2) ||
          (bpp!=8 && infoHeader.compression==1) ) ) ||
      infoHeader.planes!=1 )
        return 2;

  int ppb = 1;
  unsigned long mask = 0xff;
  if( bpp<8 ){
    ppb = 8/bpp;
    mask >>= (8-ppb);
  }

  char* data;

  /* *** STUB *** Load remaining offset data for "infoHeader" */
  if( infoHeader.infoSize!=sizeof(infoHeader) ){

    data = (unsigned char*)malloc(infoHeader.infoSize-sizeof(infoHeader));
    if( read(fileId, data, offset)==-1 )
      return 1;
    free(data);
    offset -= infoHeader.infoSize-sizeof(infoHeader);

  }

  unsigned long pal[256];

  int totCol = (infoHeader.colorsUsed==0 && bpp<16) ? (1<<bpp):infoHeader.colorsUsed;
  if( totCol!=0 ){

    if( read(fileId, pal, totCol<<2)==-1 )
      return 1;
    offset -= totCol<<2;

  }

  /* *** STUB *** Load remaining offset data */
  if( offset>0 ){
    data = (unsigned char*)malloc(offset);
    if( read(fileId, data, offset)==-1 )
      return 1;
    free(data);
  }

  /* Load image data */
  int bufferSize;
  if( infoHeader.compression==0 )
    bufferSize = ((((infoHeader.xSize)*pBytes+ppb-1)/ppb+3)&(~3))*infoHeader.ySize;
  else
    bufferSize = infoHeader.imageSize;
  unsigned char* dataBuf = (unsigned char*)malloc(bufferSize);

  if( read(fileId, dataBuf, bufferSize)==-1 )
    return 1;
  close(fileId);

  /* Load image to buffer */
  vbeAllocateBuffer(infoHeader.xSize, infoHeader.ySize, 24, buffer);

  if( infoHeader.compression ){

    /* Run-length encoded */

    int k;
    int o;
    unsigned char b;

    int x = 0;
    int y = (int)infoHeader.ySize-1;

    for( o = 0; o<bufferSize-1 && y>=0; o++ ){

      b = dataBuf[o];

      if( b ){

        if( bpp==8 ){

          /* Repeat color */
          unsigned long c = pal[(dataBuf[++o]>>(8-bpp))];
          for( k = min(b, infoHeader.xSize); k; k-- )
            vbePutPixelBuffer24(x++, y, c, buffer);

        }
        else{  /* 4bpp */

          /* Repeat color */
          unsigned long c1 = pal[(dataBuf[++o]>>4)];
          unsigned long c2 = pal[(dataBuf[o])&0x0f];
          for( k = min(b, infoHeader.xSize); k; k-- ){
            putPixelDirect(x, y, c1);
            if( !(--k) )
              break;
            vbePutPixelBuffer24(x, y, c2, buffer);
          }

        }

      }
      else{

        b = dataBuf[++o];

        if( b>2 ){

          if( bpp==8 ){

            /* Plot bytes */
            for( k = min(b, infoHeader.xSize); k; k-- )
              vbePutPixelBuffer24(x++, y, pal[dataBuf[++o]], buffer);

          }
          else{  /* 4bpp */

            /* Plot bytes */
            for( k = min(b, infoHeader.xSize); k; k-- ){

              vbePutPixelBuffer24(x++, y, pal[dataBuf[++o]>>4], buffer);
              if( !(k--) )
                break;
              vbePutPixelBuffer24(x++, y, pal[dataBuf[o]&0x0f], buffer);

            }

          }

          /* Word-boundry padding */
          o |= 1;

        }
        else{

          switch( b ){

          case 0:  /* EOL */
            y--;
            x = 0;
            break;

          case 1:  /* EOF */
            o = bufferSize;
            break;

          case 2:  /* Delta x, y */
            x = min(x+dataBuf[++o], infoHeader.xSize-1);
            y -= dataBuf[++o];
            break;

          }

        }

      }

    }

  }
  else{

    /* Non-compressed bitmap */

    int o = 0;
    int so = 0;
    int x, y;

    unsigned long c;
    unsigned char b;

    for( y = infoHeader.ySize-1; y>=0; y-- ){

      b = dataBuf[o];

      for( x = 0; x<infoHeader.xSize; x++ )
      {

        if( bpp<=8 ){

          c = pal[(b>>(8-bpp))];
          vbePutPixelBuffer24(x, y, c, buffer);

        }
        else if( bpp==16 ){

          unsigned short word = ((unsigned short)dataBuf[o+1]<<8)|b;
          vbePutPixelBuffer24(x, y, _15ToRgb(word), buffer);

        }
        else if( bpp==24 ){

          c = (dataBuf[o+2]<<16)|(dataBuf[o+1]<<8)|b;
          vbePutPixelBuffer24(x, y, c, buffer);

        }

        so++;
        if( so==ppb ){
          so = 0;
          o += pBytes;
          b = dataBuf[o];
        }
        else
          b <<= bpp;

      }

      if( so )
        o++;

      /* Round off padding-bytes */
      o += 3;
      o &= ~3ul;

      so = 0;


    }

  }

  return 0;

}

