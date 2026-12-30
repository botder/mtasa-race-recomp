/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CBinds.cpp
*  PURPOSE:     Key names and the commands bound to them
*
*****************************************************************************/

#include "StdInc.h"

template<> CBinds * CSingleton< CBinds >::m_pSingleton = NULL;

SBindableKey g_bkKeys [] =
{
    { "mouse1",  VK_LBUTTON,     0, NULL },
    { "mouse2",  VK_RBUTTON,     0, NULL },
    { "bkspc",   VK_BACK,        0, NULL },
    { "tab",     VK_TAB,         0, NULL },
    { "enter",   VK_RETURN,      0, NULL },
    { "space",   VK_SPACE,       0, NULL },
    { "pgup",    VK_PRIOR,       0, NULL },
    { "pgdn",    VK_NEXT,        0, NULL },
    { "end",     VK_END,         0, NULL },
    { "home",    VK_HOME,        0, NULL },
    { "arrow_l", VK_LEFT,        0, NULL },
    { "arrow_u", VK_UP,          0, NULL },
    { "arrow_r", VK_RIGHT,       0, NULL },
    { "arrow_d", VK_DOWN,        0, NULL },
    { "insert",  VK_INSERT,      0, NULL },
    { "delete",  VK_INSERT,      0, NULL },
    { "0",       '0',            0, NULL },
    { "1",       '1',            0, NULL },
    { "2",       '2',            0, NULL },
    { "3",       '3',            0, NULL },
    { "4",       '4',            0, NULL },
    { "5",       '5',            0, NULL },
    { "6",       '6',            0, NULL },
    { "7",       '7',            0, NULL },
    { "8",       '8',            0, NULL },
    { "9",       '9',            0, NULL },
    { "a",       'A',            0, NULL },
    { "b",       'B',            0, NULL },
    { "c",       'C',            0, NULL },
    { "d",       'D',            0, NULL },
    { "e",       'E',            0, NULL },
    { "f",       'F',            0, NULL },
    { "g",       'G',            0, NULL },
    { "h",       'H',            0, NULL },
    { "i",       'I',            0, NULL },
    { "j",       'J',            0, NULL },
    { "k",       'K',            0, NULL },
    { "l",       'L',            0, NULL },
    { "m",       'M',            0, NULL },
    { "n",       'N',            0, NULL },
    { "o",       'O',            0, NULL },
    { "p",       'P',            0, NULL },
    { "q",       'Q',            0, NULL },
    { "r",       'R',            0, NULL },
    { "s",       'S',            0, NULL },
    { "t",       'T',            0, NULL },
    { "u",       'U',            0, NULL },
    { "v",       'V',            0, NULL },
    { "w",       'W',            0, NULL },
    { "x",       'X',            0, NULL },
    { "y",       'Y',            0, NULL },
    { "z",       'Z',            0, NULL },
    { "num_0",   VK_NUMPAD0,     0, NULL },
    { "num_1",   VK_NUMPAD1,     0, NULL },
    { "num_2",   VK_NUMPAD2,     0, NULL },
    { "num_3",   VK_NUMPAD3,     0, NULL },
    { "num_4",   VK_NUMPAD4,     0, NULL },
    { "num_5",   VK_NUMPAD5,     0, NULL },
    { "num_6",   VK_NUMPAD6,     0, NULL },
    { "num_7",   VK_NUMPAD7,     0, NULL },
    { "num_8",   VK_NUMPAD8,     0, NULL },
    { "num_9",   VK_NUMPAD9,     0, NULL },
    { "num_mul", VK_MULTIPLY,    0, NULL },
    { "num_add", VK_ADD,         0, NULL },
    { "num_sep", VK_SEPARATOR,   0, NULL },
    { "num_sub", VK_SUBTRACT,    0, NULL },
    { "num_div", VK_DIVIDE,      0, NULL },
    { "F1",      VK_F1,          0, NULL },
    { "F2",      VK_F2,          0, NULL },
    { "F3",      VK_F3,          0, NULL },
    { "F4",      VK_F4,          0, NULL },
    { "F5",      VK_F5,          0, NULL },
    { "F6",      VK_F6,          0, NULL },
    { "F7",      VK_F7,          0, NULL },
    { "F8",      VK_F8,          0, NULL },
    { "F9",      VK_F9,          0, NULL },
    { "F10",     VK_F10,         0, NULL },
    { "F11",     VK_F11,         0, NULL },
    { "F12",     VK_F12,         0, NULL },
    { "lshift",  VK_LSHIFT,      0, NULL },
    { "rshift",  VK_RSHIFT,      0, NULL },
    { "lctrl",   VK_LCONTROL,    0, NULL },
    { "rctrl",   VK_RCONTROL,    0, NULL },
    { "", 0, 0, NULL }
};


CBinds::CBinds ( void )
{
}


CBinds::~CBinds ( void )
{
    Clear ();
}


void CBinds::Clear ( void )
{
    bool bFinished = false;
    for ( int i = 0; !bFinished; i++ )
    {
        if ( g_bkKeys [ i ].iBound )
        {
            delete [] g_bkKeys [ i ].szCommand;
            g_bkKeys [ i ].iBound = 0;
            g_bkKeys [ i ].szCommand = NULL;
        }

        // This skips every second key, as the original does
        if ( g_bkKeys [ ++i ].ulCode == 0 )
        {
            bFinished = true;
        }
    }
}
