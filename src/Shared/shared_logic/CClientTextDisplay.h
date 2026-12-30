#ifndef __CClientTextDisplay_H
#define __CClientTextDisplay_H

class CClientTextDisplayManager;

class CClientTextDisplay
{
public:
    CClientTextDisplay ( CClientTextDisplayManager* pManager, bool b3D );
    ~CClientTextDisplay ( void );

    void SetColorAlpha ( unsigned char ucAlpha );

    const char* GetCaption ( void ) { return m_szCaption; }
    void SetCaption ( const char* szCaption );

    unsigned long GetExpiration ( void ) { return m_ulExpirationTime; }
    bool HasExpired ( void ) { return m_ulExpirationTime != 0 && CClientTime::GetTime () > m_ulExpirationTime; }
    void SetExpiration ( unsigned long ulExpirationTime ) { m_ulExpirationTime = ulExpirationTime; }
    void SetPosition ( const CVector& vecPosition ) { m_vecPosition = vecPosition; }
    void SetVisible ( bool bVisible ) { m_bVisible = bVisible; }
    void SetScale ( float fScale ) { m_fScale = fScale; }
    void SetColor ( unsigned long ulColor ) { m_ulColor = ulColor; }
    void SetFormat ( unsigned long ulFormat ) { m_ulFormat = ulFormat; }

    void RemoveEffects ( void );
    void Render ( bool bPulseEffects );
    void ApplyEffect ( CClientTextDisplayEffect* pEffect );

private:
    CClientTextDisplayManager* m_pManager;
    bool m_b3D;
    char* m_szCaption;
    unsigned long m_ulExpirationTime;
    bool m_bVisible;
    CVector m_vecPosition;
    float m_fScale;
    unsigned long m_ulColor;
    unsigned long m_ulFormat;
    list < CClientTextDisplayEffect* > m_Effects;
};

#endif
