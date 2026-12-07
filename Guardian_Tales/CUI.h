#pragma once
#include "Define.h"
class CUI
{
protected:
	CUI();

public:
	virtual ~CUI() = default;

public:
	virtual		void		Initialize()	PURE;
	virtual		void		Update()		PURE;
	virtual		void		LateUpdate()	PURE;
	virtual		void		Render(HDC hDC)	PURE;
	virtual		void		Release()		PURE;

public:
	void		SetPos(float fPosX, float fPosY) { m_tInfo.fPosX = fPosX; m_tInfo.fPosY = fPosY; }

protected:
	void			Update_Rect();


protected:
	INFO		m_tInfo;
	RECT		m_tRect;
};

