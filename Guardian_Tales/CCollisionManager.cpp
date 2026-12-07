#include "pch.h"
#include "CCollisionManager.h"
#include "CObjectManager.h"
#include "CRoomManager.h"
#include "CSoundManager.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CBoss.h"
#include "CBomb.h"
#include "CButton.h"
#include "CGate.h"
#include "CItem.h"

void CCollisionManager::CollisionTile(list<CObject*>& pObject, vector<CTile*>& pTile)
{
	bool bIsBlock(false);
	if (&pObject == &CObjectManager::GetInstance()->GetList()[OBJECT_BLOCK])
	{
		bIsBlock = true;
	}
	float	fWidth(0.f), fHeight(0.f);

	for (auto& Object : pObject)
	{
		if (bIsBlock)
		{
			if (!static_cast<CBlock*>(Object)->GetInter())
			{
				continue;
			}
		}
		for (auto& Tile : pTile)
		{
			if (Tile == nullptr || Tile->GetOption() != 1)
			{
				continue;
			}
			if (CheckRect(Object, Tile, &fWidth, &fHeight))
			{
				if (fWidth > fHeight)
				{
					if ((Object->GetHitBox()->bottom + Object->GetHitBox()->top) / 2 <
						(Tile->GetHitBox()->bottom + Tile->GetHitBox()->top) / 2)
					{
						Object->SetInfo_PosY(-fHeight);

					}
					else
					{
						Object->SetInfo_PosY(fHeight);
					}
				}
				else
				{
					if ((Object->GetHitBox()->right + Object->GetHitBox()->left) / 2 <
						(Tile->GetHitBox()->right + Tile->GetHitBox()->left) / 2)
					{
						Object->SetInfo_PosX(-fWidth);
					}
					else
					{
						Object->SetInfo_PosX(fWidth);
					}
				}
			}
			Object->Update_HitBox();
			Tile->Update_HitBox();
		}
	}
}

void CCollisionManager::InteractionTile(list<CObject*>& pObject, vector<CTile*>& pTile)
{
	if (&pObject != &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER])
	{
		return;
	}
	for (auto& Player : pObject)
	{
		for (auto& Tile : pTile)
		{
			if (Tile == nullptr || Tile->GetOption() != 2)
			{
				continue;
			}
			if (CheckRect(Player, Tile, NULL, NULL))
			{
				CRoomManager::GetInstance()->ChangeRoom();
				return;
			}
		}
	}
}

