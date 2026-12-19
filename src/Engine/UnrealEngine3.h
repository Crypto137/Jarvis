#pragma once

#include <cstdint>

// Contains generic Unreal Engine 3 structures.
// This is based on build 10897, which is the one later versions of Marvel Heroes use.
// Game-specific structures belong in MarvelGame.h.

//
// -- Primitive Types ---
//

using BYTE = uint8_t;
using WORD = uint16_t;
using UINT = uint32_t;
using QWORD = uint64_t;

using SBYTE = int8_t;
using SWORD = int16_t;
using INT = int32_t;
using SQWORD = int64_t;

using ANSICHAR = char;
using UNICHAR = wchar_t;
using WCHAR = wchar_t;
using TCHAR = UNICHAR;

using UBOOL = UINT;
using FLOAT = float;
using DOUBLE = double;

using PTRINT = SQWORD;
using UPTRINT = QWORD;

using BITFIELD = unsigned long;

//
// --- Simple Types (F-prefixed) ---
//

struct FVector
{
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
};

static_assert(sizeof(FVector) == 12);

struct FPlane : FVector
{
    FLOAT W;
};

struct FVector2D
{
    FLOAT X;
    FLOAT Y;
};

static_assert(sizeof(FVector2D) == 8);

struct FColor
{
    BYTE R;
    BYTE G;
    BYTE B;
    BYTE A;
};

static_assert(sizeof(FColor) == 4);

struct FName
{
    INT Index;  // NAME_INDEX
    INT Number;
};

static_assert(sizeof(FName) == 8);

struct FFontRenderInfo
{
    char data[48];
};

static_assert(sizeof(FFontRenderInfo) == 48);

struct FFrame;
struct FStateFrame;
struct FSceneInterface;
struct FCanvas;
struct FSceneView;

//
// --- Enums (E-prefixed) ---
//

using EObjectFlags = QWORD;

//
// --- Objects (U-prefixed) ---
//

struct ULinkerLoad;
struct UClass;

struct UObject
{
    void* __vftable;
    UObject* HashNext;
    EObjectFlags ObjectFlags;
    UObject* HashOuterNext;
    FStateFrame* StateFrame;
    ULinkerLoad* _Linker;
    PTRINT Index;
    INT NetIndex;
    UObject* Outer;
    FName Name;
    UClass* Class;
    UObject* ObjectArchetype;
};

static_assert(sizeof(UObject) == 96);

struct UComponent : UObject
{
    UClass* TemplateOwnerClass;
    FName TemplateName;
};

static_assert(sizeof(UComponent) == 112);

struct AActor;

struct UActorComponent : UComponent
{
    FSceneInterface* Scene;
    AActor* Owner;
    BITFIELD bAttached : 1;
    BITFIELD bTickInEditor : 1;
    BITFIELD bNeedsReattach : 1;
    BITFIELD bNeedsUpdateTransform : 1;
    BYTE TickGroup;
};

static_assert(sizeof(UActorComponent) == 136);

struct UFont;
struct UTexture2D;

struct UCanvas : UObject
{
    UFont* Font;
    FLOAT OrgX;
    FLOAT OrgY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT CurX;
    FLOAT CurY;
    FLOAT CurZ;
    FLOAT CurYL;
    FColor DrawColor;
    BITFIELD bCenter : 1;
    BITFIELD bNoSmooth : 1;
    INT SizeX;
    INT SizeY;
    FCanvas* Canvas;
    FSceneView* SceneView;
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
    FLOAT ConsoleMessagePosX;
    FLOAT ConsoleMessagePosY;
    UCanvas* Canvas;
    FLOAT LastHUDRenderTime;
    FLOAT RenderDelta;
    FLOAT SizeX;
    FLOAT SizeY;
    FLOAT CenterX;
    FLOAT CenterY;
    FLOAT RatioX;
    FLOAT RatioY;
    char DebugDisplay[16];      // TArrayNoInit<FName>
    char KismetTextInfo[16];    // TArrayNoInit<FKismetDrawTextInfo>
};

static_assert(sizeof(AHUD) == 1376);

//
// --- Functions
//

using appOnFailSHAVerificationFn = void (__fastcall *)(const TCHAR* FailedPathname, UBOOL bFailedDueToMissingHash);
