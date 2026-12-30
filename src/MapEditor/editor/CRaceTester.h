#ifndef __CRaceTester_H
#define __CRaceTester_H

class CRaceTester
{
public:
    CRaceTester ( CClientManager* pManager, CEditorData* pData, CMenu* pMenu );
    ~CRaceTester ( void );

    bool CanRestart ( void );
    bool IsTesting ( void );
    void SetWeather ( unsigned char ucWeather );
    void Stop ( void );
    void Reset ( void );
    void DoPulse ( void );
    bool ProcessMessage ( UINT uMsg, WPARAM wParam, LPARAM lParam );
    bool Start ( const CVector& vecPosition, int iRotation, unsigned long ulVehicleID, bool bNearest );
    bool Start ( unsigned short usVehicleID );
    bool Restart ( void );
    const char* GetError ( void ) { return m_szError; }

private:
    CClientManager* m_pManager;
    CEditorData* m_pData;
    CMenu* m_pMenu;
    CTestCheckpoints* m_pCheckpoints;
    CTestObjects* m_pObjects;
    CTestPickups* m_pPickups;
    bool m_bTesting;
    char m_szError [ 64 ];
    int m_iUnknown5C;
    clock_t m_BrokenSince;
    CVector m_vecPosition;
    int m_iRotation;
    unsigned long m_ulVehicleID;
    bool m_bFromSpawnpoint;
    unsigned short m_usVehicleID;
    bool m_bStartingFromSpawnpoint;
    bool m_bNearest;
    bool m_bCanRestart;
    unsigned char m_ucWeather;
    unsigned char m_ucHour;
    unsigned char m_ucMinute;
};

#endif
