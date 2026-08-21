/*************************************************************************
 *                                                                       *
 *   Copyright (C) 2004 Shane Reilly                                     *
 *                                                                       *
 *   This file belongs to the Supplemental I/O Functions Library.        *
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


#ifndef _SUPIO_H
#define _SUPIO_H

#include <ctype.h>
#include <stdio.h>
#include <conio.h>
#include <time.h>
#include <pc.h>      /* For port functions */
#include <dpmi.h>    /* For DPMI functions */

#ifdef __cplusplus
extern "C" {
#endif

#define KEY_ESC 0x1b
#define KEY_RET 0x0d
#define KEY_TAB 0x09
#define KEY_BAK 0x08
#define KEY_INS 0x152
#define KEY_DEL 0x153
#define KEY_HOME 0x147
#define KEY_END 0x14f
#define KEY_PGUP 0x149
#define KEY_PGDN 0x151
#define KEY_UP 0x148
#define KEY_DN 0x150
#define KEY_LT 0x14b
#define KEY_RT 0x14d
#define KEY_F1 0x13b
#define KEY_F2 0x13c
#define KEY_F3 0x13d
#define KEY_F4 0x13e
#define KEY_F5 0x13f
#define KEY_F6 0x140
#define KEY_F7 0x141
#define KEY_F8 0x142
#define KEY_F9 0x143
#define KEY_F10 0x144
#define KEY_F11 0x185
#define KEY_F12 0x186

#define KEY_ALT_1 0x178
#define KEY_ALT_2 0x179
#define KEY_ALT_3 0x180
#define KEY_ALT_4 0x181
#define KEY_ALT_5 0x182
#define KEY_ALT_6 0x183
#define KEY_ALT_7 0x184
#define KEY_ALT_8 0x185
#define KEY_ALT_9 0x186
#define KEY_ALT_A 0x11e
#define KEY_ALT_B 0x130
#define KEY_ALT_C 0x12e
#define KEY_ALT_D 0x120
#define KEY_ALT_E 0x112
#define KEY_ALT_F 0x121
#define KEY_ALT_G 0x122
#define KEY_ALT_H 0x123
#define KEY_ALT_I 0x117
#define KEY_ALT_J 0x124
#define KEY_ALT_K 0x125
#define KEY_ALT_L 0x126
#define KEY_ALT_M 0x132
#define KEY_ALT_N 0x131
#define KEY_ALT_O 0x118
#define KEY_ALT_P 0x119
#define KEY_ALT_Q 0x110
#define KEY_ALT_R 0x113
#define KEY_ALT_S 0x11f
#define KEY_ALT_T 0x114
#define KEY_ALT_U 0x116
#define KEY_ALT_V 0x12f
#define KEY_ALT_W 0x111
#define KEY_ALT_X 0x12d
#define KEY_ALT_Y 0x115
#define KEY_ALT_Z 0x12c
#define KEY_ALT_ESC 0x101
#define KEY_ALT_RET 0x11c
#define KEY_ALT_TAB 0x1a5
#define KEY_ALT_BAK 0x10e
#define KEY_ALT_INS 0x1a2
#define KEY_ALT_DEL 0x1a3
#define KEY_ALT_HOME 0x197
#define KEY_ALT_END 0x19f
#define KEY_ALT_PGUP 0x199
#define KEY_ALT_PGDN 0x1a1
#define KEY_ALT_UP 0x198
#define KEY_ALT_DN 0x1a0
#define KEY_ALT_LT 0x19b
#define KEY_ALT_RT 0x19d
#define KEY_ALT_F1 0x168
#define KEY_ALT_F2 0x169
#define KEY_ALT_F3 0x16a
#define KEY_ALT_F4 0x16b
#define KEY_ALT_F5 0x16c
#define KEY_ALT_F6 0x16d
#define KEY_ALT_F7 0x16e
#define KEY_ALT_F8 0x16f
#define KEY_ALT_F9 0x170
#define KEY_ALT_F10 0x171
#define KEY_ALT_F11 0x18b
#define KEY_ALT_F12 0x18c

#define KEY_CTRL_A 0x01
#define KEY_CTRL_B 0x02
#define KEY_CTRL_C 0x03
#define KEY_CTRL_D 0x04
#define KEY_CTRL_E 0x05
#define KEY_CTRL_F 0x06
#define KEY_CTRL_G 0x07
#define KEY_CTRL_H 0x08
#define KEY_CTRL_I 0x09
#define KEY_CTRL_J 0x0a
#define KEY_CTRL_K 0x0b
#define KEY_CTRL_L 0x0c
#define KEY_CTRL_M 0x0d
#define KEY_CTRL_N 0x0e
#define KEY_CTRL_O 0x0f
#define KEY_CTRL_P 0x10
#define KEY_CTRL_Q 0x11
#define KEY_CTRL_R 0x12
#define KEY_CTRL_S 0x13
#define KEY_CTRL_T 0x14
#define KEY_CTRL_U 0x15
#define KEY_CTRL_V 0x16
#define KEY_CTRL_W 0x17
#define KEY_CTRL_X 0x18
#define KEY_CTRL_Y 0x19
#define KEY_CTRL_Z 0x1a
#define KEY_CTRL_TAB 0x194
#define KEY_CTRL_BAK 0x7f
#define KEY_CTRL_INS 0x192
#define KEY_CTRL_DEL 0x193
#define KEY_CTRL_HOME 0x177
#define KEY_CTRL_END 0x175
#define KEY_CTRL_PGUP 0x184
#define KEY_CTRL_PGDN 0x176
#define KEY_CTRL_UP 0x18d
#define KEY_CTRL_DN 0x191
#define KEY_CTRL_LT 0x173
#define KEY_CTRL_RT 0x174
#define KEY_CTRL_F1 0x15e
#define KEY_CTRL_F2 0x15f
#define KEY_CTRL_F3 0x160
#define KEY_CTRL_F4 0x161
#define KEY_CTRL_F5 0x162
#define KEY_CTRL_F6 0x163
#define KEY_CTRL_F7 0x164
#define KEY_CTRL_F8 0x165
#define KEY_CTRL_F9 0x166
#define KEY_CTRL_F10 0x167
#define KEY_CTRL_F11 0x189
#define KEY_CTRL_F12 0x18a

#define KEY_SHFT_TAB 0x10f
#define KEY_SHFT_F1 0x154
#define KEY_SHFT_F2 0x155
#define KEY_SHFT_F3 0x156
#define KEY_SHFT_F4 0x157
#define KEY_SHFT_F5 0x158
#define KEY_SHFT_F6 0x159
#define KEY_SHFT_F7 0x15a
#define KEY_SHFT_F8 0x15b
#define KEY_SHFT_F9 0x15c
#define KEY_SHFT_F10 0x15d
#define KEY_SHFT_F11 0x187
#define KEY_SHFT_F12 0x188

extern int supioInsertToggle;  /* Toggles insert mode for "getString" */

void clearKey();
  /* Clears key-buffer */

int keyPress();
  /* Returns 0 if no key is waiting in keyboard buffer */
  /* Otherwise returns 1 */

unsigned short getKey();
  /* Pops and returns character value form "stdin" */
  /* Bit 8 is set when the value represents an extended-keyboard character */

char* getString( char* s, int max );
  /* Returns string input with a maximum of "max" characters */
  /*   (including 1 byte for null termination character) */
  /* Any string stored in "s" before the call is displayed as the default */
  /* Uses text colors set by "setTextAttribute" */

int cstrToInt( const char *s, int base );
  /* Converts C-string to integer value, using numeric base, "base" */
  /* Base is set to hex if a leading "0x" is found, octal if a */
  /*   leading zero is found, binary if a leading "0b" is found, or */
  /*   other if a leading "0[XX]" is found where "XX" becomes the base */
  /* Valid values for "base" are 2 to 36 */
  /* Returns value */

char* intToCstr( int i,  int base, char* s );
  /* Converts integer value to C-string, using numeric base, "base" */
  /* Valid values for "base" are 2 to 36 */
  /* Returns pointer to char buffer containing string */
  /* The same buffer is used in subsequent calls to this and similar functions */

char* uintToCstr( unsigned int i, int base, char* s );
  /* Same as "intToCstr," but with unsigned value "i" for input */

void waitSec( float sec );
  /* Waits for "sec" seconds before returning from call */

void setTextAttribute( int fg, int bg );
  /* Sets color attributes for "conio.h" output routines */

int getDosFgColor();
  /* Returns default DOS text foreground color */

int getDosBgColor();
  /* Returns default DOS text background color */

void inverseText();
  /* Switches Foreground with background color */

void normalText();
  /* Returns text color to state before last call to "inverseText" */

void setTextBlinkState( int t );
  /* If set to 0, all 4 bits of background color are used in determining color index */
  /* If set to 1, high bit of background index turns character-blinking on or off */
  /* If set to -1, resets to status before any calls to this function were made */

int getTextBlinkState();
  /* Returns blink state */

#ifdef __cplusplus
}
#endif

#endif
