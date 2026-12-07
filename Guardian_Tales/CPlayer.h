#pragma once
#include "CObject.h"

class CInteractable_Object;
class CItem;

class CPlayer : public CObject
{
public:
	enum class Player_State			{ IDLE, WALK, RUN, ATTACK, HIT, DEATH, BOW_DRAW, BOW_HOLD, BOW_SHOOT, STATE_END };
	enum class AttackState			{ ATTACK_1, ATTACK_2, ATTACK_3, ATTACK_END };
	enum class Costume				{ BASIC, CAT };
	enum class Weapon				{ SWORD, BOW };

public:
	CPlayer();
	virtual ~CPlayer();

public:
	void	Initialize()	override;
	int		Update()		override;
	void	LateUpdate()	override;
	void	Render(HDC hDC) override;
	void	Release()		override;

public:
	void	Update_HitBox() override;

public:
	bool	IsAttack()		{ return (m_eCurState == Player_State::ATTACK ? true : false); }

private:
	void	InputKey();
	void	Offset();
	void	MotionChange();
	
	void	Attack();
	void	Hit();

	void	ShowAttackHitBox(HDC hDC, int iScrollX, int iScrollY);
	void	ShowInteractedRect(HDC hDC, int iScrollX, int iScrollY);

	void    Bow_Attack();
	void    Fire_Arrow();
	bool    Aim();
	void    Update_FrameKey();

public:
	RECT*	GetAttackHitBox()			{ return &m_tAttackHitBox; }
	RECT*	GetInteractedRect()			{ return &m_tInteractedRect; }
	STAT	GetStatus()					{ return m_tStatus; }
	int		GetItemCount(Item_ID eID)	{ if (eID >= ITEM_END) { return 0; } return m_iItem[eID];}
	bool	GetKeyLock()				{ return m_bKeyLock; }
	Weapon	GetWeapon()					{ return m_eWeapon; }

public:
	void		SetDamage(float fAttack);
	void		SetAction(bool bAction, int iAction, CInteractable_Object* pTarget);
	void		SetKeyLock(bool bKeylock) { m_bKeyLock = bKeylock; m_eCurState = Player_State::IDLE; }

public:
	void		Add_Item(Item_ID eID);
	bool		Has_Item(Item_ID eID);
	
public:
	bool		Equip_Weapon(Item_ID eID);
	void		Recovery()	{ m_tStatus.fHP = m_tStatus.fMaxHP; }

private:
	bool					m_bCombo;

private:
	const	float			m_FWALKSPEED	= 4.f;
	const	float			m_FRUNSPEED		= 8.f;
	STAT					m_tStatus;
	Direction				m_eDir;
	Player_State					m_ePreState;
	Player_State					m_eCurState;
	Costume					m_eCostume;

	AttackState				m_eCurAttackState;

	RECT					m_tAttackHitBox;

	RECT					m_tInteractedRect;

	ActionType				m_eAction;
	
	bool					m_bAction;

	CInteractable_Object*	m_pTarget_Interactable_Object;

	bool					m_bHit;

	ULONGLONG				m_tHitTime;

	int						m_iItem[ITEM_END];

	bool					m_bShowInventory; 

	bool					m_bKeyLock;

	Weapon					m_eWeapon;
	ULONGLONG           m_tChargeStart;
	const ULONGLONG     m_tChargeTime = 800;
	float               m_fAimDX;
	float               m_fAimDY;
};

