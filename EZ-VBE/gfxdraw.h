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
**  Support for advanced draw functions for use with GRAPHICS.H
*/

#ifndef _GFXDRAW_H
#define _GFXDRAW_H

#include "vbeint.h"

#ifdef __cplusplus
extern "C" {
#endif


unsigned char hlsToIndex( unsigned char hue, unsigned char lum, unsigned char sat );
unsigned char hsbToIndex( unsigned char hue, unsigned char sat, unsigned char bri );
unsigned long hlsToColor( unsigned char hue, unsigned char lum, unsigned char sat );
unsigned long hsbToColor( unsigned char hue, unsigned char sat, unsigned char bri );

void indexToHls( unsigned char index, unsigned char* hue, unsigned char* lum, unsigned char* sat );
void indexToHsb( unsigned char index, unsigned char* hue, unsigned char* sat, unsigned char* bri );
//void colorToHls( unsigned long, unsigned char* hue, unsigned char* lum, unsigned char* sat );
//void colorToHsb( unsigned long, unsigned char* hue, unsigned char* sat, unsigned char* bri );

//void box( int xStart, int yStart, int xEnd, int yEnd, unsigned char color );

void putLineIndexed( int xStart, int yStart, int xEnd, int yEnd, unsigned char index );
void putLineDirect( int xStart, int yStart, int xEnd, int yEnd, unsigned long color );

//void putSpline
//void fillColor

#ifdef __cplusplus
}
#endif

#endif
