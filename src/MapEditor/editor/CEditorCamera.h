#ifndef __CEditorCamera_H
#define __CEditorCamera_H

class CEditorCamera
{
public:
    CEditorCamera ( CClientManager* pManager );
    ~CEditorCamera ( void );

    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );

    void SetLocked ( bool bLocked );
    void SetEnabled ( bool bEnabled );

    CEditorElement* GetPlacing ( void );
    void SetPlacing ( CEditorElement* pElement );

    CEditorElement* GetSelected ( void );
    void SetSelected ( CEditorElement* pElement );

    CVector* GetTarget ( void );

    void DoPulse ( void );
    void Render ( void );

private:
    void Move ( void );
    void UpdateTarget ( void );

    CClientManager* m_pManager;
    bool m_bEnabled;
    CEditorElement* m_pPlacing;
    int m_iUnknown0C;
    int m_iCenterX;
    int m_iCenterY;
    CVector m_vecPosition;
    CVector m_vecLookAt;
    bool m_bForward;
    bool m_bLeft;
    bool m_bBackward;
    bool m_bRight;
    bool m_bUp;
    bool m_bDown;
    bool m_bFast;
    bool m_bTabReleased;
    int m_iMouseX;
    int m_iMouseY;
    bool m_bLocked;
    CEditorElement* m_pSelected;
    CVector m_vecTarget;
    bool m_bShowTarget;
};

#endif
