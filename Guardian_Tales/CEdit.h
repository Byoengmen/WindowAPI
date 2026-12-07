#pragma once
#include "CScene.h"
class CEdit : public CScene
{
	enum class Brush_Type { NONE, COLLISION, INTERACTION, BRUSH_END};
public:
	CEdit();
	virtual ~CEdit();

public:
	void		Initialize()		override;
	void		Update()			override;
	void		LateUpdate()		override;
	void		Render(HDC hDC)		override;
	void		Release()			override;

private:
	void		InputKey();
	void		ChangeScreen();

private:
	const	float	m_FNORMAL_SPEED = 5.f;
	const	float	m_FFAST_SPEED	= 10.f;

	float			m_fSpeed;

	Brush_Type		m_eBrush_State;

	const TCHAR*	m_pScreenKey;

	int				m_iNowRoom;
};

