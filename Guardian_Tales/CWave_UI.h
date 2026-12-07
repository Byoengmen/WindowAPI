#pragma once
#include "CUI.h"
class CWave_UI : public CUI
{
public:
    CWave_UI();
    virtual ~CWave_UI();

public:
    void        Initialize()       override;
    void        Update()           override;
    void        LateUpdate()       override;
    void        Render(HDC hDC)    override;
    void        Release()          override;

public:
    void        Show(int iWave);

private:
    const TCHAR*    m_pFrameKey;

    int             m_iWaveCount;

    ULONGLONG       m_tTime;
};

