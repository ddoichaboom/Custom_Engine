// 정점 하나에 들어 있는 것 ( C++ 의 VTXCOLOR 와 순서 · 이름이 맞아야 한다. )
struct VS_IN
{
	float3 vPosition : POSITION;
	float4 vColor : COLOR0;
};

struct VS_OUT
{
	float4 vPosition : SV_POSITION;
	float4 vColor : COLOR0;
};

// 정점마다 한 번 불린다.
VS_OUT VS_MAIN(VS_IN In)
{
	VS_OUT Out;
	
	Out.vPosition = float4(In.vPosition, 1.f);
	Out.vColor = In.vColor;
	
	return Out;
}

// 삼각형이 덮은 점마다 한 번 불린다.
float4 PS_MAIN(VS_OUT In) : SV_TARGET0
{
	return In.vColor;
}
