#include "pch.h"
#include "CDialog.h"
#include "CKeyManager.h"
#include "CObjectManager.h"
#include "CPlayer.h"
#include "CBmpManager.h"
#include "CSoundManager.h"

CDialog::CDialog() :	m_bActive(false), m_eID(SCRIPT_END), m_iNowScriptNum(0),
						m_iCharCount(0), m_tLastTime(0), m_hFont(nullptr), m_hNameFont(nullptr)
{}

CDialog::~CDialog()
{  Release(); }

void CDialog::Initialize()
{
	m_tInfo.fPosX = WINCX / 2.f;
	m_tInfo.fPosY = WINCY - 100;
	m_tInfo.fScaleX = 800;
	m_tInfo.fScaleY = 160.f;

	AddFontResourceEx(L"../Resource/Font/NeoDunggeunmoPro-Regular.ttf", FR_PRIVATE, NULL);
	m_hFont = CreateFont(
		32,0,0,0,
		FW_NORMAL
		,0,0,0,
		HANGEUL_CHARSET,
		OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE,
		L"Neo둥근모 Pro"
	);
	m_hNameFont = CreateFont(
		16, 0, 0, 0, FW_NORMAL, 0, 0, 0,
		HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
		L"Neo둥근모 Pro");

	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Dialog.bmp", L"Dialog");
}

void CDialog::Update()
{
	__super::Update_Rect();
	if (!m_bActive || m_iNowScriptNum >= (int)m_vecLines.size())
	{
		return;
	}

	int iFull = lstrlen(m_vecLines[m_iNowScriptNum].pText);

	ULONGLONG tNow = GetTickCount64();

	if (m_iCharCount < iFull && tNow - m_tLastTime >= CHAR_TERM)
	{
		++m_iCharCount;
		m_tLastTime = tNow;
	}

	if (CKeyManager::GetInstance()->KeyDown(VK_SPACE))
	{
		if (m_iCharCount < iFull)
		{
			m_iCharCount = iFull;
		}
		else
		{
			++m_iNowScriptNum;
			m_iCharCount = 0;
			m_tLastTime = tNow;

			if (m_iNowScriptNum >= (int)m_vecLines.size())
			{
				Close();
			}
			else
			{
				CSoundManager::GetInstance()->StopSound(SOUND_UI);
				CSoundManager::GetInstance()->PlaySound(L"UI_Transition.wav", SOUND_UI, 0.1f);
			}
		}
	}
}

void CDialog::LateUpdate()
{}

