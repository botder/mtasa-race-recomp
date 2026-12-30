#ifndef __CMessageBox_H
#define __CMessageBox_H

union UMessageColor
{
    unsigned long ulColor;
    struct
    {
        unsigned char B, G, R, A;
    };
};

class CMessageBox
{
public:
    CMessageBox ( void );
    ~CMessageBox ( void );

    void Show ( const char* szText, unsigned long ulDuration, unsigned long ulBackColor, unsigned long ulTextColor, float fHeight );
    void ShowAgain ( void );

    void Draw ( void );

    bool IsVisible ( void );
    void SetVisible ( bool bVisible );

private:
    char* m_szText;
    unsigned long m_ulEnd;
    UMessageColor m_BackColor;
    UMessageColor m_TextColor;
    float m_fViewportWidth;
    float m_fViewportHeight;
    int m_iHeight;
    int m_iTop;
    int m_iBottom;
    int m_iFade;
};

#endif
