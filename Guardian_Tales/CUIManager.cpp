#include "pch.h"
#include "CUIManager.h"
#include "CUI.h"
#include "CMap.h"
#include "CAbstractFactory.h"
#include "CVirtual_Pad.h"
#include "CItem_Count.h"
#include "CMenu_Button.h"
#include "CHp_Bar.h"
#include "CProfile.h"
#include "CWave_UI.h"
#include "CDialog.h"
#include "CQuest_UI.h"

CUIManager::CUIManager()		{  }

CUIManager::~CUIManager()		{ Release(); }

void CUIManager::Initialize()
{
	for (int i = 0; i < UI_END; ++i)
	{
		if (m_vecUI[i].empty())
		{
			switch(i)
			{
			case UI_MAP:
				m_vecUI[i].push_back(CAbstractFactory<CMap>::Create_UI());
				break;

			case UI_VIRTUAL_PAD:
				m_vecUI[i].push_back(CAbstractFactory<CVirtual_Pad>::Create_UI());
				break;

			case UI_ITEM_COUNT:
				m_vecUI[i].push_back(CAbstractFactory<CItem_Count>::Create_UI());
				break;

			case UI_PLAYER_PROFILE:
				m_vecUI[i].push_back(CAbstractFactory<CProfile>::Create_UI());
				break;

			case UI_PLAYER_HP:
				m_vecUI[i].push_back(CAbstractFactory<CHp_Bar>::Create_UI(UI_PLAYER_HP));
				break;

			case UI_BOSS_HP:
				m_vecUI[i].push_back(CAbstractFactory<CHp_Bar>::Create_UI(UI_BOSS_HP));
				break;

			case UI_WAVE:
				m_vecUI[i].push_back(CAbstractFactory<CWave_UI>::Create_UI());
				break;

			case UI_DIALOG:
				m_vecUI[i].push_back(CAbstractFactory<CDialog>::Create_UI());
				break;

			case UI_QUEST:
				m_vecUI[i].push_back(CAbstractFactory<CQuest_UI>::Create_UI());
				break;
			}
		}
	}
}

void CUIManager::Update()
{
	for (int i = 0; i < UI_END; ++i)
	{
		for (auto& pUI : m_vecUI[i])
		{
			pUI->Update();
		}
	}
}

void CUIManager::LateUpdate()
{
	for (int i = 0; i < UI_END; ++i)
	{
		for (auto& pUI : m_vecUI[i])
		{
			pUI->LateUpdate();
		}
	}
}

void CUIManager::Render(HDC hDC)
{
	for (int i = 0; i < UI_END; ++i)
	{
		for (auto& pUI : m_vecUI[i])
		{
			pUI->Render(hDC);
		}
	}
}

void CUIManager::Release()
{
	for (int i = 0; i < UI_END; ++i)
	{
		std::for_each(m_vecUI[i].begin(), m_vecUI[i].end(), tagDelete());
		m_vecUI[i].clear();
	}
}

void CUIManager::Add_UI(UI_ID eID, CUI* pUI)
{
	if (eID >= UI_END || pUI == nullptr)
	{
		return;
	}
	m_vecUI[eID].push_back(pUI);
}

CUI* CUIManager::GetUI(UI_ID eID)
{
	if (!m_vecUI[eID].empty())
	{
		return m_vecUI[eID].front();
	}
	return nullptr;
}
