/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CBinds.h
*  PURPOSE:     Key names and the commands bound to them
*
*****************************************************************************/

#ifndef __CBINDS_H
#define __CBINDS_H

#include "CSingleton.h"

struct SBindableKey
{
    char                szKey [ 8 ];
    unsigned long       ulCode;
    int                 iBound;
    char*               szCommand;
};

class CBinds : public CSingleton < CBinds >
{
public:
                        CBinds              ( void );
                        ~CBinds             ( void );

    void                Clear               ( void );
};

#endif
