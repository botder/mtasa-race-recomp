#ifndef __CClientTime_H
#define __CClientTime_H

class CClientTime
{
public:
    static bool InitializeTime ( void );
    static unsigned long GetTime ( void );

private:
    static bool m_bUseHighResolution;
    static LONGLONG m_llTicksPerMillisecond;
};

#endif
