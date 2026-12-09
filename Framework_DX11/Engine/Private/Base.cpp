#include "Base.h"

_uint CBase::AddRef()
{
	return ++m_iRefCnt;
}

_uint CBase::Release()
{
	// 1. 더 줄일 참조가 없으면 정리하고 지운다.
	if (0 == m_iRefCnt)
	{
		Free();
		delete this;
		return 0;
	}

	// 2. 줄이기 전 값을 돌려준다.
	return m_iRefCnt--;
}

void CBase::Free()
{
}
