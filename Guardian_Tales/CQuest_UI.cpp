#include "pch.h"
#include "CQuest_UI.h"
#include "CQuestManager.h"
#include "CSoundManager.h"

CQuest_UI::CQuest_UI() : m_hFont(nullptr), m_tDoneTime(0)
{}

CQuest_UI::~CQuest_UI() { Release(); }

void CQuest_UI::Initialize()
{
    m_tRect = { 700, 56, 1260, 96 };

    m_hFont = CreateFont(
        32, 0, 0, 0, FW_NORMAL, 0, 0, 0,
        HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        NONANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
        L"Neo둥근모 Pro");
}

void CQuest_UI::Update()
{
    if (!CQuestManager::GetInstance()->IsAccepted())
        return;

    if (CQuestManager::GetInstance()->IsComplete() && m_tDoneTime == 0)
        m_tDoneTime = GetTickCount64();
}

void CQuest_UI::LateUpdate()
{}

void CQuest_UI::Render(HDC hDC)
{
    CQuestManager* pQuest = CQuestManager::GetInstance();

    if (!pQuest->IsAccepted())
        return;

    if (m_tDoneTime != 0 && GetTickCount64() - m_tDoneTime >= m_tShowTime)
        return;

    wchar_t szText[64];
    COLORREF clrText = RGB(255, 255, 255);

    if (pQuest->IsComplete())
    {
        CSoundManager::GetInstance()->PlaySound(L"Quest_Clear.wav", SOUND_SYSTEM, 0.1f);
        swprintf_s(szText, L"고블린 처치 완료");
        clrText = RGB(255, 230, 100);
    }
    else
    {
        swprintf_s(szText, L"고블린 처치 %d/%d", pQuest->GetKill(), pQuest->GetGoal());
    }

    auto OldFont = SelectObject(hDC, m_hFont);
    auto OldMode = SetBkMode(hDC, TRANSPARENT);
    auto OldColor = SetTextColor(hDC, RGB(0, 0, 0));

    RECT rcShadow = m_tRect;
    rcShadow.left += 2;
    rcShadow.top += 2;
    rcShadow.right += 2;
    rcShadow.bottom += 2;
    DrawText(hDC, szText, -1, &rcShadow, DT_RIGHT | DT_SINGLELINE);

    SetTextColor(hDC, clrText);
    DrawText(hDC, szText, -1, &m_tRect, DT_RIGHT | DT_SINGLELINE);

    SetTextColor(hDC, OldColor);
    SetBkMode(hDC, OldMode);
    SelectObject(hDC, OldFont);
}

void CQuest_UI::Release()
{
    if (m_hFont != nullptr)
    {
        DeleteObject(m_hFont);
        m_hFont = nullptr;
    }
}