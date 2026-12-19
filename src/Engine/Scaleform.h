#pragma once

namespace Scaleform::GFx
{

struct State
{
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
        State_MultitouchInterface,
        State_VirtualKeyboardInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_TextClipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support,
    };
};

struct StateBag
{
    using SetStateFn = void (__fastcall *)(StateBag* stateBag, State::StateType stateType, State* state);

    void** __vftable;
};

struct Loader : StateBag
{
    using DestructorFn = void (__fastcall *)(Loader* loader);
};

struct File
{
};

struct FileOpenerBase : State
{
    using OpenFileFn = Scaleform::GFx::File* (__fastcall *)(FileOpenerBase* fileOpener, const char* ppath, int flags, int mode);
};

struct FileOpener : FileOpenerBase
{
};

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

// Unreal Integration

struct FGFxFile : Scaleform::GFx::File
{
};

struct FGFxFileOpener : Scaleform::GFx::FileOpener
{
};
