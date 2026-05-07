#include "Share.hlsli"

//정점정보
//정점위치, UV좌표
struct VS_Input_Tex
{
    float3 Pos : POSITION;
    float2 UV : TEXCOORD;
};

struct VS_Output_Tex
{
    float4 Pos : SV_POSITION;
    float2 UV : TEXCOORD;
};

cbuffer Sprite : register(b3)
{
    float4 gSpriteTint;
    
    // 자를 영역 (x, y, w, h)
    float4 gCropArea;
    
    // Crop 사용 여부
    int gUseCrop;
    
    // 16바이트 정렬을 위한 패딩
    float3 gPadding;
}


VS_Output_Tex SpriteVS(VS_Input_Tex input)
{
    VS_Output_Tex output = (VS_Output_Tex) 0;

    float3 Pos = input.Pos - gPivot;
    
     //반전여부
    if (gAnim2DFlip)
    {
        Pos.x = -Pos.x;
    }

    output.Pos = mul(float4(Pos, 1.f), gmatWVP);
    
    //float2 UVS = float2(0.2f, 0.f);
    
    output.UV = UpdateAnimation2D(input.UV);
    
    //반전여부
    //if (gAnim2DFlip)
    //{
	//	// x축 반전
    //    output.UV.x = 1 - output.UV.x;
    //}
    
    return output;
}

PS_Output_Single SpritePS(VS_Output_Tex input)
{
    PS_Output_Single output = (PS_Output_Single) 0;

    // [ADD] 설정된 UV 영역 밖의 픽셀은 그리지 않고 버린다~ Wow!!
    // 크롭 기능 사용할꺼야?
    if (gUseCrop != 0)
    {
        // 그렇다면 여기 설정된 UV 밖의 픽셀은 그리지 말고 버려
        if (input.UV.x < gCropArea.x || input.UV.x > gCropArea.x + gCropArea.z ||
            input.UV.y < gCropArea.y || input.UV.y > gCropArea.y + gCropArea.w)
        {
            discard;
        }
    }
    
    float4 Color = gBaseTexture.Sample(gBaseSampler, input.UV);

    output.Color = Color * gSpriteTint;

    return output;
}