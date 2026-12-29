#pragma once

#include "Base.h"

NS_BEGIN(Engine)

// 앞 장과 이번 장 사이의 시간을 잰다.
// Engine 안에서만 쓴다. ( ENGINE_DLL 을 붙이지 않았고, 헤더도 Private에 둔다. )
class CTimer final : public CBase
{
private:
	CTimer()								= default;
	virtual ~CTimer()						= default;

public:
	_double				Measure_FrameDelta();						// 한 장에 한 번만 부른다. 첫 장은 앞 장이 없어 0 이다. 
	void				Wait_FrameInterval(_double dSeconds);		// 앞의 Measure_FrameDelta 부터 dSeconds 초가 될 때까지 쉰다.

private:
	LARGE_INTEGER		m_PreviousCounter	= {};					// 앞 장의 시각 ( 틱 ). 0이면 아직 잰 적이 없다.

public:
	static CTimer*		Create();

protected:
	virtual void		Free() override;
};

NS_END
