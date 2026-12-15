#pragma once

namespace Scaleform::GFx
{

struct Viewport
{
    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
    float Scale;
    float AspectRatio;
};

static_assert(sizeof(Viewport) == 52);

// How to find Scaleform::GFx::MovieImpl::SetViewport in the Windows binary:
// - UGFxMoviePlayer::Start() (anchor string flash.utils.getDefinitionByName)
// - FGFxEngine::GetEngineNoRender()
// - FGFxEngine::FGFxEngine()
// - FGFxEngine::InitGFxLoaderCommon()
// - Scaleform::GFx::AS3Support::AS3Support()
// - Scaleform::GFx::AS3Support::CreateMovie() (from vtable)
// - Scaleform::GFx::MovieImpl::MovieImpl()
// - Scaleform::GFx::MovieImpl::SetViewport() (from vtable)

struct MovieImpl
{
    using SetViewportFn = void (__fastcall *)(MovieImpl* movieImpl, Viewport* viewport);
};

}  // namespace Scaleform::GFx
