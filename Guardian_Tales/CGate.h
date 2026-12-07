#pragma once
#include "CInteractable_Object.h"
class CGate : public CInteractable_Object
{
public:
	enum class Gate_State { CLOSING, CLOSE, OPENING, OPEN };
public:
	CGate();
	virtual ~CGate();

public:
	void	Update_HitBox()				override;
	void	Initialize()				override;
	int		Update()					override;
	void	LateUpdate()				override;
	void	Render(HDC hDC)				override;
	void	Release()					override;
	void	Interact(Direction eDir)	override;

public:
	void	Open();
	void	Close();

public:
	Gate_State		GetState()		{return m_eState;}

private:
	Gate_State		m_eState;
};

