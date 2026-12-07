#pragma once
#include "CUI.h"
class CItem_Count : public CUI
{
public:
    CItem_Count();
    virtual ~CItem_Count();

public:
    void Initialize() override;
    void Update() override;
    void LateUpdate() override;
    void Render(HDC hDC) override;
    void Release() override;

private:
    void Draw_Count(HDC hDC, HDC hItems, Item_ID eID, int iX, int iY, int iCount);

private:
    HFONT   m_hFont;
};