#pragma once
#include "Engine_Defines.h"

NS_BEGIN(Engine)

// 모든 엔진 객체의 부모. 레퍼런스 카운트로 수명을 관리한다.
class ENGINE_DLL CBase abstract
{
protected:
	CBase()				= default;
	virtual ~CBase()	= default;

public:
	_uint			AddRef();			// 참조를 하나 늘린다.
	_uint			Release();			// 참조를 하나 줄인다. 더 줄일 것이 없으면 지운다.

protected:
	virtual void	Free();				// 지워지기 직전에 가진 것을 정리한다.

private:
	_uint			m_iRefCnt = {};
};

NS_END
