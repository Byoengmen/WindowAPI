#pragma once
#include "Define.h"
class CObject	abstract
{
protected:
	CObject();

public:
	virtual ~CObject() = default;

public:
	virtual		void	Initialize()	PURE;
	virtual		int		Update()		PURE;
	virtual		void	LateUpdate()	PURE;
	virtual		void	Render(HDC hDC)	PURE;
	virtual		void	Release()		PURE;

public:
	INFO*			GetInfo()		{ return &m_tInfo; }
	RECT*			GetRect()		{ return &m_tRect; }
	RECT*			GetHitBox()		{ return &m_tHitBox; }
	bool			GetDead()		{ return m_bDead; }
	Render_ID		GetRenderID()	{ return m_eRenderID; }
	

public:
	void			SetInfo_PosX	(float fPosX)					{ m_tInfo.fPosX += fPosX; }
	void			SetInfo_PosY	(float fPosY)					{ m_tInfo.fPosY += fPosY; }
	void			SetInfo_Pos		(float fPosX, float fPosY)		{ m_tInfo.fPosX = fPosX; m_tInfo.fPosY = fPosY; }
	void			SetInfo_Scale	(float fScaleX, float fScaleY)	{ m_tInfo.fScaleX = fScaleX; m_tInfo.fScaleY = fScaleY; }
	void			SetFrameKey		(const TCHAR* pFrameKey)		{ m_pFrameKey = pFrameKey; }
	void			SetDead()		{ m_bDead = true; }

protected:
	void			Update_Rect();
	void			Move_Frame();
	void			Show_HitBox(HDC hDC, int iScrollX, int iScrollY);

public:
	virtual		void	Update_HitBox() PURE;

protected:
	bool			m_bMotionEnd;

protected:
	INFO			m_tInfo;
	RECT			m_tRect;
	RECT			m_tHitBox;

	const TCHAR*	m_pFrameKey;

	FRAME			m_tFrameInfo;
	
	Render_ID		m_eRenderID;

	bool			m_bDead;
};

