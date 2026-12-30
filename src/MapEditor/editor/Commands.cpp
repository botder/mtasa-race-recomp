#include "StdInc.h"


void Command_DebugPools ( const char* szParameters )
{
    int iDebug = 0;
    if ( sscanf ( szParameters, "%d", &iDebug ) == 1 )
    {
        if ( iDebug == 0 )
        {
            g_pEditor->SetDebug ( false );
        }
        else if ( iDebug == 1 )
        {
            g_pEditor->SetDebug ( true );
        }
    }
    else
    {
        g_pCore->GetConsole ()->Printf ( "dbg_pools = %d", g_pEditor->IsDebug () );
    }
}
