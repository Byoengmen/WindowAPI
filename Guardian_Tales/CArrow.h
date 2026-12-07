#pragma once
#include "CObject.h"

class CArrow : public CObject
{
public:
    CArrow();
    virtual ~CArrow();

public:
    void    Initialize()    override;
    int     Update()        override;
    void    LateUpdate()    override;
    void    Render(HDC hDC) override;
    void    Release()       override;
    void    Update_HitBox() override;

public:
    void    Launch(float fDirX, float fDirY, float fDamage, bool bStrong);

private:
    bool    Hit_Target(Object_ID eID);

private:
    float       m_fDirX;
    float       m_fDirY;
    float       m_fSpeed;
    float       m_fDamage;
    float       m_fAngle;       
    bool        m_bStrong;
    ULONGLONG   m_tSpawnTime;

    const int   m_iCellSize = 96;   
    const int   m_iRenderSize = 72;  
    const float m_fTipOffset = 28.f; 
};