void CCollisionManager::CollisionHitBox(list<CObject*>& pObject_1, list<CObject*>& pObject_2)
{
	RECT	rc{};

	float	fWidth(0.f), fHeight(0.f);

	bool	bPLAYER_MONSTERandBOSS(false);
	bool	bMONSTER_PLAYER(false);
	bool	bBOSS_PLAYER(false);
	bool	bPLAYER_BOMB(false);
	bool	bPLAYER_BUTTON(false);
	bool	bBLOCK_BUTTON(false);
	bool	bPLAYER_GATE(false);
	bool	bPLAYER_ITEM(false);

	if		(&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER] &&
			(&pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_MONSTER] ||
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_BOSS]))
	{
		bPLAYER_MONSTERandBOSS = true;
	}
	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_MONSTER] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER])
	{
		bMONSTER_PLAYER = true;
	}
	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_BOSS] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER])
	{
		bBOSS_PLAYER = true;
	}
	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_BOMB])
	{
		bPLAYER_BOMB = true;
	}
	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_BUTTON])
	{
		bPLAYER_BUTTON = true;

	}

	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_BLOCK] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_BUTTON])
	{
		
		bBLOCK_BUTTON = true;
	}

	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_GATE])
	{
		bPLAYER_GATE = true;
	}

	else if (&pObject_1 == &CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER] &&
			 &pObject_2 == &CObjectManager::GetInstance()->GetList()[OBJECT_ITEM])
	{
		bPLAYER_ITEM = true;
	}


	for (auto& Dst : pObject_1)
	{
		for (auto& Src : pObject_2)
		{
			if (bPLAYER_MONSTERandBOSS)
			{
				if (IntersectRect(&rc, static_cast<CPlayer*>(Dst)->GetAttackHitBox(), Src->GetHitBox()))
				{
					if (static_cast<CPlayer*>(Dst)->IsAttack())
					{
						static_cast<CMonster*>(Src)->SetDamage(static_cast<CPlayer*>(Dst)->GetStatus().fAtk);
					}
					//Dst->SetDead();
				}
			}
			else if (bMONSTER_PLAYER)
			{
				if (IntersectRect(&rc, static_cast<CMonster*>(Dst)->GetAttackHitBox(), Src->GetHitBox()))
				{
					if (static_cast<CMonster*>(Dst)->IsAttack())
					{
						static_cast<CPlayer*>(Src)->SetDamage(static_cast<CMonster*>(Dst)->GetStatus().fAtk);
					}
				}
			}
			else if (bBOSS_PLAYER)
			{
				if (IntersectRect(&rc, static_cast<CMonster*>(Dst)->GetAttackHitBox(), Src->GetHitBox()))
				{
					if (static_cast<CBoss*>(Dst)->IsAttack_Boss())
					{
						static_cast<CPlayer*>(Src)->SetDamage(static_cast<CMonster*>(Dst)->GetStatus().fAtk);
					}
				}
			}

			else if (bPLAYER_BOMB)
			{
				if (static_cast<CBomb*>(Src)->IsExplosion())
				{
					if (IntersectRect(&rc, static_cast<CPlayer*>(Dst)->GetHitBox(), static_cast<CBomb*>(Src)->GetHitBox()))
					{
						static_cast<CPlayer*>(Dst)->SetDamage(static_cast<CBomb*>(Src)->GetDamage());
					}
				}
			}

			else if (bPLAYER_BUTTON)
			{
				if (IntersectRect(&rc, static_cast<CPlayer*>(Dst)->GetHitBox(), static_cast<CButton*>(Src)->GetHitBox()))
				{
					static_cast<CButton*>(Src)->SetPress(true);
				}

			}

			else if (bBLOCK_BUTTON)
			{
				if (IntersectRect(&rc, static_cast<CInteractable_Object*>(Dst)->GetHitBox(), static_cast<CButton*>(Src)->GetHitBox()))
				{
					static_cast<CButton*>(Src)->SetPress(true);
				}

			}

			else if (bPLAYER_GATE)
			{
				if (IntersectRect(&rc, static_cast<CInteractable_Object*>(Dst)->GetHitBox(), static_cast<CGate*>(Src)->GetHitBox()))
				{
					if (static_cast<CGate*>(Src)->GetState() != CGate::Gate_State::OPEN)
					{
						if (CheckRect(Dst, Src, &fWidth, &fHeight))
						{

							if (fWidth > fHeight)
							{
								if ((Dst->GetHitBox()->bottom + Dst->GetHitBox()->top) / 2 <
									(Src->GetHitBox()->bottom + Src->GetHitBox()->top) / 2)
								{
									Dst->SetInfo_PosY(-fHeight);

								}
								else
								{
									Dst->SetInfo_PosY(fHeight);
								}
							}
							else
							{
								if ((Dst->GetHitBox()->right + Dst->GetHitBox()->left) / 2 <
									(Src->GetHitBox()->right + Src->GetHitBox()->left) / 2)
								{
									Dst->SetInfo_PosX(-fWidth);
								}
								else
								{
									Dst->SetInfo_PosX(fWidth);
								}
							}
						}
					}
				}
				Dst->Update_HitBox();
				Src->Update_HitBox();
			}

			else if (bPLAYER_ITEM)
			{
				CPlayer* pPlayer = static_cast<CPlayer*>(Dst);
				CItem* pItem = static_cast<CItem*>(Src);

				if (pItem->GetDead())
				{
					continue;
				}

				if (!IntersectRect(&rc, pPlayer->GetHitBox(), pItem->GetHitBox()))
				{
					pItem->SetPickupLock(false);
					continue;
				}

				if (pItem->GetPickupLock())
				{
					continue;
				}

				Item_ID eID = pItem->GetID();

				if (eID == ITEM_BOW || eID == ITEM_SWORD)
				{
					if (!pPlayer->Equip_Weapon(eID))
					{
						continue;
					}
				}
				else
				{
					pPlayer->Add_Item(eID);
				}

				CSoundManager::GetInstance()->StopSound(SOUND_ITEM);
				if (eID == ITEM_STAR_PIECE || eID ==ITEM_DRILL)
				{
					CSoundManager::GetInstance()->PlaySound(L"Get_StarPiece.wav", SOUND_ITEM, 0.1f);
				}
				else
				{
					CSoundManager::GetInstance()->PlaySound(L"Get_PickUp_Item.wav", SOUND_ITEM, 0.1f);
				}

				pItem->SetDead();
				}
		

			else //
			{
				if (CheckRect(Dst, Src, &fWidth, &fHeight))
				{

					if (fWidth > fHeight)
					{
						if ((Dst->GetHitBox()->bottom + Dst->GetHitBox()->top) / 2 <
							(Src->GetHitBox()->bottom + Src->GetHitBox()->top) / 2)
						{
							Dst->SetInfo_PosY(-fHeight);

						}
						else
						{
							Dst->SetInfo_PosY(fHeight);
						}
					}
					else
					{
						if ((Dst->GetHitBox()->right + Dst->GetHitBox()->left) / 2 <
							(Src->GetHitBox()->right + Src->GetHitBox()->left) / 2)
						{
							Dst->SetInfo_PosX(-fWidth);
						}
						else
						{
							Dst->SetInfo_PosX(fWidth);
						}
					}
				}
				Dst->Update_HitBox();
				Src->Update_HitBox();
			}
		}
	}
}

