#pragma once
#include "CObject.h"
class CMonster : public CObject
{
protected:
	enum class Monster_State{ IDLE, TRACE, ATTACK, HIT, DEATH, STATE_END };
	
	enum class Attack_Step { CASTING, ACT, FINISH, ATTACK_END };
protected:
	CMonster();
	virtual ~CMonster();

public:
	virtual		void	Initialize()	PURE;
	virtual		int		Update()		PURE;
	virtual		void	LateUpdate()	PURE;
	virtual		void	Render(HDC hDC) PURE;
	virtual		void	Release()		PURE;

protected:
	virtual		void	ChangeDir()		PURE;

public:
	CObject*	Get_Target()		{ return m_pTarget; }
	RECT*		GetAttackHitBox()	{ return &m_tAttackHitBox; }
	STAT		GetStatus()			{ return m_tStatus; }

	bool		IsAttack()			{ return (m_eAttack_State == Attack_Step::ACT ? true : false); }


	void		SetDamage(float fAttack);

protected:
	void		Hit();

	void		ChangeState(Monster_State eState);

	void		ShowAttackHitBox(HDC hDC, int iScrollX, int iScrollY);

	void		Render_HpBar(HDC hDC, int iScrollX, int iScrollY);


protected:
	STAT			m_tStatus;

	RECT			m_tAttackHitBox;

	float			m_fAngle;

	Direction		m_eDir;


	CObject*		m_pTarget;
	
	ULONGLONG		m_tHitTime;

	bool			m_bHit;

	bool			m_bShowHp_Bar;

	Monster_State	m_eState;

	Attack_Step		m_eAttack_State;

	ULONGLONG		m_tAttack_CoolTime;
};

