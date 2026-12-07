#pragma once
#include "CObject.h"
class CInteractable_Object : public CObject
{
protected:
	CInteractable_Object();

public:
	virtual ~CInteractable_Object();
	virtual		void	Initialize()				PURE;
	virtual		int		Update()					PURE;
	virtual		void	LateUpdate()				PURE;
	virtual		void	Render(HDC hDC)				PURE;
	virtual		void	Release()					PURE;

public:
	virtual		void	Interact(Direction eDir)	PURE;

public:
	ActionType	GetAction()		{ return m_eAction; }
	bool		GetInter()		{ return m_bInter ;}

public:
	void		SetInter(bool bInter) { m_bInter = bInter; }


protected:
	ActionType		m_eAction;

	bool			m_bInter;

};

