#pragma once
#include "CUI.h"
class CProfile :
    public CUI
{
public:
    CProfile();
    virtual ~CProfile();

public:
    void Initialize()       override;
    void Update()           override;
    void LateUpdate()       override;
    void Render(HDC hDC)    override;
    void Release()          override;
};

