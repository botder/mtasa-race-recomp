#ifndef __CClientVote_H
#define __CClientVote_H

class CClientVote
{
public:
    CClientVote ( void );

    void Clear ( void )
    {
        m_bActive = false;
        m_bUnknownA = false;
        m_bUnknownB = false;
        m_ulUnknown0 = 0;
        m_ulExpirationTime = 0;
    }

    void DoPulse ( void );

private:
    unsigned long m_ulUnknown0;
    unsigned long m_ulExpirationTime;
    bool m_bActive;
    bool m_bUnknown9;
    bool m_bUnknownA;
    bool m_bUnknownB;
    unsigned long m_ulUnknownC;
    char m_szTitle [ 129 ];
    char m_szFooter [ 129 ];
    char m_szOptions [ 512 ];
    unsigned int m_uiLines;
    unsigned long m_ulUnknown318 [ 10 ];
};

#endif
