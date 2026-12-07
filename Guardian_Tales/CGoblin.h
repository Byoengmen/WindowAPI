#pragma once
#include "CMonster.h"
class CGoblin : public CMonster
{
public:
	CGoblin();
	virtual ~CGoblin();

public:
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	void	ChangeDir()			override;

public:
	void	Update_HitBox()		override;

private:
	ULONGLONG			m_tTime;
private:
};

