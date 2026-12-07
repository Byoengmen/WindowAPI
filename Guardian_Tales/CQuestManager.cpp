#include "pch.h"
#include "CQuestManager.h"

void CQuestManager::Accept()
{
	if (m_bAccepted)
		return;

	m_bAccepted = true;
	m_bComplete = false;
	m_iKill = 0;
}

void CQuestManager::AddKill()
{
	if (!m_bAccepted || m_bComplete)
		return;

	++m_iKill;
	if (m_iKill >= m_iGoal)
		m_bComplete = true;
}

void CQuestManager::Reset()
{
	m_bAccepted = false;
	m_bComplete = false;
	m_iKill = 0;
}
