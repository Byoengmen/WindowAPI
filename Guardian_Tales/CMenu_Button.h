#pragma once
#include "CUI.h"
class CMenu_Button : public CUI
{
public:
    enum ButtonType{ GAME_START, EDITOR, EXIT, BUTTON_END };

public:
    CMenu_Button();
    virtual ~CMenu_Button();

public:
    void    Initialize()    override;
    void    Update()        override;
    void    LateUpdate()    override;
    void    Render(HDC hDC) override;
    void    Release()       override;

public:
    void	SetFrameKey(const TCHAR* pFrameKey) { m_pFrameKey = pFrameKey; }

private:
    int             m_iDrawID;

    const   TCHAR*  m_pFrameKey;
};

