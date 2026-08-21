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
**  Support for advanced image handling routines.
*/


#ifndef _GFXIMAGE_H
#define _GFXIMAGE_H


#include <stdlib.h>       /* For "strncomp" & "NULL" definition */
#include <fcntl.h>        /* For file opening */
#include <sys/stat.h>     /* For file mode definitions */
#include <unistd.h>       /* For file reading, writing, closing */
#include "vbeint.h"


#ifdef __cplusplus
extern "C" {
#endif


int loadVideoBuffer( char* fileName, vbeVideoBuffer* buffer );

  /* Loads image to "buffer" from file, "fileName" */
  /* Supported file formats are JPEG (lossy compression), PNG (lossless compression),
       and BMP (minimal compression) */
  /* "buffer" will be allocated by this function */
  /* The calling function is responsible for freeing memory used by "buffer"
       before and after function call */
  /* Returns 0 if successful */
  /* Returns 1 if an I/O error occurred */
  /* Returns 2 if file is not a supported format */
  /* Returns 3 if unable to allocate enough memory to load the file */

//int saveVideoBufferBmp( char* fileName, videoBuffer* buffer )

  /* Saves image to file, "fileName" from "buffer" in PNG format */
  /* Returns 0 if successful */
  /* Returns 1 if an I/O error occurred */

//int saveVideoBufferPng( char* fileName, videoBuffer* buffer )

  /* Saves image to file, "fileName" from "buffer" in PNG format */
  /* Returns 0 if successful */
  /* Returns 1 if an I/O error occurred */

//int saveVideoBufferJpeg( char* fileName, videoBuffer* buffer, int compressionLevel )

  /* Saves image to file, "fileName" from "buffer" in JPEG format */
  /* Returns 0 if successful */
  /* Returns 1 if an I/O error occurred */


#ifdef __cplusplus
}
#endif

#endif

