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


#include <iostream>
#include <cmath>
#include "graphics.h"

using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HIEGHT = 600;
const int BG_COLOR = 0;

class bug{
public:
    int
        color,
        dir,
        repro,
        xPos,
        yPos;

    bug(){
        xPos = SCREEN_WIDTH/2;
        yPos = SCREEN_HIEGHT/2;
        color = 15;
        dir = 0;
    }
    void exec();
    // Animates bug and places on display buffer
} nanite;

int main()
{
    unsigned short initMode = getMode();

    if(setMode(SCREEN_WIDTH, SCREEN_HIEGHT))
    {
        cout << "Error initiating " << SCREEN_WIDTH << " * " << SCREEN_HIEGHT << " graphics mode" << endl;
        return 1;
    }

    clearFrame(BG_COLOR);

    for(; !kbhit();)
    {
        nanite.exec();
        sendFrame();
    }
    if(!getch()) getch();

    setMode(initMode);

    return 0;
}

void bug::exec()
{
    dir = (++dir)%4;
    int oldXPos = xPos;
    int oldYPos = yPos;

    // Move first
    switch(dir)
    {
         case 0: // Right
             if(xPos==0)
                 xPos = SCREEN_WIDTH;
             xPos++;
             break;
         case 1: // Down
             yPos++;
                 yPos %= SCREEN_HIEGHT;
             break;
         case 2: // Left
             xPos--;
                 xPos %= SCREEN_WIDTH;
             break;
         case 3: // Up
             if(yPos==0)
                 yPos = SCREEN_HIEGHT;
             yPos--;
             break;
    }

    // See if new spot is occupied
    if(getPixel(xPos, yPos) != BG_COLOR){
        xPos = oldXPos;
        yPos = oldYPos;
    }

    // draw Nanite
    putPixel(xPos, yPos, int(sqrt(double((xPos-SCREEN_WIDTH/2)*(xPos-SCREEN_WIDTH/2)+(yPos-SCREEN_HIEGHT/2)*(yPos-SCREEN_HIEGHT/2))))%216+32);
}
