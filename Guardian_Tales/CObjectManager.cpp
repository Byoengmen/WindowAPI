#include "pch.h"
#include "CObjectManager.h"
#include "CAbstractFactory.h"
#include "CTileManager.h"
#include "CCollisionManager.h"

#include "CPlayer.h"
#include "CGoblin.h"
CObjectManager::~CObjectManager()		{ Release(); }

void CObjectManager::Initialize()
{
	m_Object_list[OBJECT_PLAYER].push_back(CAbstractFactory<CPlayer>::Create_Object(512, SCREEN_MAX_Y / 2));
}

void CObjectManager::Update()
{
	for (int i = 0; i < OBJECT_END; ++i)
	{
		for (auto iter = m_Object_list[i].begin();
			iter != m_Object_list[i].end();)
		{
			int iResult = (*iter)->Update();

			if (iResult == DEAD)
			{
				Safe_Delete<CObject*>(*iter);
				iter = m_Object_list[i].erase(iter);
			}
			else
			{
				++iter;
			}
		}
	}
}

void CObjectManager::LateUpdate()
{
	for (int i = 0; i < OBJECT_END; ++i)
	{
		for (auto& pObject : m_Object_list[i])
		{
			pObject->LateUpdate();

			if (m_Object_list[i].empty())
			{
				break;
			}

			Render_ID eID = pObject->GetRenderID();
			m_Render_list[eID].push_back(pObject);
		}
	}

// TODO: 오브젝트간의 충돌처리는 여기서 진행.

	CCollisionManager::CollisionTile	(m_Object_list[OBJECT_BLOCK],	CTileManager::GetInstance()->GetTileVector());
	CCollisionManager::CollisionTile	(m_Object_list[OBJECT_PLAYER],	CTileManager::GetInstance()->GetTileVector());
	CCollisionManager::CollisionTile	(m_Object_list[OBJECT_MONSTER],	CTileManager::GetInstance()->GetTileVector());
	CCollisionManager::InteractionTile	(m_Object_list[OBJECT_PLAYER],	CTileManager::GetInstance()->GetTileVector());
	
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_MONSTER]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_MONSTER], m_Object_list[OBJECT_PLAYER]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_BOSS]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_BOSS],	m_Object_list[OBJECT_PLAYER]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_BOMB]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_BUTTON]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_BLOCK],	m_Object_list[OBJECT_BUTTON]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_GATE]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_BLOCK],	m_Object_list[OBJECT_GATE]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_ITEM]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_ROCK]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_ROCK]);
	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER],	m_Object_list[OBJECT_MONUMENT]);
	
	CCollisionManager::CollisionPush(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_BOSS]);

	CCollisionManager::CollisionHitBox	(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_BLOCK]);


	if (m_Object_list[OBJECT_PLAYER].empty())
	{
		return;
	}
	static_cast<CPlayer*>(m_Object_list[OBJECT_PLAYER].front())->SetAction(false, ACT_END, nullptr);
	CCollisionManager::InteractionObject(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_BLOCK]);
	CCollisionManager::InteractionObject(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_ROCK]);
	CCollisionManager::InteractionObject(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_MONUMENT]);
	CCollisionManager::InteractionObject(m_Object_list[OBJECT_PLAYER], m_Object_list[OBJECT_NPC]);

}

void CObjectManager::Render(HDC hDC)
{
	for (int i = 0; i < RENDER_END; ++i)
	{
		// Y소트 정렬
		m_Render_list[i].sort([](CObject* pDst, CObject* pSrc)->bool
		{
			return pDst->GetInfo()->fPosY < pSrc->GetInfo()->fPosY;
		});

		for (auto& pObject : m_Render_list[i])
		{
			pObject->Render(hDC);
		}

		m_Render_list[i].clear();
	}
}

void CObjectManager::Release()
{
	for (int i = 0; i < OBJECT_END; ++i)
	{
		std::for_each(m_Object_list[i].begin(), m_Object_list[i].end(), tagDelete());
		m_Object_list[i].clear();
	}


}

void CObjectManager::Add_Object(Object_ID eID, CObject * pObject)
{
	if (eID >= OBJECT_END || pObject == nullptr)
	{
		return;
	}
	m_Object_list[eID].push_back(pObject);
}

void CObjectManager::Delete_Object()
{
	for (int i = 0; i < OBJECT_END; ++i)
	{
		if (i == (int)OBJECT_PLAYER)
		{
			continue;
		}
		std::for_each(m_Object_list[i].begin(), m_Object_list[i].end(), tagDelete());
		m_Object_list[i].clear();
	}
}

void CObjectManager::Delete_Object(Object_ID eID)
{
	if (eID >= OBJECT_END)
	{
		return;
	}
	std::for_each(m_Object_list[eID].begin(), m_Object_list[eID].end(), tagDelete());
	m_Object_list[eID].clear();
}
