#pragma once
#include "CInteractable_Object.h"
class CBlock : public CInteractable_Object
{
	enum State { Push_Block, Fix_Block };

public:
	CBlock();
	virtual ~CBlock();

public:
	void	Update_HitBox()		override;
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	void	Interact(Direction eDir)	override;

public:
	State	GetState()		{return m_eState;}

public:
	void	SetOption(int iOption);

private:
	State			m_eState;

	POINT			m_tTarget_Pos;

	POINT			m_tDir_Pos;
	
	float			m_fMoveSpeed;

	ULONGLONG		m_tEffectTime;
};

