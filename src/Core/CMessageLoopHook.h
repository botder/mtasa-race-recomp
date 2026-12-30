/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CMessageLoopHook.h
*  PURPOSE:     Hook of the window procedure
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CMESSAGELOOPHOOK_H
#define __CMESSAGELOOPHOOK_H

#include <windows.h>
#include "CSingleton.h"

class CMessageLoopHook : public CSingleton < CMessageLoopHook >
{
public:
                                CMessageLoopHook        ( );
                               ~CMessageLoopHook        ( );

    void                        ApplyHook               ( HWND hFocusWindow );
    void                        RemoveHook              ( );

    static  LRESULT CALLBACK    ProcessMessage          ( HWND hwnd,
                                                          UINT uMsg,
                                                          WPARAM wParam,
                                                          LPARAM lParam );

private:
    WNDPROC     m_HookedWindowProc;
    HWND        m_HookedWindowHandle;
};

#endif
