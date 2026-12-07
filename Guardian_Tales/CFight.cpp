#include "pch.h"
#include "CFight.h"
#include "CBmpManager.h"
#include "CScrollManager.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CGoblin.h"
#include "CCollisionManager.h"
#include "CTileManager.h"
#include "CGate.h"
#include "CSoundManager.h"
#include "CWave_UI.h"
#include "CUIManager.h"
#include "CMoument.h"
#include "CQuestManager.h"
#include "CNPC.h"
#include "CPlayer.h"

CFight::CFight() :	m_eState(Wave_State::STATE_END), m_iWaveCount(0), m_iSpawnCount(0),
					m_tSpawnTime(0), m_tWaveEndTime(0), m_bReward(false), m_bClear(false), m_bMonument(false),
					m_bBow(false), m_bBossScene(false)
{
	ZeroMemory(&m_tWaveInfo, sizeof(m_tWaveInfo));
}

CFight::~CFight()
{ Release(); }

void CFight::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/Scene/InGame/Fight.bmp", L"Fight");

	m_tSpawnTime = GetTickCount64();

	m_tWaveInfo[0].iMonster_Count	=	15;
	m_tWaveInfo[0].iSpawn_Count		=	5;
	m_tWaveInfo[0].dwSpawn_Term		=	1500;
	m_tWaveInfo[0].dwWave_Term		=	1500;
	
	m_tWaveInfo[1].iMonster_Count	=	30;
	m_tWaveInfo[1].iSpawn_Count		=	6;
	m_tWaveInfo[1].dwSpawn_Term		=	1200;
	m_tWaveInfo[1].dwWave_Term		=	1500;
	
	m_tWaveInfo[2].iMonster_Count	=	50;
	m_tWaveInfo[2].iSpawn_Count		=	6;
	m_tWaveInfo[2].dwSpawn_Term		=	4000;
	m_tWaveInfo[2].dwWave_Term		=	1500;


}

int CFight::Update()
{
	switch (m_eState)
	{
	case Wave_State::WAIT:
		if (m_tSpawnTime < GetTickCount64())
		{
			static_cast<CWave_UI*>(CUIManager::GetInstance()->GetUI(UI_WAVE))->Show(1);
			CSoundManager::GetInstance()->PlaySound(L"Wave_Siren.wav", SOUND_SIREN, 0.1f);
			m_eState = Wave_State::SPAWNING;
		}
		break;
	case Wave_State::SPAWNING:
		if (m_tSpawnTime + m_tWaveInfo[m_iWaveCount].dwSpawn_Term < GetTickCount64())
		{
			int iCount = m_tWaveInfo[m_iWaveCount].iSpawn_Count;
			iCount = (std::min)(iCount, m_tWaveInfo[m_iWaveCount].iMonster_Count - m_iSpawnCount);
			iCount = (std::min)(iCount, m_iMaxAlive - (int)CObjectManager::GetInstance()->GetList()[OBJECT_MONSTER].size());

			for (int i = 0; i < iCount; ++i)
			{
				float fPosX(0.f);
				float fPosY(0.f);
				for (int j = 0; j < 10; ++j)
				{
					float fRadian = rand() % 360 * PI / 180.f;
					float fDistance(300 + rand() % 201);
					if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
					{
						fPosX = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosX + (cosf(fRadian) * fDistance);
						fPosY = CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front()->GetInfo()->fPosY + (sinf(fRadian) * fDistance);

						fPosX = std::clamp(fPosX, 160.f, 1856.f);
						fPosY = std::clamp(fPosY, 288.f, 1728.f);

						RECT rc{};

						switch (m_iWaveCount)
						{
						case 0:
							rc.left		= (long)(fPosX - (256 / 10.f));
							rc.top		= (long)(fPosY - (256 / 5.f));
							rc.right	= (long)(fPosX + (256 / 10.f));
							rc.bottom	= (long)(fPosY + (256 / 10.f));
							break;

						case 1:
							rc.left		= (long)(fPosX - (256 / 10.f));
							rc.top		= (long)(fPosY - (256 / 5.f));
							rc.right	= (long)(fPosX + (256 / 10.f));
							rc.bottom	= (long)(fPosY + (256 / 10.f));
							break;

						case 2:
							rc.left		= (long)(fPosX - (256 / 10.f));
							rc.top		= (long)(fPosY - (256 / 5.f));
							rc.right	= (long)(fPosX + (256 / 10.f));
							rc.bottom	= (long)(fPosY + (256 / 10.f));
							break;
						}
						if (!CCollisionManager::CollisionTargetPos(CTileManager::GetInstance()->GetTileVector(), rc))
						{
							break;
						}
					}
				}
				CSoundManager::GetInstance()->StopSound(SOUND_MONSTER_EFFECT);
				CSoundManager::GetInstance()->PlaySound(L"Spawn.wav", SOUND_MONSTER_EFFECT, 0.1f);
				switch (m_iWaveCount)
				{
				case 0:
					CObjectManager::GetInstance()->Add_Object(OBJECT_MONSTER,
						CAbstractFactory<CGoblin>::Create_Object(fPosX, fPosY));

					break;

				case 1:
					CObjectManager::GetInstance()->Add_Object(OBJECT_MONSTER,
						CAbstractFactory<CGoblin>::Create_Object(fPosX, fPosY));

					break;

				case 2:
					CObjectManager::GetInstance()->Add_Object(OBJECT_MONSTER,
						CAbstractFactory<CGoblin>::Create_Object(fPosX, fPosY));

					break;
				}

				CObjectManager::GetInstance()->Add_Object(OBJECT_EFFECT, 
					CAbstractFactory<CEffect>::Create_FX(FX_SPAWN, fPosX, fPosY));

				++m_iSpawnCount;
				m_tSpawnTime = GetTickCount64();
			}
			if (m_iSpawnCount >= m_tWaveInfo[m_iWaveCount].iMonster_Count)
			{
				m_eState = Wave_State::FIGHTING;
			}
		}
		break;
	case Wave_State::FIGHTING:
		if (CObjectManager::GetInstance()->GetList()[OBJECT_MONSTER].empty())
		{
			m_eState = Wave_State::CLEAR;
			m_tWaveEndTime = GetTickCount64();
		}
		break;
	case Wave_State::CLEAR:
		if (m_iWaveCount + 1 == sizeof(m_tWaveInfo) / sizeof(WAVE))
		{
			m_bClear = true;
			Drop_Bow();
			if (!CObjectManager::GetInstance()->GetList()[OBJECT_GATE].empty())
			{
				static_cast<CGate*>(CObjectManager::GetInstance()->GetList()[OBJECT_GATE].front())->Open();
			}
			m_eState = Wave_State::STATE_END;
			if (!m_bReward)
			{
				CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
					CAbstractFactory<CItem>::Create_Item(960, 1024, ITEM_COSTUME));
				CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
					CAbstractFactory<CItem>::Create_Item(1088, 1024, ITEM_STAR_PIECE));
				m_bReward = true;
			}
		}
		else
		{
			if (m_tWaveEndTime + m_tWaveInfo[m_iWaveCount].dwWave_Term < GetTickCount64())
			{
				CObjectManager::GetInstance()->Add_Object(OBJECT_MONUMENT,
					CAbstractFactory<CMoument>::Create_Object(1024, 1024));
				Drop_Bow();
				m_bMonument = true;
				m_eState = Wave_State::WAIT_INTERACT;
				
			}

		}
		break;
	case Wave_State::WAIT_INTERACT:
		if (!CObjectManager::GetInstance()->GetList()[OBJECT_MONUMENT].empty())
		{
			if (static_cast<CMoument*>(CObjectManager::GetInstance()->GetList()[OBJECT_MONUMENT].front())->IsUse())
			{

				++m_iWaveCount;
				static_cast<CWave_UI*>(CUIManager::GetInstance()->GetUI(UI_WAVE))->Show(m_iWaveCount + 1);
				CSoundManager::GetInstance()->PlaySound(L"Wave_Siren.wav", SOUND_SIREN, 0.1f);
				m_eState = Wave_State::SPAWNING;
				m_iSpawnCount = 0;
				m_tSpawnTime = GetTickCount64();
				static_cast<CMoument*>(CObjectManager::GetInstance()->GetList()[OBJECT_MONUMENT].front())->SetDead();
			}
		}
		break;
	}
	
	if (m_bClear && !m_bBossScene)
	{
		Update_BossScene();
	}

	return 0;
}


