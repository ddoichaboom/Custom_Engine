#pragma once

#include "Game_Defines.h"
#include "Base.h"

NS_BEGIN(Game)

class GAME_DLL CMainApp final : public CBase
{
private:
	CMainApp() = default;
	virtual ~CMainApp() = default;

public:
	HRESULT				Initialize();
	void				Update(_float fTimeDelta);
	HRESULT				Render();

public:
	static CMainApp*	Create();

protected:
	virtual void		Free() override;
};

NS_END
