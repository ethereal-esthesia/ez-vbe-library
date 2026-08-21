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

 
#include "supio.h"


int supioInsertToggle = 1;  /* Toggles insert mode for "getString" */
unsigned char supioAttribute;
int supioTextAttribute = 0x07;
int supioNormalTextAttribute = -1;
int supioOriginalAttribute = -1;
int supioOriginalBlinkState = -1;
char supioBuffer[34];

int keyPress()
{

  return kbhit();

}

void clearKey()
{

  while( kbhit() )
    getch();

}

unsigned short getKey()
{

  unsigned short key = (unsigned short) getch();
  if( !key )
    return getch()|0x100;
  return key;

}

char* getString( char* s, int max )
{

  int register k;

  struct text_info textMode;
  gettextinfo(&textMode);

  int key;
  int cursor = 0;
  int newCursor;
  max--;
  int size;

  /* Display inverse text */
  _setcursortype(_NOCURSOR);
  inverseText();
  for( size = 0; size<max; size++ )
    if( s[size]<' ' )
      break;
    else
      putch(s[size]);
  for( k = 0; k<size; k++ )
    putch('\b');

  key = getKey();
  normalText();

  /* If "key" is a character then erase default text */
  if( (key<0x100 && key>=0x20) || key==KEY_BAK || key==KEY_DEL ){

    for( k = 0; k<size; k++ )
      putch(' ');
    for( k = 0; k<size; k++ )
      putch('\b');
    size = 0;

  }
  else{

    /* Display normal text */
    for( size = 0; size<max; size++ )
      if( s[size]<' ' )
        break;
      else
        putch(s[size]);
    for( k = 0; k<size; k++ )
      putch('\b');

    /* Right arrow short-cut */
    if( key==KEY_RT )
      key = KEY_END;

  }

  for(;;){

    if( key<0x100 && key>=0x20 ){
      if( supioInsertToggle ){
        if( size<max ){
          putch((char)key);
          for( k = size; k>cursor; k-- )
            s[k] = s[k-1];
          s[cursor++] = (char)key;
          size++;
          for( k = cursor; k<size; k++ )
            putch(s[k]);
          for( k = cursor; k<size; k++ )
            putch('\b');
        }
      }
      else{
        if( cursor<max ){
          s[cursor++] = (char)key;
          putch((char)key);
          if( cursor>size )
            size++;
        }
      }
    }
    else if( key==KEY_RET ){
      for( ; cursor<size; cursor++ )
        putch(s[cursor]);
      putch('\n');
      putch('\r');
      _setcursortype(_NORMALCURSOR);
      break;
    }
    else switch( key )
    {

      case KEY_ESC:
        for( ; cursor<size; cursor++ )
          putch(' ');
        for( k = size; k; k-- )
          cputs("\b \b");
        s[0] = '\0';
        return s;

      case KEY_CTRL_X:
        for( ; cursor<size; cursor++ )
          putch(' ');
        for( k = size; k; k-- )
          cputs("\b \b");
        size = 0;
        cursor = 0;
        break;

      case KEY_BAK:
        if( cursor==0 )
          break;
        cputs("\b \b");
        cursor--;
        for( k = cursor+1; k<size; k++ ){
          s[k-1] = s[k];
          putch(s[k]);
        }
        putch(' ');
        for( k = cursor; k<size; k++ )
          putch('\b');
        size--;
        break;

      case KEY_DEL:
        if(cursor>=size)
          break;
        for( k = cursor+1; k<size; k++ ){
          s[k-1] = s[k];
          putch(s[k]);
        }
        putch(' ');
        for( k = cursor; k<size; k++ )
          putch('\b');
        size--;
        break;

      case KEY_LT:
        if(cursor==0)
          break;
        cursor--;
        putch('\b');
        break;

      case KEY_RT:
        if(cursor==size)
          break;
        putch(s[cursor++]);
        break;

      case KEY_INS:
        supioInsertToggle = !supioInsertToggle;
        break;

      case KEY_HOME:
        for( ; cursor>0; cursor-- )
          putch('\b');
        break;

      case KEY_END:
        for( ; cursor<size; cursor++ )
          putch(s[cursor]);
        break;

      case KEY_UP:
        newCursor = cursor-textMode.screenwidth;
        if( 0>newCursor )
          newCursor = 0;
        for( k = cursor; k>newCursor; k-- )
          putch('\b');
        cursor = newCursor;
        break;

      case KEY_DN:
        newCursor = cursor+textMode.screenwidth;
        if( size<newCursor )
          newCursor = size;
        for( k = cursor; k<newCursor; k++ )
          putch(s[k]);
        cursor = newCursor;
        break;

      case KEY_CTRL_E:
        for( k = cursor; k<size; k++ )
          putch(' ');
        for( k = cursor; k<size; k++ )
          putch('\b');
        size = cursor;
        break;

    }

    if( supioInsertToggle )
      _setcursortype(_NORMALCURSOR);
    else
      _setcursortype(_SOLIDCURSOR);
    key = getKey();
    _setcursortype(_NOCURSOR);

  }

  s[size] = '\0';
  return s;

}

