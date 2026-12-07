#include "pch.h"
#include "CBmpManager.h"
#include "Define.h"

using namespace std;

CBmpManager::~CBmpManager()		{ Release(); }

void CBmpManager::InserBmp(const TCHAR * pFilePath, const TCHAR * pImageKey)
{
	auto iter = find_if(m_mapBit.begin(), m_mapBit.end(), tagFinder(pImageKey));

	if (iter == m_mapBit.end())
	{
		CMyBmp* pBmp = new CMyBmp;

		pBmp->LoadBmp(pFilePath);

		m_mapBit.insert({pImageKey, pBmp});
	}
}

HDC CBmpManager::FindImage(const TCHAR * pImageKey)
{
	auto iter = find_if(m_mapBit.begin(), m_mapBit.end(), tagFinder(pImageKey));

	if (iter == m_mapBit.end())
	{
		return nullptr;
	}
	return iter->second->GetMemDC();
}

void CBmpManager::Release()
{
	for_each(m_mapBit.begin(), m_mapBit.end(), tagDeleteMap());
	m_mapBit.clear();
}
