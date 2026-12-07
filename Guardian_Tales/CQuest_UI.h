#pragma once
#include "CUI.h"
class CQuest_UI : public CUI
{
public:
    CQuest_UI();
    virtual ~CQuest_UI();

public:
    void Initialize() override;
    void Update() override;
    void LateUpdate() override;
    void Render(HDC hDC) override;
    void Release() override;

private:
    HFONT       m_hFont;
    ULONGLONG   m_tDoneTime;    
    const ULONGLONG m_tShowTime = 3000;  
};