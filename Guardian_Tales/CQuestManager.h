#pragma once
#include "CSingleton.h"

class CQuestManager : public CSingleton<CQuestManager>
{
	friend CSingleton<CQuestManager>;

private:
	CQuestManager() : m_bAccepted(false), m_bComplete(false), m_iKill(0), m_iGoal(45) {}
	~CQuestManager() = default;

public:
	void	Accept();

	void	AddKill();

	void	Reset();

	bool	IsAccepted() { return m_bAccepted; }
	bool	IsComplete() { return m_bComplete; }
	int		GetKill() { return m_iKill; }
	int		GetGoal() { return m_iGoal; }

private:
	bool	m_bAccepted;
	bool	m_bComplete;
	int		m_iKill;
	int		m_iGoal;		
};