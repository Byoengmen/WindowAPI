#pragma once
#include "CUI.h"

class CItem;
class CPlayer;

class CInventory :
    public CUI
{
public:
    CInventory();
    virtual ~CInventory();

public:
    void    Initialize() override;
    void    Update() override;
    void    LateUpdate() override;
    void    Render(HDC hDC) override;
    void    Release() override;

private:
    std::vector<CItem*>         m_vecItem;

    CPlayer*                    m_pPlayer;

    bool                        m_bShowInven;
};

