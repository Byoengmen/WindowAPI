#pragma once
#include "CRoom.h"
class CFight : public CRoom
{
	enum class Wave_State{ WAIT, SPAWNING, FIGHTING, CLEAR, WAIT_INTERACT, STATE_END };

public:
	CFight();
	virtual ~CFight();

public:
	void	Initialize()		override;
	int		Update()			override;
	void	LateUpdate()		override;
	void	Render(HDC hDC)		override;
	void	Release()			override;

public:
	void	Enter()			override;
	void	Exit()			override;
	
private:
	void			Drop_Bow();
	void			Update_BossScene();

private:
	Wave_State		m_eState;

	int				m_iWaveCount;

	int				m_iSpawnCount;

	ULONGLONG		m_tSpawnTime;

	ULONGLONG		m_tWaveEndTime;

	bool			m_bReward;

	bool			m_bClear;

	const int		m_iMaxAlive = 30;

	WAVE			m_tWaveInfo[3];

	bool			m_bMonument;

	bool			m_bBow;

	bool			m_bBossScene;
};

