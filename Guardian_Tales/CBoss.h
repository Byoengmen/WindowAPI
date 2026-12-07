#pragma once
#include "CMonster.h"
class CBoss :
    public CMonster
{
private:
    enum class Pattern_Step { ATTACK, BOMB, RUSH, PATTERN_END };

public:
    CBoss();
    virtual ~CBoss();

public:
    void        Initialize()        override;
    int         Update()            override;
    void        LateUpdate()        override;
    void        Render(HDC hDC)     override;
    void        Release()           override;

public:
    void        ChangeDir()         override;

private:
    void        ChangeState_Boss(Monster_State eState);
    void        Pattern_Attack();
    void        Pattern_Rush();
    void        Pattern_Bomb();

public:
    bool        IsAttack_Boss()     { return (m_eAttack_State == Attack_Step::FINISH ? true : false); }

public:
    void        Update_HitBox()     override;

private:
    Pattern_Step        m_eCur_Pattern;
    Pattern_Step        m_eNext_Pattern;

    ULONGLONG		    m_tPattern_CoolTime;

    int                 m_iThrowCount;

    ULONGLONG           m_tTime;
    
};

