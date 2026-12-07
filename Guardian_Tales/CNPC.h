#pragma once
#include "CInteractable_Object.h"
class CNPC : public CInteractable_Object
{
	enum NPC_State { IDLE, WALK, RUN, DEATH };
	
public:
	CNPC();
	virtual ~CNPC();

public:
	void	Update_HitBox()				override;
	void	Initialize()				override;
	int		Update()					override;
	void	LateUpdate()				override;
	void	Render(HDC hDC)				override;
	void	Release()					override;
	void	Interact(Direction eDir)	override;

public:
	void	SetScript(SCRIPT_ID eID) { m_eScript = eID; }
	void	SetAfterTalkMove(float fX, float fY, bool bRun, bool bDisappear = false);
	void	MoveTo(float fX, float fY, bool bRun, SCRIPT_ID eArriveScript = SCRIPT_END);

private:
	void	SetState(NPC_State eState);
	void	Move();

private:
	NPC_State		m_eState;

	Room_ID			m_eNowRoom;

	SCRIPT_ID		m_eScript;		
	SCRIPT_ID		m_eArriveScript;	
	bool			m_bWait;		

	float			m_fTargetX;
	float			m_fTargetY;

	bool			m_bAfterMove;		
	float			m_fAfterX;
	float			m_fAfterY;

	bool			m_bAfterRun;

	bool			m_bAfterDisappear;
	bool			m_bDisappearOnArrive;
};

