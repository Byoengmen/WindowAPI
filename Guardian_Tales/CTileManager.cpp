#include "pch.h"
#include "CTileManager.h"
#include "CAbstractFactory.h"
#include "CTile.h"
#include "CScrollManager.h"
#include "CColl_Tile.h"
#include "CInteraction_Tile.h"

CTileManager::CTileManager() : m_eNowRoom(ROOM_TUTORIAL)
{
	for (int i = 0; i < ROOM_END; ++i)
	{
		m_vecTile[i].reserve(TILE_MAX_X * TILE_MAX_Y);
	}
}

CTileManager::~CTileManager()			{ Release(); }

void CTileManager::Initialize()
{
	Release();

	for (int i = 0; i < ROOM_END; ++i)
	{
		for (int j = 0; j < TILE_MAX_X * TILE_MAX_Y; ++j)
		{
			m_vecTile[i].push_back(nullptr);
		}
	}
}

void CTileManager::Update()
{
	for (auto& pTile : m_vecTile[m_eNowRoom])
	{
		if (pTile == nullptr)
		{
			continue;
		}
		pTile->Update();
	}
}

void CTileManager::LateUpdate()
{
	for (auto& pTile : m_vecTile[m_eNowRoom])
	{
		if (pTile == nullptr)
		{
			continue;
		}
		pTile->LateUpdate();
	}
}

void CTileManager::Render(HDC hDC)
{
	int iCullX = abs((int)CScrollManager::GetInstance()->GetScrollX() / TILE_SCALE_X);
	int iCullY = abs((int)CScrollManager::GetInstance()->GetScrollY() / TILE_SCALE_Y);

	int	iMaxX = iCullX + (WINCX / TILE_SCALE_X) + 2;
	int	iMaxY = iCullY + (WINCY / TILE_SCALE_Y) + 2;

	for (int i = iCullY; i < iMaxY; ++i)
	{
		for (int j = iCullX; j < iMaxX; ++j)
		{
			int iIndex = i * TILE_MAX_X + j;

			if ((0 > iIndex) || (m_vecTile[m_eNowRoom].size() <= (size_t)iIndex))
			{
				continue;
			}
			if (m_vecTile[m_eNowRoom][iIndex] == nullptr)
			{
				continue;
			}
			m_vecTile[m_eNowRoom][iIndex]->Render(hDC);
		}
	}
}

void CTileManager::Release()
{
	for (int i = 0; i < ROOM_END; ++i)
	{
		for_each(m_vecTile[i].begin(), m_vecTile[i].end(), tagDelete());
		m_vecTile[i].clear();
	}
}
void CTileManager::PickingTile(POINT ptMouse, int iOption)
{
	int		x = ptMouse.x / TILE_SCALE_X;
	int		y = ptMouse.y / TILE_SCALE_Y;

	float fPosX = float((TILE_SCALE_X >> 1) + (TILE_SCALE_X * x));
	float fPosY = float((TILE_SCALE_Y >> 1) + (TILE_SCALE_Y * y));

	int iIndex = y * TILE_MAX_X + x;


	if ((0 > iIndex) || (m_vecTile[m_eNowRoom].size() <= (size_t)iIndex))
	{
		return;
	}
	if (m_vecTile[m_eNowRoom][iIndex] == nullptr)
	{
		switch (iOption)
		{
		case 0:
			Safe_Delete<CTile*>(m_vecTile[m_eNowRoom][iIndex]);
			break;
		case 1:
			m_vecTile[m_eNowRoom][iIndex] = CAbstractFactory<CColl_Tile>::Create_Tile(fPosX, fPosY);
			m_vecTile[m_eNowRoom][iIndex]->SetOption(iOption);
			break;

		case 2:
			m_vecTile[m_eNowRoom][iIndex] = CAbstractFactory<CInteraction_Tile>::Create_Tile(fPosX, fPosY);
			m_vecTile[m_eNowRoom][iIndex]->SetOption(iOption);
			break;
		}
	}
	else
	{
		Safe_Delete<CTile*>(m_vecTile[m_eNowRoom][iIndex]);
		switch (iOption)
		{
		case 1:
			m_vecTile[m_eNowRoom][iIndex] = CAbstractFactory<CColl_Tile>::Create_Tile(fPosX, fPosY);
			m_vecTile[m_eNowRoom][iIndex]->SetOption(iOption);
			break;

		case 2:
			m_vecTile[m_eNowRoom][iIndex] = CAbstractFactory<CInteraction_Tile>::Create_Tile(fPosX, fPosY);
			m_vecTile[m_eNowRoom][iIndex]->SetOption(iOption);
			break;
		}
	}

}

void CTileManager::SaveTile()
{
	for (int i = 0; i < ROOM_END; ++i)
	{
		WCHAR szBuf[1024]{};

		wsprintf(szBuf, L"../Data/Tile_Room_%d", i);
		lstrcatW(szBuf, L".dat");

		HANDLE	hFile = CreateFile(
			szBuf,
			GENERIC_WRITE,
			NULL, NULL,
			CREATE_ALWAYS,
			FILE_ATTRIBUTE_NORMAL,
			NULL
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			continue;
		}

		DWORD	dwByte = 0;

		int		iOption(0);

		for (auto& pTile : m_vecTile[i])
		{
			if (pTile != nullptr)
			{
				iOption = static_cast<CTile*>(pTile)->GetOption();
				WriteFile(hFile, pTile->GetInfo(), sizeof(INFO), &dwByte, NULL);
				WriteFile(hFile, &iOption, sizeof(int), &dwByte, NULL);
			}
		}

		CloseHandle(hFile);
	}
	
}

void CTileManager::LoadTile()
{
	Initialize();

	for (int i = 0; i < ROOM_END; ++i)
	{
		WCHAR szBuf[1024]{};

		wsprintf(szBuf, L"../Data/Tile_Room_%d", i);
		lstrcatW(szBuf, L".dat");

		HANDLE	hFile = CreateFile(
			szBuf,
			GENERIC_READ,
			NULL,
			NULL,
			OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL,
			NULL
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			continue;
		}


		DWORD	dwByte = 0;

		INFO	tTile{};
		int		iOption(0);

		while (true)
		{
			ReadFile(hFile, &tTile, sizeof(INFO), &dwByte, NULL);
			ReadFile(hFile, &iOption, sizeof(int), &dwByte, NULL);

			if (dwByte == 0)
			{
				break;
			}

			int		x = tTile.fPosX / TILE_SCALE_X;
			int		y = tTile.fPosY / TILE_SCALE_Y;

			int iIndex = y * TILE_MAX_X + x;

			CTile* pTile = nullptr;
			switch (iOption)
			{
			case 1:
				pTile = CAbstractFactory<CColl_Tile>::Create_Tile(tTile.fPosX, tTile.fPosY);
				pTile->SetOption(iOption);
				break;
			case 2:
				pTile = CAbstractFactory<CInteraction_Tile>::Create_Tile(tTile.fPosX, tTile.fPosY);
				pTile->SetOption(iOption);
				break;
			}
			if (0 <= iIndex && iIndex < TILE_MAX_X * TILE_MAX_Y)
			{
				m_vecTile[i][iIndex] = pTile;
			}
		}
		CloseHandle(hFile);
	}
}