void CFight::LateUpdate()
{}

void CFight::Render(HDC hDC)
{
	HDC		hTileDC = CBmpManager::GetInstance()->FindImage(L"Fight");
	int iScrollX = (int)CScrollManager::GetInstance()->GetScrollX();
	int iScrollY = (int)CScrollManager::GetInstance()->GetScrollY();

	BitBlt(hDC, iScrollX, iScrollY, SCREEN_MAX_X, SCREEN_MAX_Y, hTileDC, 0, 0, SRCCOPY);
}

void CFight::Release()
{}

void CFight::Enter()
{
	m_eState = Wave_State::WAIT;

	m_iWaveCount = 0;
	m_iSpawnCount = 0;

	m_bReward = false;
	m_bClear = false;

	m_tSpawnTime = GetTickCount64() + 2000;

	CObjectManager::GetInstance()->Add_Object(OBJECT_GATE,
		CAbstractFactory<CGate>::Create_Interactable_Object(1984, 992));

	m_bBow = false;
	m_bBossScene = false;



}

void CFight::Exit()
{}

void CFight::Drop_Bow()
{
	if (m_bBow || !CQuestManager::GetInstance()->IsComplete())
		return;

	CObjectManager::GetInstance()->Add_Object(OBJECT_ITEM,
		CAbstractFactory<CItem>::Create_Item(1024, 1024 + 100, ITEM_BOW));
	m_bBow = true;
}

void CFight::Update_BossScene()
{
	CObjectManager* pOM = CObjectManager::GetInstance();
	if (pOM->GetList()[OBJECT_PLAYER].empty())
		return;

	CPlayer* pPlayer = static_cast<CPlayer*>(pOM->GetList()[OBJECT_PLAYER].front());

	const float fGateX = 1984.f;
	const float fGateY = 992.f;

	float fDX = fGateX - pPlayer->GetInfo()->fPosX;
	float fDY = fGateY - pPlayer->GetInfo()->fPosY;
	if (sqrtf(fDX * fDX + fDY * fDY) > 500.f)
		return;

	const float fNPCX = 1800.f;		
	const float fNPCY = 992.f;

	CNPC* pNPC = static_cast<CNPC*>(CAbstractFactory<CNPC>::Create_Object(pPlayer->GetInfo()->fPosX - 800.f, fNPCY));
	pNPC->SetAfterTalkMove(fNPCX, fNPCY - 100.f, false);	
	pNPC->MoveTo(fNPCX, fNPCY, true, BOSS_DOOR);
	pOM->Add_Object(OBJECT_NPC, pNPC);

	pPlayer->SetKeyLock(true);
	m_bBossScene = true;
}