int cstrToInt( const char *s, int base )
{

  int t;
  int val = 0;
  int start = 0;
  if( !s[0] )
    return 0;
  int k, end;

  /* Pass over leading spaces */
  while( s[start]==' ' )
    start++;

  int neg = (s[start]=='-') ? -1:1;
  if( neg==-1 || s[start]=='+' )
    start++;

  /* Determine if there is a base modifier */
  if( s[start]=='0' ){

    start++;

    switch( s[start] ){

    case 'x':
      start++;
      base = 16;
      break;

    case 'b':
      start++;
      base = 2;
      break;

    case '[':
      start++;
      base = cstrToInt(s+start, 10);
      if( base<2 || base>36 )
        return 0;
      while( (t = s[start])!=']' && t!='\0' )
        start++;
      if( s[start]=='\0' )
        return 0;
      start++;
      break;

    default:
      base = 8;

    }

  }

  /* Find invalid data index */
  end = start;
  while( ((t = toupper(s[end]))>='0' && t<='9' && t<='0'+base-1) || (t>='A' && t<=('A'+base-11)) )
    end++;
  if( end==start )
    return 0;

  int mult = 1;

  for( k = end-1; k>=start; k-- ){

    if( s[k]>='0' && s[k]<='9' )
      val += mult*(s[k]-'0');
    else
      val += mult*(tolower(s[k])-'a'+10);
    mult = mult*base;

  }

  val *= neg;

  return val;

}

char* intToCstr( int i, int base, char* s )
{

  int neg = 0;
  unsigned int absI = i;
  if( i<0 ){
    absI = -i;
    neg = 1;
  }

  uintToCstr(absI, base, s);

  if( neg ){

    int k;
    for( k = 0; s[k]; k++ )
     s[k+1] = s[k];
    s[k+1] = '\0';
    s[0] = '-';

  }

  return s;

}

char* uintToCstr( unsigned int i, int base, char* s )
{

  if( base<2 || base>36 ){

    base = 2;
    i = 0;

  }

  int register k;
  int mod;

  supioBuffer[34] = '\0';
  for( k = 33; ; k-- ){

    mod = i%base;
    if( mod<10 )
      supioBuffer[k] = '0'+mod;
    else
      supioBuffer[k] = 'a'+mod-10;
    if( (i /= base)==0 )
      break;

  }

  /* Copy buffer to "s" */
  char* t = supioBuffer+k;
  for( k = 0; t[k]; k++ )
    s[k] = t[k];
  s[k] = '\0';

  return s;

}

void waitSec( float sec )
{

  unsigned int tick = clock();
  tick = (unsigned int) ((float)(tick)+(float)(CLOCKS_PER_SEC)*sec);
  while( (unsigned int)clock()<tick )
    ;

}

static unsigned char getDosAttrib()
{

  if( supioOriginalAttribute==-1 ){

    int oldX = wherex();

    /* Find default values for "supioAttribute" */
    __dpmi_regs reg;

    /* Move cursor back to avoid scroll issues */
    reg.h.ah = 0x02;       /* Write char at cursor with character feed */
    reg.h.dl = '\b';       /* Display character */
    __dpmi_int(0x21, &reg);

    /* Put active display page number in bh for subsequent calls */
    reg.h.ah = 0x0f;
    __dpmi_int(0x10, &reg);

    /* Store character at cursor */
    reg.h.ah = 0x08;       /* Read char and attribute at cursor */
    __dpmi_int(0x10, &reg);
    unsigned char attr = reg.h.ah;  /* Attribute */
    char ch = reg.h.al;    /* Character */

    /* Call DOS character-write routine */
    reg.h.ah = 0x02;       /* Write char at cursor with character feed */
    reg.h.dl = ' ';        /* Display character */
    __dpmi_int(0x21, &reg);
    reg.h.dl = '\b';       /* Display character */
    __dpmi_int(0x21, &reg);

    /* Store resulting character attribute */
    reg.h.ah = 0x08;       /* Read char and attribute at cursor */
    __dpmi_int(0x10, &reg);
    unsigned char def = reg.h.ah;  /* Attribute */

    /* Rewrite original character */
    reg.h.ah = 0x09;       /* Write char and attribute at cursor */
    reg.h.al = ch;         /* Display character */
    reg.h.bl = attr;       /* Attribute */
    reg.x.cx = 0x01;       /* Number of times to repeat */
    __dpmi_int(0x10, &reg);

    supioOriginalAttribute = (int)def;
    /* Restore cursor */
    gotoxy(oldX, wherey());

  }

  return supioOriginalAttribute;

}

int getDosFgColor()
{
  return getDosAttrib()&0x0f;
}

int getDosBgColor()
{
  return getDosAttrib()>>4;
}

void setTextAttribute( int fg, int bg )
{
  supioTextAttribute = (bg<<4)|fg;
  textattr(supioTextAttribute);
}

void inverseText()
{

  if( supioNormalTextAttribute!=-1 )
    return;

  supioNormalTextAttribute = supioTextAttribute;

  int bg = (supioTextAttribute>>4);
  int fg = supioTextAttribute&0x0f;

  if( getTextBlinkState() ){
   fg |= bg&0x08;
   bg &= 0x07;
 }

  setTextAttribute(bg, fg);

}

void normalText()
{

  if( supioNormalTextAttribute==-1 )
    return;

  int bg = (supioNormalTextAttribute>>4);
  int fg = supioNormalTextAttribute&0x0f;

  setTextAttribute(fg, bg);
  supioNormalTextAttribute = -1;

}

int getTextBlinkState()
{

  inportb(0x3da);
  outportb(0x3c0, 0x30);
  return (0x08&inportb(0x3c1))!=0;

}

void setTextBlinkState( int t )
{

  if( t==-1 ){

    if( supioOriginalBlinkState==-1 )
       return;

    t = supioOriginalBlinkState;

  }
  else
    if( supioOriginalBlinkState==-1 )
      supioOriginalBlinkState = getTextBlinkState();

  if( !t ){
    intensevideo();
  }
  else{
    blinkvideo();
  }

  return;

}
