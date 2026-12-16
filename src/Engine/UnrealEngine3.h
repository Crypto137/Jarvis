#pragma once

// Contains generic Unreal Engine structures.
// Marvel Heroes specific structures belong in MarvelGame.h.

struct FVector
{
    float x;
    float y;
    float z;
};

struct FVector2D
{
    float x;
    float y;
};

struct UFont;

struct UCanvas
{
    char baseData[96];
    UFont* Font;
    float OrgX;
    float OrgY;
    float ClipX;
    float ClipY;
    float CurX;
    float CurY;
    float CurZ;
    float CurYL;
    unsigned int DrawColor;
    unsigned int Flags;
    int SizeX;
    int SizeY;
    void* Canvas;
    void* SceneView;
    char unkData[40];
};

static_assert(sizeof(UCanvas) == 208);

struct UGameViewportClient
{
    using GetMousePositionFn = FVector2D* (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
    using GetViewportSizeFn = void (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
};
