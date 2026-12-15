#pragma once

// Contains generic Unreal Engine structures.
// Marvel Heroes specific structures belong in MarvelGame.h.

struct FVector2D
{
    float x;
    float y;
};

struct UGameViewportClient
{
    using GetMousePositionFn = FVector2D* (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
    using GetViewportSizeFn = void (__fastcall *)(UGameViewportClient* gameViewportClient, FVector2D* result);
};
