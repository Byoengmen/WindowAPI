#pragma once
#include "CRoom.h"
class CBoss_Room : public CRoom
{
public:
	CBoss_Room();
	virtual ~CBoss_Room();

public:
	void	Initialize()	override;
	int		Update()		override;
	void	LateUpdate()	override;
	void	Render(HDC hDC) override;
	void	Release()		override;

public:
	void Enter() override;
	void Exit() override;

private:
	bool	m_bSpawn_Boss;
};

