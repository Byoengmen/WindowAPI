#include "pch.h"
#include "CWave_UI.h"
#include "CBmpManager.h"

CWave_UI::CWave_UI() : m_iWaveCount(0), m_tTime(0), m_pFrameKey(nullptr)
{}

CWave_UI::~CWave_UI()
{  Release(); }

void CWave_UI::Initialize()
{
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Wave_1.bmp", L"Wave1");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Wave_2.bmp", L"Wave2");
	CBmpManager::GetInstance()->InserBmp(L"../Resource/UI/Wave_3.bmp", L"Wave3");
	m_tInfo.fPosX = WINCX / 2.f;
	m_tInfo.fPosY = WINCY / 2.f;
    m_tInfo.fScaleX = 232.f;
    m_tInfo.fScaleY = 64.f;

}

void CWave_UI::Update()
{
    __super::Update_Rect();

}

void CWave_UI::LateUpdate()
{}

void CWave_UI::Render(HDC hDC)
{
    if (m_iWaveCount == 0)
    {
        return;
    }
    HDC hWaveUI = CBmpManager::GetInstance()->FindImage(m_pFrameKey);
    BLENDFUNCTION bf;
    
    float e = GetTickCount64() - m_tTime;

    int Temp(0);
    if (e < 300)
    {
        Temp = 255.f * e / 300.f;
    }
    else if (300 <= e && e < 1500)
    {
        Temp = 255;
    }
    else if (1500 <= e && e < 2000)
    {
        Temp = 255 * (2000 - e) / 500;
    }
    else if (e >= 2000)
    {
        Temp = 0;
        m_iWaveCount = 0;
    }

    bf.BlendOp = AC_SRC_OVER;
    bf.BlendFlags = 0;
    bf.SourceConstantAlpha = (BYTE)Temp;
    bf.AlphaFormat = AC_SRC_ALPHA;

    AlphaBlend(
        hDC,
        (int)m_tRect.left,
        (int)m_tRect.top,
        m_tInfo.fScaleX,
        m_tInfo.fScaleY,
        hWaveUI,
        0,
        0,
        m_tInfo.fScaleX,
        m_tInfo.fScaleY,
        bf
    );
}

void CWave_UI::Release()
{}

void CWave_UI::Show(int iWave)
{
    m_iWaveCount = iWave;

    switch (m_iWaveCount)
    {
    case 1:
        m_pFrameKey = L"Wave1";
        break;
        
    case 2:
        m_pFrameKey = L"Wave2";
        break;

    case 3:
        m_pFrameKey = L"Wave3";
        break;

    default:
        m_iWaveCount = 0;
        return;
    }

    m_tTime = GetTickCount64();
}
