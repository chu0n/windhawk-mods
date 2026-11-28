// ==WindhawkMod==
// @id              rnote-no-black-border
// @name            GTK: Remove black shadow border
// @description     Removes GTK3/GTK4 client-side shadows in selected apps without cropping window contents.
// @version         1.1.9
// @author          chu0n
// @github          https://github.com/chu0n
// @homepage        https://github.com/chu0n/windhawk-mods
// @license         MIT
// @include         rnote.exe
// @architecture    amd64
// ==/WindhawkMod==

// SPDX-License-Identifier: MIT
// Maintainer: chu0n (GitHub).
// Runtime/API reference: GTK (gtk.org); Windhawk runtime/toolchain: Ramen Software.
// Validation application: Rnote (GitHub); no endorsement is implied.

// ==WindhawkModReadme==
/*
# GTK: Remove black shadow border

Some GTK apps on Windows render their window shadow as a solid black border. This mod removes the shadow and the space it takes up. It doesn't add a Windows-style shadow or resize the drawing area.

To install, follow the [installation guide](https://github.com/chu0n/windhawk-mods/blob/main/README.md#install-or-update) with [the mod source](https://github.com/chu0n/windhawk-mods/blob/main/mods/rnote-no-black-border/rnote-no-black-border.wh.cpp), then restart the target app after enabling, updating, or disabling the mod. The CSS provider stays loaded until the process exits.

Rnote is the only default target. To try another GTK app, add its executable to Windhawk's custom process inclusion list — and avoid wildcards, since the mod will also strip correctly rendered shadows.

Works with standard GTK 3 and GTK 4 DLLs on x64 Windows. GTK 4 has been visually checked in Rnote; verify geometry and dialogs yourself before using it with another app.

See [licensing](https://github.com/chu0n/windhawk-mods/blob/main/LICENSE.md).
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <mutex>
#include <vector>

using GetDisplay = void* (*)(void*);
using NewProvider = void* (*)();
using LoadCss = void (*)(void*, const char*);
using LoadCss4Data = void (*)(void*, const char*, std::ptrdiff_t);
using LoadCss3Data = int (*)(void*, const char*, std::ptrdiff_t, void**);
using AddProvider = void (*)(void*, void*, unsigned int);
using Unref = void (*)(void*);
using Realize = void (*)(void*);

GetDisplay getDisplay;
NewProvider newProvider;
LoadCss loadCss;
LoadCss4Data loadCss4Data;
LoadCss3Data loadCss3Data;
AddProvider addProvider;
Unref unref;
Realize realizeOriginal;
std::mutex displayMutex;
std::vector<void*> appliedDisplays;
bool gtk3;
bool unsupportedGtk;
std::atomic<bool> stopping{false};
std::mutex hookOperationsMutex;
bool hookInstalled;
std::atomic<bool> waitRunning{false};
std::atomic<int> hooksInFlight{0};
struct HookGuard {
    HookGuard() { ++hooksInFlight; }
    ~HookGuard() { --hooksInFlight; }
};

bool DisplayCovered(void* display) {
    std::lock_guard lock(displayMutex);
    return std::find(appliedDisplays.begin(), appliedDisplays.end(), display) !=
           appliedDisplays.end();
}

void RecordDisplay(void* display) {
    std::lock_guard lock(displayMutex);
    appliedDisplays.push_back(display);
}

constexpr char css[] =
    "window.csd, window.csd:backdrop { box-shadow: none; margin: 0; }\n";
constexpr char css3[] =
    "window.csd, window.csd:backdrop { box-shadow: none; margin: 0; }\n"
    "window.csd decoration, window.csd decoration:backdrop {"
    " box-shadow: none; margin: 0; }\n";

void RealizeHook(void* widget) {
    HookGuard guard;
    void* display = stopping ? nullptr : getDisplay(widget);
    // One provider per display object; further windows on a covered display are
    // already done. A race between two realize threads can add the same CSS
    // twice, which is harmless.
    if (display && !DisplayCovered(display)) {
        void* provider = newProvider();
        if (provider) {
            // GTK calculates shadow extents from CSS; removing them keeps
            // layout, hit testing, and resize geometry in agreement.
            bool loaded = true;
            if (gtk3) {
                loaded = loadCss3Data(provider, css3, -1, nullptr) != 0;
            } else if (loadCss) {
                loadCss(provider, css);
            } else {
                loadCss4Data(provider, css, -1);
            }
            if (!loaded) {
                unref(provider);
                Wh_Log(L"GTK3 rejected the shadow override");
                realizeOriginal(widget);
                return;
            }
            addProvider(display, provider, 801); // Above user theme priority.
            unref(provider);
            RecordDisplay(display);
            Wh_Log(L"Removed GTK%u client-side shadow padding", gtk3 ? 3U : 4U);
        }
    }
    realizeOriginal(widget);
}

// Resolves the GTK exports and hooks realization. Unsupported means the runtime
// is too old; HookFailed means the exports are fine but the hook could not be
// installed, which is worth retrying. Hooks registered during Wh_ModInit are
// applied by Windhawk when Wh_ModInit returns; hooks registered later from the
// wait thread must call Wh_ApplyHookOperations themselves.
enum class AttachResult { Ok, Unsupported, HookFailed };

AttachResult AttachToGtk(HMODULE gtk, bool isGtk3, bool applyHooks) {
    std::lock_guard lock(hookOperationsMutex);
    if (stopping) return AttachResult::HookFailed;
    if (hookInstalled) return AttachResult::Ok;
    gtk3 = isGtk3;
    getDisplay = reinterpret_cast<GetDisplay>(GetProcAddress(
        gtk, gtk3 ? "gtk_widget_get_screen" : "gtk_widget_get_display"));
    newProvider = reinterpret_cast<NewProvider>(GetProcAddress(gtk, "gtk_css_provider_new"));
    loadCss = reinterpret_cast<LoadCss>(GetProcAddress(gtk, "gtk_css_provider_load_from_string"));
    if (gtk3) {
        loadCss3Data = reinterpret_cast<LoadCss3Data>(GetProcAddress(gtk, "gtk_css_provider_load_from_data"));
    } else {
        loadCss4Data = reinterpret_cast<LoadCss4Data>(GetProcAddress(gtk, "gtk_css_provider_load_from_data"));
    }
    addProvider = reinterpret_cast<AddProvider>(GetProcAddress(
        gtk, gtk3 ? "gtk_style_context_add_provider_for_screen"
                  : "gtk_style_context_add_provider_for_display"));
    HMODULE gobject = GetModuleHandleW(L"libgobject-2.0-0.dll");
    unref = gobject ? reinterpret_cast<Unref>(GetProcAddress(gobject, "g_object_unref")) : nullptr;
    auto realize = GetProcAddress(gtk, "gtk_widget_realize");
    bool canLoad = gtk3 ? loadCss3Data != nullptr : (loadCss || loadCss4Data);
    if (!getDisplay || !newProvider || !canLoad || !addProvider || !unref || !realize)
        return AttachResult::Unsupported;
    if (!Wh_SetFunctionHook(reinterpret_cast<void*>(realize), reinterpret_cast<void*>(RealizeHook),
                            reinterpret_cast<void**>(&realizeOriginal)))
        return AttachResult::HookFailed;
    if (applyHooks && !Wh_ApplyHookOperations()) return AttachResult::HookFailed;
    hookInstalled = true;
    return AttachResult::Ok;
}

bool hookFailed;

// True when this process is settled: hooked, or a loaded runtime that is too old
// to support at all. A hook that could not be installed returns false so the
// wait worker retries it.
bool TryAttach(bool applyHooks = false) {
    HMODULE gtk = GetModuleHandleW(L"libgtk-4-1.dll");
    bool isGtk3 = false;
    if (!gtk) {
        gtk = GetModuleHandleW(L"libgtk-3-0.dll");
        isGtk3 = gtk != nullptr;
    }
    if (!gtk) return false;
    switch (AttachToGtk(gtk, isGtk3, applyHooks)) {
    case AttachResult::Ok:
        hookFailed = false;
        return true;
    case AttachResult::Unsupported:
        unsupportedGtk = true;
        Wh_Log(L"Unsupported GTK runtime: required export missing");
        return true;
    default:
        hookFailed = true;
        Wh_Log(L"GTK realize hook unavailable; retrying");
        return false;
    }
}

DWORD WINAPI WaitForGtk(LPVOID) {
    // GTK can load after injection (loader order or delay-loaded GTK); wait for
    // it instead of requiring a restart.
    for (int attempt = 0; attempt < 75 && !stopping; ++attempt) {
        Sleep(200);
        if (stopping) break;
        if (TryAttach(true)) break;
    }
    if (!stopping && !unsupportedGtk && !hookInstalled) {
        if (hookFailed)
            Wh_Log(L"GTK realize hook failed; shadow override inactive");
        else
            Wh_Log(L"GTK did not load; shadow override inactive");
    }
    waitRunning = false;
    return 0;
}

BOOL Wh_ModInit() {
    stopping = false;
    realizeOriginal = nullptr;
    hookInstalled = false;
    unsupportedGtk = false;
    hookFailed = false;
    // Whatever runtime is present now is used; the worker waits otherwise.
    TryAttach();
    return TRUE;
}

void Wh_ModAfterInit() {
    if (hookInstalled || unsupportedGtk || waitRunning) return;
    waitRunning = true;
    HANDLE thread = CreateThread(nullptr, 0, WaitForGtk, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else waitRunning = false;
}

void Wh_ModBeforeUninit() {
    stopping = true;
    // A pinned DLL does not extend the lifetime of Windhawk's hook APIs.
    { std::lock_guard lock(hookOperationsMutex); }
    for (int i = 0; i < 20 && (waitRunning || hooksInFlight > 0); ++i) Sleep(100);
    if (waitRunning || hooksInFlight > 0) {
        // A hook call or the worker may still touch this module; keep it mapped.
        HMODULE module;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                           reinterpret_cast<PCWSTR>(&Wh_ModBeforeUninit), &module);
    }
}
