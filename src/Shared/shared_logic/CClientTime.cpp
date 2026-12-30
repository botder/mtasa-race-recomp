#include "StdInc.h"

bool CClientTime::m_bUseHighResolution;
LONGLONG CClientTime::m_llTicksPerMillisecond;

unsigned long CClientTime::GetTime ( void )
{
    if ( m_bUseHighResolution )
    {
        LARGE_INTEGER lCount;
        QueryPerformanceCounter ( &lCount );
        return static_cast < unsigned long > ( lCount.QuadPart / m_llTicksPerMillisecond );
    }

    return timeGetTime ();
}


bool CClientTime::InitializeTime ( void )
{
    LARGE_INTEGER lFrequency;
    if ( QueryPerformanceFrequency ( &lFrequency ) )
    {
        m_llTicksPerMillisecond = lFrequency.QuadPart / 1000;
        m_bUseHighResolution = true;
    }
    else
    {
        m_bUseHighResolution = false;
    }

    return true;
}
