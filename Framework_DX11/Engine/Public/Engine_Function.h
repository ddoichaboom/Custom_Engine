#pragma once

namespace Engine
{
	// 1. new 로 만든 것을 지우고 포인터를 비운다.
	template <typename T>
	void Safe_Delete(T& pPointer)
	{
		if (nullptr != pPointer)
		{
			delete pPointer;
			pPointer = nullptr;
		}
	}

	// 2. new[] 로 만든 배열을 지우고 포인터를 비운다.
	template <typename T>
	void Safe_Delete_Array(T& pPointer)
	{
		if (nullptr != pPointer)
		{
			delete[] pPointer;
			pPointer = nullptr;
		}
	}

	// 3. 레퍼런스 카운트를 하나 올린다.
	template <typename T>
	unsigned int Safe_AddRef(T& pInstance)
	{
		if (nullptr == pInstance)
			return 0;

		return pInstance->AddRef();
	}

	// 4. 레퍼런스 카운트를 하나 내린다. 객체가 지워졌으면 포인터를 비운다.
	template <typename T>
	unsigned int Safe_Release(T& pInstance)
	{
		if (nullptr == pInstance)
			return 0;

		unsigned int iRefCnt = pInstance->Release();
		if (0 == iRefCnt)
			pInstance = nullptr;

		return iRefCnt;
	}
}
