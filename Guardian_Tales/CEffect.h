#pragma once
#include "CObject.h"
class CEffect : public CObject
{
public:
	CEffect();
	virtual ~CEffect();

public:
	void		Initialize() override;
	int			Update() override;
	void		LateUpdate() override;
	void		Render(HDC hDC) override;
	void		Release() override;
	void		Update_HitBox() override;

public:
	void		SetID(Effect_ID eID);
	void		SetDamage(int iDamage)	{ m_iDamage = iDamage; }
	void		SetDir(Direction eDir)  { m_eDir = eDir;}
	void		SetSpeed(float fSpdX, float fSpdY)		{ m_fMoveSpeed_X = fSpdX; m_fMoveSpeed_Y = fSpdY; }

public:
	Effect_ID	GetID()					{return m_eID;}

private:
	Effect_ID		m_eID;
	float			m_fMoveSpeed_X;
	float			m_fMoveSpeed_Y;

	ULONGLONG		m_tStartTime;
	ULONGLONG		m_tEndTime;

	int				m_iDamage;

	Direction		m_eDir;

	float			m_fStartScaleX;
	float			m_fStartScaleY;
	float			m_fRatio;
};

