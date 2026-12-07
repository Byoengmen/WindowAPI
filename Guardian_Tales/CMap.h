#pragma once
#include "CUI.h"
class CMap :
    public CUI
{
public:
    CMap();
    virtual ~CMap();

public:
    void    Initialize()       override;
    void    Update()           override;
    void    LateUpdate()       override;
    void    Render(HDC hDC)    override;
    void    Release()          override;

};

