#pragma once

#include "Base.h"

NS_BEGIN(Engine)

// 엔진의 창구. 실행 파일은 이것을 만들고, 돌리고, 지운다.
class ENGINE_DLL CEngine final : public CBase
{
private:
	CEngine()			= default;
	virtual ~CEngine()	= default;

public:
	HRESULT					Initialize(const ENGINE_DESC& EngineDesc);
	_int					Run();					// 창이 닫힐 때까지 돈다

private:
	class CWindow*			m_pWindow				= { nullptr };
	class CGraphic_Device*	m_pGraphic_Device		= { nullptr };

public:
	static CEngine*			Create(const ENGINE_DESC& EngineDesc);
	virtual void			Free() override;
};

NS_END
