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


#include <stdio.h>
#include "supio.h"
#include "vbecore.h"

int main(int argc, char* argv[])
{

  int mode;

  if( argc==1 )
  {
    printf("Usage: SETMODE [mode]\n");
    return 1;
  }

  mode = cstrToInt(argv[1], 10);

  int err = vbeSetMode((unsigned short)mode);

  if( err )
    printf("Error %i [%xh] setting mode %xh\n", err, vbeReturnCode, mode);

  return 0;

}
