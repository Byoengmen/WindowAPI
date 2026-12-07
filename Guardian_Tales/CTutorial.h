#pragma once
#include "CRoom.h"
class CTutorial : public CRoom
{
public:
	CTutorial() = default;
	virtual ~CTutorial();

public:
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	void Enter() override;
	void Exit() override;
};

