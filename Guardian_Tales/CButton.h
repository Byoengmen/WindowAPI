#pragma once
#include "CInteractable_Object.h"
class CButton :
    public CInteractable_Object
{
public:
    CButton();
    virtual ~CButton();

public:
    void Update_HitBox() override;
    void Initialize() override;
    int  Update() override;
    void LateUpdate() override;
    void Render(HDC hDC) override;
    void Release() override;
    void Interact(Direction eDir) override;

public:
    bool        GetPress()               { return m_bIsPress; }

public:
    void        SetPress(bool TnF)      { m_bIsPress = TnF; }

private:
    bool        m_bIsPress;

    
};