void CCollisionManager::InteractionObject(list<CObject*>& pObject, list<CObject*>& pInter)
{
	if (pObject.empty())
	{
		return;
	}
	CPlayer* Object = static_cast<CPlayer*>(pObject.front());

	bool	bINTER_BLOCK(false);
	if (&pInter == &CObjectManager::GetInstance()->GetList()[OBJECT_BLOCK])
	{
		bINTER_BLOCK = true;
	}

	for (auto& Inter : pInter)
	{
		if (bINTER_BLOCK)
		{
			if (static_cast<CBlock*>(Inter)->GetState() == 1)
			{
				continue;
			}
		}
		if (CheckInteractedRect(Object, static_cast<CInteractable_Object*>(Inter)))
		{
			Object->SetAction(true, static_cast<CInteractable_Object*>(Inter)->GetAction(), static_cast<CInteractable_Object*>(Inter));
		}
	}
}



bool CCollisionManager::CollisionTargetPos(vector<CTile*>& pTile, RECT tTarget)
{
	for (auto& Tile : pTile)
	{
		if (Tile == nullptr || Tile->GetOption() != 1)
		{
			continue;
		}
		if (Tile->GetHitBox()->left		< tTarget.right &&
			Tile->GetHitBox()->right	> tTarget.left &&
			Tile->GetHitBox()->top		< tTarget.bottom &&
			Tile->GetHitBox()->bottom	> tTarget.top
			)
		{
			return true;
		}
	}
	return false;
}

void CCollisionManager::CollisionPush(list<CObject*>& pPlayer, list<CObject*>& pBoss)
{
	float fWidth(0.f), fHeight(0.f);

	for (auto& Dst : pPlayer)
	{
		for (auto& Src : pBoss)
		{
			if (static_cast<CMonster*>(Src)->GetStatus().fHP <= 0.f)
			{
				continue;
			}

			if (!CheckRect(Dst, Src, &fWidth, &fHeight))
			{
				continue;
			}

			if (fWidth > fHeight)
			{
				if ((Dst->GetHitBox()->bottom + Dst->GetHitBox()->top) / 2 <
					(Src->GetHitBox()->bottom + Src->GetHitBox()->top) / 2)
				{
					Dst->SetInfo_PosY(-fHeight);
				}
				else
				{
					Dst->SetInfo_PosY(fHeight);
				}
			}
			else
			{
				if ((Dst->GetHitBox()->right + Dst->GetHitBox()->left) / 2 <
					(Src->GetHitBox()->right + Src->GetHitBox()->left) / 2)
				{
					Dst->SetInfo_PosX(-fWidth);
				}
				else
				{
					Dst->SetInfo_PosX(fWidth);
				}
			}

			Dst->Update_HitBox();
		}
	}
}


bool CCollisionManager::CheckRect(CObject* pObject, CTile* pTile, float* pWidth, float* pHeight)
{
	RECT	rcObject	=	*(pObject->GetHitBox());
	RECT	rcTile		=	*(pTile->GetHitBox());

	if (rcObject.left	< rcTile.right &&
		rcObject.right  > rcTile.left &&
		rcObject.top	< rcTile.bottom &&
		rcObject.bottom > rcTile.top
		)
	{
		if (pWidth != nullptr && pHeight != nullptr)
		{
			*pWidth =  (float)((std::min)(rcObject.right, rcTile.right) - (std::max)(rcObject.left, rcTile.left));
			*pHeight = (float)((std::min)(rcObject.bottom, rcTile.bottom) - (std::max)(rcObject.top, rcTile.top));
		}
		return true;
	}

	return false;
}
bool CCollisionManager::CheckRect(CObject* pObject, CObject* pTile, float* pWidth, float* pHeight)
{
	RECT	rcObject = *(pObject->GetHitBox());
	RECT	rcTile	 = *(pTile->GetHitBox());

	if (rcObject.left	< rcTile.right &&
		rcObject.right  > rcTile.left &&
		rcObject.top	< rcTile.bottom &&
		rcObject.bottom > rcTile.top
		)
	{
		if (pWidth != nullptr && pHeight != nullptr)
		{
			*pWidth =  (float)((std::min)(rcObject.right, rcTile.right) - (std::max)(rcObject.left, rcTile.left));
			*pHeight = (float)((std::min)(rcObject.bottom, rcTile.bottom) - (std::max)(rcObject.top, rcTile.top));
		}
		return true;
	}

	return false;
}

bool CCollisionManager::CheckInteractedRect(CPlayer* pPlayer, CInteractable_Object* pInter)
{
	RECT	rcPlayer	=	*(pPlayer->GetInteractedRect());
	RECT	rcInter		=	*(pInter->GetHitBox());

	if (rcPlayer.left	< rcInter.right &&
		rcPlayer.right  > rcInter.left &&
		rcPlayer.top	< rcInter.bottom &&
		rcPlayer.bottom > rcInter.top
		)
	{
		return true;
	}
	return false;
}