void CDialog::Render(HDC hDC)
{
	if (!m_bActive || m_iNowScriptNum >= (int)m_vecLines.size())
	{
		return;
	}

	HDC hDialog = CBmpManager::GetInstance()->FindImage(L"Dialog");
	GdiTransparentBlt(hDC,
		(int)m_tRect.left,
		(int)m_tRect.top,
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		hDialog, 0, 0,
		(int)m_tInfo.fScaleX,
		(int)m_tInfo.fScaleY,
		RGB(255, 0, 255)
	);

	const DialogLine& tLine = m_vecLines[m_iNowScriptNum];

	auto OldFont = SelectObject(hDC, m_hNameFont);
	auto OldColor = SetTextColor(hDC, RGB(50, 35, 35));
	auto OldMode = SetBkMode(hDC, TRANSPARENT);

	RECT rcName = { m_tRect.left + 24, m_tRect.top + 4, m_tRect.left + 196, m_tRect.top + 36 };
	DrawText(hDC, tLine.pSpeaker, -1, &rcName, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	SelectObject(hDC, m_hFont);
	RECT rcText = { m_tRect.left + 30, m_tRect.top + 50, m_tRect.right - 30, m_tRect.bottom - 15 };
	DrawText(hDC, tLine.pText, m_iCharCount, &rcText, DT_LEFT | DT_WORDBREAK);

	SetTextColor(hDC, OldColor);
	SetBkMode(hDC, OldMode);
	SelectObject(hDC, OldFont);
}

void CDialog::Release()
{
	if (m_hFont != nullptr)
	{
		DeleteObject(m_hFont);
		m_hFont = nullptr;
		DeleteObject(m_hNameFont);
		m_hNameFont = nullptr;
		RemoveFontResourceEx(L"../Resource/Font/NeoDunggeunmoPro-Regular.ttf", FR_PRIVATE, NULL);
	}
}

void CDialog::Open(SCRIPT_ID eID)
{
	m_vecLines.clear();

	switch (eID)
	{
	case TEST:
		m_vecLines.push_back({ L"하얀 야수", L"안녕하세요~ 올리버쌤입니다~" });
		m_vecLines.push_back({ L"하얀 야수", L"만나서 반갑습니다~\n이야~    보소~" });
		m_vecLines.push_back({ L"", L"마지막입니다~" });
		break;

	case TEST2:
		m_vecLines.push_back({ L"하얀 야수", L"ㅁㅇㄴㅇㅁㄴㅇ" });
		break;

	case TUTORIAL:
		m_vecLines.push_back({ L"하얀 야수", L"컹컹!" });
		m_vecLines.push_back({ L"나", L"(반가운 모양이다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"킁킁... 컹?" });
		m_vecLines.push_back({ L"나", L"(무슨 말을 하려는지 전혀 모르겠다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"컹!" });
		m_vecLines.push_back({ L"나", L"(자기을 따라오라고 하는 것 같다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"컹컹!" });
		break;

	case PUZZLE:
		m_vecLines.push_back({ L"하얀 야수", L"컹?" });
		m_vecLines.push_back({ L"나", L"(바위를 부술 수 없어 지나갈 수가 없다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"킁킁... 크르릉..." });
		m_vecLines.push_back({ L"나", L"(..! 무언가 물고있다..?)" });
		m_vecLines.push_back({ L"하얀 야수", L"컹!" });
		m_vecLines.push_back({ L"나", L"(하얀 야수로 부터 드릴을 받았다..)" });
		m_vecLines.push_back({ L"나", L"(이 드릴이라면 저 바위를 부술 수 있을 것 같다.)" });
		m_vecLines.push_back({ L"하얀 야수", L"컹컹!" });
		break;

	case QUEST:
		m_vecLines.push_back({ L"하얀 야수", L"끼잉..." });
		m_vecLines.push_back({ L"나", L"(하얀 야수가 떨고있다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"크르릉..." });
		m_vecLines.push_back({ L"나", L"(앞쪽에서 인기척이 느껴진다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"컹?" });
		m_vecLines.push_back({ L"나", L"(나보고 가서 싸우라는 것 같다..)" });
		m_vecLines.push_back({ L"하얀 야수", L"고블린 45마리를 잡아주세요." });
		m_vecLines.push_back({ L"나", L"?" });
		break;

	case QUEST_CLEAR:
		m_vecLines.push_back({ L"하얀 야수", L"컹컹!" });
		m_vecLines.push_back({ L"하얀 야수", L"컹...?" });
		m_vecLines.push_back({ L"하얀 야수", L"컹컹컹!" });
		m_vecLines.push_back({ L"하얀 야수", L"컹!" });
		break;

	case BOSS_DOOR:
		m_vecLines.push_back({ L"하얀 야수", L"..." });
		m_vecLines.push_back({ L"하얀 야수", L"...." });
		m_vecLines.push_back({ L"하얀 야수", L"컹" });
		m_vecLines.push_back({ L"나", L"(..앞으로 이동해 고블린 족장을 쓰러뜨리자.)" });

		break;


	case ENDING_2:
		m_vecLines.push_back({ L"하얀 야수", L"컹컹..." });
		m_vecLines.push_back({ L"하얀 야수", L"...컹?" });
		m_vecLines.push_back({ L"하얀 야수", L"...낑." });
		break;

	case ENDING_3:
		m_vecLines.push_back({ L"하얀 야수", L"..." });
		break;
	default:
		return;
	}

	m_eID = eID;
	m_iNowScriptNum = 0;
	m_iCharCount = 0;
	m_tLastTime = GetTickCount64();
	m_bActive = true;

	CSoundManager::GetInstance()->StopSound(SOUND_UI);
	CSoundManager::GetInstance()->PlaySound(L"UI_Transition.wav", SOUND_UI, 0.1f);

	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{
		static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->SetKeyLock(true);
	}
}

void CDialog::Close()
{
	m_bActive = false;

	CSoundManager::GetInstance()->StopSound(SOUND_UI);
	CSoundManager::GetInstance()->PlaySound(L"UI_Transition.wav", SOUND_UI, 0.1f);

	if (!CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].empty())
	{
		static_cast<CPlayer*>(CObjectManager::GetInstance()->GetList()[OBJECT_PLAYER].front())->SetKeyLock(false);
	}
}
