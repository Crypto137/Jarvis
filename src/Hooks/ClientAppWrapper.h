#pragma once

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/ClientGame/System/SiteConfig.h"

namespace Jarvis::ClientAppWrapper
{

inline Gazillion::ClientApp::InitializeFn g_InitializeOriginal = nullptr;
inline Gazillion::ClientApp::ShutdownFn g_ShutdownOriginal = nullptr;
inline Gazillion::ClientApp::TickFn g_TickOriginal = nullptr;
inline Gazillion::ClientApp::GetVersionStringFn g_GetVersionStringOriginal = nullptr;

inline Gazillion::SiteConfig::GetSiteConfigFromWebFn g_GetSiteConfigFromWebOriginal = nullptr;

bool __fastcall Initialize(Gazillion::ClientApp* clientApp, const Gazillion::ClientAppInitSettings* settings);
void __fastcall Shutdown(Gazillion::ClientApp* clientApp);
void __fastcall Tick(Gazillion::ClientApp* clientApp, float delta);
Gazillion::String* __fastcall GetVersionString(Gazillion::ClientApp* clientApp, Gazillion::String* result);

Gazillion::SiteConfig::SiteConfigErrorCode __fastcall GetSiteConfigFromWeb(Gazillion::SiteConfig* siteConfig);

}  // Jarvis::ClientAppWrapper
