#ifndef __CClientScreenshot_H
#define __CClientScreenshot_H

class CClientTextDisplayManager;

class CClientScreenshot
{
public:
    CClientScreenshot ( const char* szPath, bool bEcho, CClientTextDisplayManager* pDisplayManager );

    void Take ( void );
    void DoPulse ( void );

private:
    long m_lLastTime;
    bool m_bEcho;
    CClientTextDisplayManager* m_pDisplayManager;
    char m_szPath [ MAX_PATH ];
};

#endif
