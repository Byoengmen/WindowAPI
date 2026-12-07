#pragma once
#include "CInteractable_Object.h"
class CMoument : public CInteractable_Object
{
public:
    enum class Moument_State{ UP, DONE, STATE_END};
public:
    CMoument();
    virtual ~CMoument();

public:
    void        Update_HitBox()             override;
    void        Initialize()                override;
    int         Update()                    override;
    void        LateUpdate()                override;
    void        Render(HDC hDC)             override;
    void        Release()                   override;
    void        Interact(Direction eDir)    override;

public:
    bool        IsUse()       { return m_bUse; }

private:
    Moument_State       m_eState;

    bool                m_bUse;

    bool                m_bFX;
};

