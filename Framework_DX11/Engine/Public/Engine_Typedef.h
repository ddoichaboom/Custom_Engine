#pragma once

namespace Engine
{
	// 기본 자료형
	using	_bool		= bool;

	using	_byte		= signed char;
	using	_ubyte		= unsigned char;
	using	_char		= char;
	using	_tchar		= wchar_t;

	using	_short		= signed short;
	using	_ushort		= unsigned short;
	using	_int		= signed int;
	using	_uint		= unsigned int;
	using	_long		= signed long;
	using	_ulong		= unsigned long;

	using	_float		= float;
	using	_double		= double;

	// 문자열
	using	_wstring	= std::wstring;

	// DirectXMath 의 저장용 타입
	using	_float2		= DirectX::XMFLOAT2;
	using	_float3		= DirectX::XMFLOAT3;
	using	_float4		= DirectX::XMFLOAT4;
	using	_float4x4	= DirectX::XMFLOAT4X4;
}
