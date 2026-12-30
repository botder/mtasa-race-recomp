#ifndef __CClientTextDisplayEffect_H
#define __CClientTextDisplayEffect_H

class CClientTextDisplay;

class CClientTextDisplayEffect
{
    friend class CClientTextDisplay;

public:
    CClientTextDisplayEffect ( void );
    virtual ~CClientTextDisplayEffect ( void ) {}

    virtual void DoPulse ( void ) = 0;

protected:
    CClientTextDisplay* m_pTextDisplay;
    bool m_bDeleteMe;
    bool m_bNeverDelete;
};

class CClientTextDisplayFadeEffect : public CClientTextDisplayEffect
{
public:
    enum eFadeType
    {
        FADE_BOTH = 0,
        FADE_IN = 1,
        FADE_OUT = 2
    };

    CClientTextDisplayFadeEffect ( unsigned long ulFadeTime, unsigned int uiType );
    ~CClientTextDisplayFadeEffect ( void ) {}

    void DoPulse ( void );

private:
    unsigned long m_ulFadeTime;
    bool m_bFadeIn;
    bool m_bFadeOut;
    unsigned long m_ulStartTime;
};

#endif
