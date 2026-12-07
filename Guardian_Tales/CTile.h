#pragma once
#include "Define.h"

class CTile
{
protected:
	CTile();

public:
	virtual	~CTile();

public:
	virtual		void		Initialize()	PURE;
	virtual		void		Update()		PURE;
	virtual		void		LateUpdate()	PURE;
	virtual		void		Render(HDC hDC)	PURE;
	virtual		void		Release()		PURE;

public:
	INFO*		GetInfo()				{ return &m_tInfo; }
	int			GetOption()				{ return m_iOption; }
	RECT*		GetRect()				{ return &m_tRect; }
	RECT*		GetHitBox()				{ return &m_tHitBox; }

public:
	void		SetOption(int iOption)	{ m_iOption = iOption;}
	void		SetInfo_Pos(float fPosX, float fPosY)			{ m_tInfo.fPosX = fPosX; m_tInfo.fPosY = fPosY; }
	void		SetInfo_Scale(float fScaleX, float fScaleY)		{ m_tInfo.fScaleX = fScaleX; m_tInfo.fScaleY = fScaleY; }
	

protected:
	void		Update_Rect();

public:
	void		Update_HitBox();

protected:
	INFO		m_tInfo;
	RECT		m_tRect;
	RECT		m_tHitBox;

	int			m_iOption;
};

