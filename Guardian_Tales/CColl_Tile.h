#pragma once
#include "CTile.h"
class CColl_Tile : public CTile
{
public:
    CColl_Tile() = default;
    virtual ~CColl_Tile();

public:
    void    Initialize()       override;
    void    Update()           override;
    void    LateUpdate()       override;
    void    Render(HDC hDC)    override;
    void    Release()          override;
};

