/*****************************************************************************
*
*  PROJECT:     MTA:SA Race reconstruction, MTA/core.dll
*  FILE:        CClientVariables.h
*  PURPOSE:     Client variables
*
*  Based on the released source of Multi Theft Auto v1.0
*
*****************************************************************************/

#ifndef __CCLIENTVARIABLES_H
#define __CCLIENTVARIABLES_H

#include "CLinkedList.h"
#include "CSingleton.h"

#define MAX_CVAR_VALUE_LENGTH   256
#define MAX_CVAR_NAME_LENGTH    32

typedef struct tagCVARENTRY
{
    char    szVariableName[MAX_CVAR_NAME_LENGTH];
    char    szVariableValue[MAX_CVAR_VALUE_LENGTH];
} CVARENTRY;

// Only the functions that are in the original. The archive also has functions that create, delete and find variables.
class CClientVariables : public CSingleton < CClientVariables >
{
public:
                        CClientVariables    ( );
                       ~CClientVariables    ( );

private:
    CLinkedList < CVARENTRY >  m_VariableList;
};

#endif
