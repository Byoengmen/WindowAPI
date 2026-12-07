#pragma once
#include "CObject.h"
class CBomb : public CObject
{
public:
	CBomb();
	virtual ~CBomb();
	
public:
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;
	void	Update_HitBox()		override;

public:
	bool	IsExplosion()		{ return m_bExplosion; }
	float	GetDamage()		{ return m_fDamage; }

private:
	bool		m_bExplosion;
		
	ULONGLONG	m_tSpawnTime;

	ULONGLONG	m_tExplosionTime;

	float		m_fRadius;

	float		m_fDamage;

	float		m_fOffsetY;
};

