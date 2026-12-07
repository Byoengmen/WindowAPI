#pragma once
#include "Define.h"
class CScene	abstract
{
protected:
	CScene() = default;

public:
	virtual ~CScene() = default;

	virtual		void	Initialize()	PURE;
	virtual		void	Update()		PURE;
	virtual		void	LateUpdate()	PURE;
	virtual		void	Render(HDC hDC)	PURE;
	virtual		void	Release()		PURE;

};

