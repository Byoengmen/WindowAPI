#pragma once
#include "CRoom.h"
class CPuzzle_2 : public CRoom
{
public:
	CPuzzle_2();
	virtual ~CPuzzle_2();

public:
	void		Initialize()		override;
	int			Update()			override;
	void		LateUpdate()		override;
	void		Render(HDC hDC)		override;
	void		Release()			override;

public:
	void Enter() override;

	void Exit() override;

private:
	void	Update_Scene();

private:
	int		m_iScene;
};

