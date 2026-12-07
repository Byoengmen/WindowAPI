#pragma once
#include "CScene.h"
class CClear :
    public CScene
{
public:
    CClear();
    virtual ~CClear();

public:
    void Initialize() override;
    void Update() override;
    void LateUpdate() override;
    void Render(HDC hDC) override;
    void Release() override;

private:
    HFONT       m_hFont;
    HFONT       m_hGradeFont;
    ULONGLONG   m_tStepTime;
    int         m_iStep;        
};

