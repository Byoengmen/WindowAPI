#pragma once
#include "CObject.h"
class CItem : public CObject
{

public:
	CItem();
	virtual ~CItem();

public:
	void	Update_HitBox()		override;
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	Item_ID GetID()				{ return m_eID; }
	bool	GetPickupLock()		{ return m_bPickupLock; }

public:
	void	SetPickupLock(bool bLock)  { m_bPickupLock = bLock; }
	void	SetID(Item_ID eID) { m_eID = eID; }

private:
	Item_ID			m_eID;
	bool			m_bPickupLock;
};

