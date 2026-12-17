#pragma once

// Contains generic Unreal Engine 3 structures.
// This is based on build 10897, which is the one later versions of Marvel Heroes use.
// Game-specific structures belong in MarvelGame.h.

//
// --- Simple Types (F-prefixed) ---
//

struct FVector
{
    float X;
    float Y;
    float Z;
};

static_assert(sizeof(FVector) == 12);

struct FPlane : FVector
{
    float W;
};

struct FVector2D
{
    float X;
    float Y;
};

static_assert(sizeof(FVector2D) == 8);

struct FColor
{
    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;
};

static_assert(sizeof(FColor) == 4);

struct FFontRenderInfo
{
    char data[48];
};

static_assert(sizeof(FFontRenderInfo) == 48);

//
// --- Objects (U-prefixed) ---
//

struct UObject
{
    char objectData[96];
};

static_assert(sizeof(UObject) == 96);

struct UComponent : UObject
{
    char componentData[16];
};

static_assert(sizeof(UComponent) == 112);

struct UActorComponent : UComponent
{
    char actorComponentData[24];
};

static_assert(sizeof(UActorComponent) == 136);

struct UFont;
struct UTexture2D;

struct UCanvas : UObject
{
    UFont* Font;
    float OrgX;
    float OrgY;
    float ClipX;
    float ClipY;
    float CurX;
    float CurY;
    float CurZ;
    float CurYL;
    FColor DrawColor;
    unsigned int Flags;     // bCenter, bNoSmooth
    int SizeX;
    int SizeY;
    void* Canvas;           // FCanvas
    void* SceneView;        // FSceneView
    char padA8[8];
    FPlane ColorModulate;   // FPlane
    char padC0[8];
    UTexture2D* DefaultTexture;
};

static_assert(sizeof(UCanvas) == 208);

struct UGameViewportClient
{
    using GetMousePositionFn = FVector2D* (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
    using GetViewportSizeFn = void (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
};

//
// --- Actors (A-prefixed) ---
//

struct AActor : UObject
{
    char actorData[480];
};

static_assert(sizeof(AActor) == 576);

struct AHUD : AActor
{
    char hudData[720];
    float ConsoleMessagePosX;
    float ConsoleMessagePosY;
    UCanvas* Canvas;
    float LastHUDRenderTime;
    float RenderDelta;
    float SizeX;
    float SizeY;
    float CenterX;
    float CenterY;
    float RatioX;
    float RatioY;
    char DebugDisplay[16];
    char KismetTextInfo[16];
};

static_assert(sizeof(AHUD) == 1376);
