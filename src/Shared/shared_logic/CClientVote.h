#ifndef __CClientVote_H
#define __CClientVote_H

class CClientVote
{
public:
    CClientVote ( void );

    void Clear ( void );
    void Stop ( void );
    void Start ( const char* szTitle, unsigned long ulTime );
    bool AddOption ( const char* szOption );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );
    bool HasVoted ( void );
    bool IsActive ( void ) { return m_bActive; }
    void SetAllowedToVote ( bool bAllowed ) { m_bAllowedToVote = bAllowed; }
    unsigned long GetVote ( void ) { return m_ulVote; }

    void DoPulse ( void );

private:
    void Vote ( unsigned long ulOption );
    unsigned int GetOptionsText ( char* szBuffer );

    unsigned long m_ulStartTime;
    unsigned long m_ulExpirationTime;
    bool m_bActive;
    bool m_bAllowedToVote;
    bool m_bVoted;
    bool m_bVotePending;
    unsigned long m_ulVote;
    char m_szTitle [ 129 ];
    char m_szFooter [ 129 ];
    char m_szOptionsText [ 512 ];
    unsigned int m_uiLines;
    char* m_szOptions [ 10 ];
};

#endif
