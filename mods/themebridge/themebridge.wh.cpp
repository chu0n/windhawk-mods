// ==WindhawkMod==
// @id              themebridge
// @name            Chu0n's Windows Theme Bridge
// @description     Repair custom-theme colors in classic controls, Explorer and Control Panel, darken classic captions, and load Winver branding directly from artwork resources
// @version         2.3.21
// @author          chu0n
// @github          https://github.com/chu0n
// @homepage        https://github.com/chu0n/windhawk-mods
// @include         *
// @exclude         opencode.exe
// @exclude         caveman-mcp.exe
// @exclude         caveman-proxy.exe
// @exclude         windhawk.exe
// @exclude         windhawk-ui.exe
// @exclude         UWPSpy.exe
// @exclude         conhost.exe
// @exclude         OpenConsole.exe
// @exclude         backgroundTaskHost.exe
// @exclude         msedgewebview2.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         SearchHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         ShellHost.exe
// @exclude         sihost.exe
// @exclude         taskhostw.exe
// @exclude         TextInputHost.exe
// @exclude         LockApp.exe
// @exclude         RuntimeBroker.exe
// @exclude         ApplicationFrameHost.exe
// @exclude         dllhost.exe
// @license         GPL-3.0-only
// @architecture    x86
// @architecture    amd64
// @compilerOptions -ladvapi32 -lgdiplus -lgdi32 -luser32 -lole32 -loleaut32 -lshlwapi -lshell32 -luxtheme -lruntimeobject -ldwmapi
// ==/WindhawkMod==

// SPDX-License-Identifier: GPL-3.0-only
// Maintainer: chu0n (GitHub).
// XAML attachment references: m417z/UWPSpy (GPL-3.0) and File Explorer Styler.
// DirectUI research: chip33; earlier UXTheme credit: rounk-ctrl (GitHub).
// Caption design research: m417z and adzm/win32-darkmode (GitHub).
// Artwork reference: niivu (DeviantArt; external assets, not redistributed).
// Research references and credits are listed in LICENSE.md; they do not imply endorsement.
// This implementation contains no styling presets or generic styling engine.

// ==WindhawkModReadme==
/*
# Windows Theme Bridge

Custom Windows themes sometimes leave parts of Explorer or a dialog looking wrong — unreadable text, mismatched colors, stale branding. Theme Bridge patches those surfaces. It doesn't install or change themes itself.

## What it fixes

- Known Explorer surfaces like Home and Gallery. If a recognized competing styling mod (such as Explorer Styler) owns a surface, Bridge leaves it alone.
- Low-contrast color pairs in classic controls, supported installer dialogs, common file dialog footers, and some Control Panel pages.
- Classic window title bars, if you turn that on. Don't run other caption-coloring mods on the same windows at the same time.
- The Winver (About Windows) banner, if you point it at artwork.

## Install and use

Follow the [installation guide](https://github.com/chu0n/windhawk-mods/blob/main/README.md#install-or-update) with [the mod source](https://github.com/chu0n/windhawk-mods/blob/main/mods/themebridge/themebridge.wh.cpp). Windhawk shows all the component settings in the UI — keep the default process exclusions unless you're chasing a specific compatibility issue.

Bridge builds for x86 and x64 (no ARM64). The Chromium and CEF hooks are experimental and off by default. High-contrast themes and app-owned palettes are left alone.

Open windows usually update in place when you enable the mod, change its settings, or disable it; if one doesn't, just reopen it. Always reopen Winver after changing its artwork.

There's also an optional theme guard under **Experiments**: pick a `.theme` file and Bridge restores it if Windows resets your active theme. It watches the registry instead of polling, so leave it off if you switch themes on purpose.

See [maintenance notes](https://github.com/chu0n/windhawk-mods/blob/main/MAINTAINING.md) and [licensing and attribution](https://github.com/chu0n/windhawk-mods/blob/main/LICENSE.md).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- explorer:
  - enabled: true
    $name: Match backgrounds to the Windows theme
    $description: Match known Home, Gallery, command bar, and navigation backgrounds to the current theme. Yields to recognized competing Explorer styling mods; does not change icons or layouts.
  - preserveCustom: true
    $name: Preserve custom backgrounds
    $description: Recommended on. Leave colored, image, acrylic, and translucent backgrounds alone. Turn off to replace them on supported Explorer surfaces.
    #! $showIf: {explorer.enabled: true}
  $name: Explorer backgrounds
  $description: Surface colors inside File Explorer. Covers open windows and newly created surfaces.
- nativeControls:
  - enabled: true
    $name: Fix unreadable text and installer colors
    $description: Fix low-contrast text in supported native controls across apps. Also match recognized NSIS installer headers and version labels to the theme and hide verified duplicate-label painting. Does not force dark mode or restyle custom controls.
  - footerContrast: 0
    $name: File dialog footer brightness
    $description: Brightness of the common file dialog footer band, which stock Windows paints with the dialog face color rather than the content body. Zero follows the theme; negative values darken it, positive values lighten it. Range -80 to +80. Does not change text colors.
    #! $min: -80
    #! $max: 80
    #! $format: slider
    #! $showIf: {nativeControls.enabled: true}
  $name: Native controls
  $description: Text and background repair for classic Win32 controls, dialogs, and installers.
- winver:
  - enabled: true
    $name: Use theme artwork
    $description: Replace the banner in About Windows (winver.exe) with artwork from the selected pack. Keeps Windows version text and dialog layout unchanged.
  - artworkPath: ""
    $name: Artwork source (optional)
    $description: Leave blank to follow Resource Redirect's active pack, falling back to a theme-color banner. Otherwise browse to a folder holding Windhawk Resources\basebrd.dll artwork or enter that DLL directly. Winver only.
    #! $format: filePath
    #! $showIf: {winver.enabled: true}
  $name: Winver branding
  $description: Banner artwork in About Windows.
- controlPanel:
  - enabled: true
    $name: Match header and sidebar colors
    $description: Match supported classic Control Panel headers and sidebars to the theme's content-pane color. Does not restyle the Windows Settings app as a whole.
  - contrastOffset: 0
    $name: Brightness adjustment
    $description: Zero matches the theme. Negative values darken repaired backgrounds; positive values lighten them. Range -80 to +80. Does not change text colors.
    #! $min: -80
    #! $max: 80
    #! $format: slider
    #! $showIf: {controlPanel.enabled: true}
  $name: Control Panel
  $description: Header and sidebar colors for classic Control Panel pages.
- titlebar:
  - mode: off
    $name: Mode
    $options:
    - off: Off
    - auto: Follow the Windows app theme
    - dark: Always dark
    - light: Always light
    $description: Applies to classic window captions and MDI frames. "Follow the Windows app theme" switches with Settings > Personalization > Colors > "Choose your mode". "Always dark" and "Always light" ignore that setting and force the caption. Skips shell, UWP/XAML, and tool windows; high contrast stays untouched. Requires Native controls repair.
  - customColours: false
    $name: Custom colours
    $description: Use your own caption colours for the selected mode instead of the standard ones. Only the colours of the active mode are shown. Empty or invalid values fall back to the Windows default for that state.
    #! $showIf: {titlebar.mode: [auto, dark, light]}
  - darkActive: "#1E1E2E"
    $name: Dark mode — Active window
    $description: Caption colour for the focused window while dark mode is in effect. Default is Catppuccin Mocha base.
    #! $showIf: {titlebar.customColours: true, titlebar.mode: [auto, dark]}
  - darkInactive: "#313244"
    $name: Dark mode — Inactive window
    $description: Caption colour for unfocused windows while dark mode is in effect. Default is Catppuccin Mocha surface0, lighter than the active caption as Windows does in dark mode.
    #! $showIf: {titlebar.customColours: true, titlebar.mode: [auto, dark]}
  - lightActive: "#303446"
    $name: Light mode — Active window
    $description: Caption colour for the focused window while light mode is in effect. Default is Catppuccin Frappe base.
    #! $showIf: {titlebar.customColours: true, titlebar.mode: [auto, light]}
  - lightInactive: "#292C3C"
    $name: Light mode — Inactive window
    $description: Caption colour for unfocused windows while light mode is in effect. Default is Catppuccin Frappe mantle, darker than the active caption as Windows does in light mode.
    #! $showIf: {titlebar.customColours: true, titlebar.mode: [auto, light]}
  $name: Title bar colours
  $description: Caption colouring for classic windows. Skips WinUI/UWP windows and yields when an application changes its dark-caption flag.
- experiments:
  - chromiumHooks: false
    $name: Hook Chromium/CEF processes
    $description: Install the native-control hooks inside Chromium, CEF, Electron, and WebView2 processes. Off by default because the Windhawk 2.0 engine crashed (ntdll!RtlVirtualUnwind access violation in windhawk.dll) while unwinding Chromium stacks during hook installation and removal. Turn on only to experiment, then restart the target application.
  - themeGuardEnabled: false
    $name: Restore the custom theme after Windows resets it
    $description: Experimental. Windows can fall back to stock Aero after a Settings change, update, or sign-in. Bridge listens for visual-style registry changes and reapplies the selected theme file. No periodic polling. Disable before intentionally switching themes.
  - themeGuardThemePath: ""
    $name: Theme file for the guard
    $description: Full path to the .theme file to restore, for example C:\Windows\resources\Themes\Catppuccin - Mocha Night NA.theme. Leave blank to disable the guard.
    #! $format: filePath
    #! $showIf: {experiments.themeGuardEnabled: true}
  $name: Experiments
  $description: Unstable switches kept for testing and diagnosis. Leave them off unless you are chasing a specific problem.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <uxtheme.h>
#include <dwmapi.h>
#include <tlhelp32.h>
#include <gdiplus.h>
#include <shlwapi.h>
#include <windhawk_utils.h>
#if defined(_WIN64) && !defined(THEME_BRIDGE_CLASSIC_TEST)
#include <xamlom.h>
#include <ocidl.h>
#include <winrt/base.h>
#undef GetCurrentTime
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#endif
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef WM_DWMCOLORIZATIONCOLORCHANGED
#define WM_DWMCOLORIZATIONCOLORCHANGED 0x0320
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMWA_COLOR_DEFAULT
#define DWMWA_COLOR_DEFAULT 0xFFFFFFFF
#endif

std::atomic<bool> g_stopping{false};
std::mutex g_hookOperationsMutex;
// Runtime hooks activate separately so a failed batch cannot lose successful
// registrations or leave retry code using reclaimed, disabled trampolines.
template<class F>
bool InstallRuntimeHook(F target, F hook, F* original, bool& installed, bool apply = true) {
    if (installed) return true;
    if (!WindhawkUtils::SetFunctionHook(target, hook, original)) return false;
    if (apply && !Wh_ApplyHookOperations()) return false;
    installed = true;
    return true;
}
// In-flight hook bodies at unload time. Drained bounded in BeforeUninit.
std::atomic<int> g_hooksInFlight{0};
std::atomic<bool> g_hookDrainFailed{false};
struct HookGuard {
    HookGuard() { ++g_hooksInFlight; }
    ~HookGuard() { --g_hooksInFlight; }
};
UINT refreshMessage = 0;

void RetainModule() {
    HMODULE module;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                      reinterpret_cast<PCWSTR>(&RetainModule), &module);
}

// One walker for this process's windows. Callers differ only in what they do
// per window and whether descendants matter. EnumChildWindows already walks the
// whole subtree, so one pass reaches every descendant; recursing into each
// child would visit deep trees more than once.
struct OwnWindowVisit {
    void (*visit)(HWND, void*);
    void* data;
    bool descendants;
};

BOOL CALLBACK VisitChildWindow(HWND window, LPARAM param) {
    auto state = reinterpret_cast<OwnWindowVisit*>(param);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId()) state->visit(window, state->data);
    return TRUE;
}

BOOL CALLBACK VisitOwnWindow(HWND window, LPARAM param) {
    auto state = reinterpret_cast<OwnWindowVisit*>(param);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process != GetCurrentProcessId()) return TRUE;
    state->visit(window, state->data);
    if (state->descendants) EnumChildWindows(window, VisitChildWindow, param);
    return TRUE;
}

void ForEachOwnWindow(void (*visit)(HWND, void*), void* data, bool descendants) {
    OwnWindowVisit state{visit, data, descendants};
    EnumWindows(VisitOwnWindow, reinterpret_cast<LPARAM>(&state));
}

// No RDW_ERASE: the repair repaints on WM_PAINT. Forcing a background erase of
// every child adds work and flicker without changing colors. RDW_ALLCHILDREN
// was observed to miss some descendants — an installer page kept its stock
// colors after the parent was invalidated — so each window is invalidated on
// its own.
void InvalidateVisit(HWND window, void*) {
    RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE);
}

// Async repaint of our own windows. Called only when a repair that this
// process draws changed; unrelated applications must not be redrawn.
void InvalidateProcessWindows() {
    ForEachOwnWindow(InvalidateVisit, nullptr, true);
}

// "RRGGBB", with or without a leading '#'. Invalid input leaves *color alone.
bool ParseHexColor(PCWSTR text, COLORREF* color) {
    if (!text) return false;
    if (*text == L'#') ++text;
    unsigned value = 0;
    int digits = 0;
    for (; digits < 6 && text[digits]; ++digits) {
        wchar_t c = text[digits];
        int nibble;
        if (c >= L'0' && c <= L'9') nibble = c - L'0';
        else if (c >= L'a' && c <= L'f') nibble = c - L'a' + 10;
        else if (c >= L'A' && c <= L'F') nibble = c - L'A' + 10;
        else return false;
        value = (value << 4) | static_cast<unsigned>(nibble);
    }
    if (digits != 6 || text[digits]) return false;
    *color = RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
    return true;
}

// Caption colouring settings. Parsed once per read; the caption subsystem
// copies the snapshot on init and on every save.
struct TitlebarSettings {
    int mode = 0; // 0 off, 1 follow the Windows app theme, 2 always dark, 3 always light
    bool custom = false;
    COLORREF darkActive = DWMWA_COLOR_DEFAULT;
    COLORREF darkInactive = DWMWA_COLOR_DEFAULT;
    COLORREF lightActive = DWMWA_COLOR_DEFAULT;
    COLORREF lightInactive = DWMWA_COLOR_DEFAULT;
    bool operator==(const TitlebarSettings&) const = default;
};

TitlebarSettings ReadTitlebarSettings() {
    TitlebarSettings settings;
    auto mode = WindhawkUtils::StringSetting::make(L"titlebar.mode");
    PCWSTR modeValue = mode.get();
    if (modeValue && _wcsicmp(modeValue, L"auto") == 0) settings.mode = 1;
    else if (modeValue && _wcsicmp(modeValue, L"dark") == 0) settings.mode = 2;
    else if (modeValue && _wcsicmp(modeValue, L"light") == 0) settings.mode = 3;
    settings.custom = Wh_GetIntSetting(L"titlebar.customColours") != 0;
    auto parse = [](PCWSTR key) {
        auto text = WindhawkUtils::StringSetting::make(key);
        COLORREF color;
        return ParseHexColor(text.get(), &color) ? color : DWMWA_COLOR_DEFAULT;
    };
    settings.darkActive = parse(L"titlebar.darkActive");
    settings.darkInactive = parse(L"titlebar.darkInactive");
    settings.lightActive = parse(L"titlebar.lightActive");
    settings.lightInactive = parse(L"titlebar.lightInactive");
    return settings;
}

enum class Process { Other, Explorer, Winver, Settings };
Process g_process = Process::Other;

// Cached copy of the saved settings. Wh_ModSettingsChanged compares fresh
// values against this snapshot so ordinary tweaks apply live instead of
// forcing a full module reload in every injected process.
struct SettingsSnapshot {
    bool classic = true;
    int footerContrast = 0;
    TitlebarSettings titlebar;
    bool explorer = true;
    bool themeGuard = false;
    std::wstring themeGuardPath;
    bool respectCustom = true;
    bool panel = true;
    int contrast = 0;
    bool winver = true;
    std::wstring themePath;
};
SettingsSnapshot g_settingsCache;

SettingsSnapshot ReadSettings() {
    SettingsSnapshot fresh;
    fresh.classic = Wh_GetIntSetting(L"nativeControls.enabled") != 0;
    fresh.footerContrast = std::clamp(Wh_GetIntSetting(L"nativeControls.footerContrast"), -80, 80);
    fresh.titlebar = ReadTitlebarSettings();
    fresh.explorer = Wh_GetIntSetting(L"explorer.enabled") != 0;
    fresh.themeGuard = Wh_GetIntSetting(L"experiments.themeGuardEnabled") != 0;
    if (g_process == Process::Explorer)
        fresh.themeGuardPath = WindhawkUtils::StringSetting::make(L"experiments.themeGuardThemePath").get();
    fresh.respectCustom = Wh_GetIntSetting(L"explorer.preserveCustom") != 0;
    fresh.panel = Wh_GetIntSetting(L"controlPanel.enabled") != 0;
    fresh.contrast = std::clamp(Wh_GetIntSetting(L"controlPanel.contrastOffset"), -80, 80);
    fresh.winver = Wh_GetIntSetting(L"winver.enabled") != 0;
    if (g_process == Process::Winver)
        fresh.themePath = WindhawkUtils::StringSetting::make(L"winver.artworkPath").get();
    return fresh;
}

// Only Winver branding loads once at process init, so only artwork/enable
// changes inside winver.exe require a reload. All other tweaks apply live.
bool SettingsChangeNeedsReload(const SettingsSnapshot& oldSettings,
                               const SettingsSnapshot& fresh, bool isWinver) {
    if (!isWinver) return false;
    return oldSettings.winver != fresh.winver || oldSettings.themePath != fresh.themePath;
}

std::atomic<bool> highContrastValid{false};
std::atomic<bool> cachedHighContrast{false};
std::atomic<bool> highContrastCacheEnabled{false};
std::mutex highContrastMutex;

void RefreshHighContrast() {
    std::lock_guard lock(highContrastMutex);
    highContrastValid.store(false, std::memory_order_release);
}

bool HighContrast() {
    bool cache = highContrastCacheEnabled.load();
    if (cache && highContrastValid.load(std::memory_order_acquire))
        return cachedHighContrast.load(std::memory_order_relaxed);
    std::lock_guard lock(highContrastMutex);
    if (cache && highContrastValid.load(std::memory_order_acquire))
        return cachedHighContrast.load(std::memory_order_relaxed);
    HIGHCONTRASTW hc{sizeof(hc)};
    // A failed query is not cached: the next paint retries and the conservative
    // true answer must not stick for the process lifetime.
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0)) return true;
    bool enabled = (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
    if (cache) {
        cachedHighContrast.store(enabled, std::memory_order_relaxed);
        highContrastValid.store(true, std::memory_order_release);
    }
    return enabled;
}

namespace ClassicControls {
void InvalidateCommonDialogVisit(HWND window, void*) {
    HWND root = GetAncestor(window, GA_ROOT);
    wchar_t name[16]{};
    if (root && GetClassNameW(root, name, ARRAYSIZE(name)) && _wcsicmp(name, L"#32770") == 0)
        RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE);
}

// The footer colour only appears in classic dialogs. A slider save must not
// repaint every unrelated window in the process.
void InvalidateCommonDialogs() {
    ForEachOwnWindow(InvalidateCommonDialogVisit, nullptr, true);
}

using Proc = decltype(&DefWindowProcW);
using FrameProc = LRESULT(WINAPI*)(HWND, HWND, UINT, WPARAM, LPARAM);
Proc windowWOriginal, windowAOriginal, dialogWOriginal, dialogAOriginal;
FrameProc frameWOriginal, frameAOriginal;
LRESULT WINAPI FrameWHook(HWND, HWND, UINT, WPARAM, LPARAM);
LRESULT WINAPI FrameAHook(HWND, HWND, UINT, WPARAM, LPARAM);
#ifndef _WIN64
Proc nativeDialogWOriginal, nativeDialogAOriginal;
#endif
std::atomic<bool> active{false};
std::atomic<bool> hooksInstalled{false};
std::atomic<bool> frameHooksInstalled{false};

// Ink bridge state. See BridgeInk and the draw hooks below.
using DrawTextWFn = int(WINAPI*)(HDC, LPCWSTR, int, LPRECT, UINT);
using DrawTextExWFn = int(WINAPI*)(HDC, LPWSTR, int, LPRECT, UINT, LPDRAWTEXTPARAMS);
using TextOutWFn = BOOL(WINAPI*)(HDC, int, int, LPCWSTR, int);
using ExtTextOutWFn = BOOL(WINAPI*)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
DrawTextWFn drawTextWOriginal;
DrawTextExWFn drawTextExWOriginal;
TextOutWFn textOutWOriginal;
ExtTextOutWFn extTextOutWOriginal;
// The draw hooks exist only where a classic control asked for them or the
// process is a known installer host; most processes never install them.
std::atomic<bool> bridgeArmed{false};
std::atomic<bool> bridgeArmRequested{false};
std::atomic<bool> bridgeArmThreadRunning{false};

// Caption colouring state. titlebarConfig is written on init and on settings
// changes; titlebarOwned records exactly what Bridge set per root so a reset
// can restore DWM defaults.
struct TitlebarState {
    bool dark = false;
    COLORREF color = DWMWA_COLOR_DEFAULT;
    BOOL priorDark = FALSE;
    bool priorDarkKnown = false;
    bool yielded = false;
};
std::recursive_mutex titlebarMutex;
TitlebarSettings titlebarConfig;
std::unordered_map<HWND, TitlebarState> titlebarOwned;
std::atomic<int> appThemeDark{-1}; // -1 unknown, 0 light, 1 dark

double Luminance(COLORREF color) {
    auto channel = [](BYTE value) {
        double c = value / 255.0;
        return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * channel(GetRValue(color)) +
           0.7152 * channel(GetGValue(color)) + 0.0722 * channel(GetBValue(color));
}

double Contrast(COLORREF a, COLORREF b) {
    double x = Luminance(a), y = Luminance(b);
    return (std::max(x, y) + 0.05) / (std::min(x, y) + 0.05);
}

// The system colors are read on every text draw in every injected process, so
// they are cached and refreshed when Windows announces a color change. The
// message hooks see those messages; the draw hooks do not.
std::atomic<uint32_t> cachedWindowText{0};
std::atomic<uint32_t> cachedWindowColor{0};
std::atomic<bool> themeColorsValid{false};
std::atomic<uint32_t> themeColorsGeneration{0};
std::mutex themeColorsMutex;

void InvalidateThemeColors() {
    std::lock_guard lock(themeColorsMutex);
    themeColorsValid = false;
    ++themeColorsGeneration;
}

void RefreshThemeColors() {
    std::lock_guard lock(themeColorsMutex);
    cachedWindowText.store(GetSysColor(COLOR_WINDOWTEXT));
    cachedWindowColor.store(GetSysColor(COLOR_WINDOW));
    themeColorsGeneration.fetch_add(1, std::memory_order_relaxed);
    themeColorsValid.store(true);
}

COLORREF ThemeWindowText() {
    if (!themeColorsValid.load(std::memory_order_relaxed)) RefreshThemeColors();
    return cachedWindowText.load(std::memory_order_relaxed);
}

COLORREF ThemeWindowColor() {
    if (!themeColorsValid.load(std::memory_order_relaxed)) RefreshThemeColors();
    return cachedWindowColor.load(std::memory_order_relaxed);
}

// Shell, XAML-island, IME, menu, tool, and captionless windows manage their
// own chrome; theming them breaks the taskbar and Start menu. Classic dialogs
// and app windows keep WS_CAPTION and a stock class.
bool ShouldManageChrome(HWND root) {
    if ((GetWindowLongW(root, GWL_STYLE) & WS_CAPTION) != WS_CAPTION) return false;
    if (GetWindowLongW(root, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return false;
    wchar_t name[64]{};
    if (!GetClassNameW(root, name, ARRAYSIZE(name))) return false;
    constexpr PCWSTR skip[] = {L"Shell_TrayWnd", L"Progman", L"WorkerW",
        L"Windows.UI.Core.CoreWindow", L"XamlExplorerHostIslandWindow",
        L"Xaml_WindowedPopupClass", L"TopLevelWindowForOverflowXamlIsland",
        L"ApplicationFrameWindow", L"MSCTFIME UI", L"IME",
        L"tooltips_class32", L"#32768", L"SysShadow"};
    for (auto blocked : skip) if (_wcsicmp(name, blocked) == 0) return false;
    return true;
}

// Caption colouring without subclassing: DWM owns the state, Bridge only
// opts windows in and records whether it set a custom colour, so reset can
// restore DWM defaults. SetWindowTheme is deliberately not used: theming the
// subtree fights this mod's own content color repair (Run dialog Regression,
// 2.1.9). The DWM calls run inline on the window's own thread, so a disable
// can never be overtaken by a queued worker; the shared repair-body drain
// covers unload instead.
void ApplyTitlebarConfig(TitlebarSettings const& settings) {
    std::lock_guard lock(titlebarMutex);
    titlebarConfig = settings;
    appThemeDark = -1; // The next apply re-reads the Windows app mode.
}

bool EffectiveDarkMode(int mode) {
    if (mode == 2) return true;
    if (mode == 3) return false;
    if (mode != 1) return false;
    int cached = appThemeDark.load();
    if (cached < 0) {
        // AppsUseLightTheme is the Windows "app mode" switch.
        DWORD appsUseLight = 1, size = sizeof(appsUseLight);
        if (RegGetValueW(HKEY_CURRENT_USER,
                         L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                         L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr,
                         &appsUseLight, &size) != ERROR_SUCCESS)
            appsUseLight = 1; // Light: the stock Windows default.
        cached = appsUseLight == 0 ? 1 : 0;
        appThemeDark = cached;
    }
    return cached != 0;
}

bool TitlebarModeEnabled() {
    std::lock_guard lock(titlebarMutex);
    return titlebarConfig.mode != 0;
}

void ApplyTitlebar(HWND root, bool isActive) {
    std::lock_guard lock(titlebarMutex);
    if (g_stopping || !active || titlebarConfig.mode == 0 || HighContrast()) return;
    bool dark = EffectiveDarkMode(titlebarConfig.mode);
    COLORREF color = DWMWA_COLOR_DEFAULT;
    if (titlebarConfig.custom) {
        color = dark ? (isActive ? titlebarConfig.darkActive : titlebarConfig.darkInactive)
                     : (isActive ? titlebarConfig.lightActive : titlebarConfig.lightInactive);
    }
    auto it = titlebarOwned.find(root);
    if (it != titlebarOwned.end()) {
        if (it->second.yielded) return;
        BOOL currentDark;
        if (SUCCEEDED(DwmGetWindowAttribute(root, DWMWA_USE_IMMERSIVE_DARK_MODE,
                                            &currentDark, sizeof(currentDark))) &&
            currentDark != (it->second.dark ? TRUE : FALSE)) {
            it->second.yielded = true;
            return;
        }
    }
    if (it != titlebarOwned.end() && it->second.dark == dark && it->second.color == color)
        return; // Already in the desired state.
    BOOL priorDark = FALSE;
    bool priorDarkKnown = false;
    if (it == titlebarOwned.end()) {
        // Restore what the application had, not a hard-coded light caption.
        priorDarkKnown = SUCCEEDED(DwmGetWindowAttribute(
            root, DWMWA_USE_IMMERSIVE_DARK_MODE, &priorDark, sizeof(priorDark)));
    }
    BOOL darkFlag = dark ? TRUE : FALSE;
    if (FAILED(DwmSetWindowAttribute(root, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkFlag, sizeof(darkFlag))))
        return; // A failed apply retries on the next theme message.
    if (color == DWMWA_COLOR_DEFAULT) {
        if (it != titlebarOwned.end() && it->second.color != DWMWA_COLOR_DEFAULT) {
            COLORREF fallback = DWMWA_COLOR_DEFAULT;
            DwmSetWindowAttribute(root, DWMWA_CAPTION_COLOR, &fallback, sizeof(fallback));
        }
    } else if (FAILED(DwmSetWindowAttribute(root, DWMWA_CAPTION_COLOR, &color, sizeof(color)))) {
        color = DWMWA_COLOR_DEFAULT; // Keep the mode's standard caption instead.
    }
    TitlebarState state{dark, color};
    if (it != titlebarOwned.end()) {
        state.priorDark = it->second.priorDark;
        state.priorDarkKnown = it->second.priorDarkKnown;
    } else {
        state.priorDark = priorDark;
        state.priorDarkKnown = priorDarkKnown;
    }
    titlebarOwned[root] = state;
}

// A release only undoes a state Bridge still owns. If the application changed
// the dark flag after Bridge applied it, leave the caption alone.
void RestoreTitlebar(HWND root, TitlebarState const& state) {
    if (state.yielded) return;
    BOOL currentDark = FALSE;
    bool currentKnown = SUCCEEDED(DwmGetWindowAttribute(
        root, DWMWA_USE_IMMERSIVE_DARK_MODE, &currentDark, sizeof(currentDark)));
    if (currentKnown && currentDark != (state.dark ? TRUE : FALSE)) return;
    if (state.priorDarkKnown)
        DwmSetWindowAttribute(root, DWMWA_USE_IMMERSIVE_DARK_MODE,
                              &state.priorDark, sizeof(state.priorDark));
    if (state.color != DWMWA_COLOR_DEFAULT) {
        COLORREF fallback = DWMWA_COLOR_DEFAULT;
        DwmSetWindowAttribute(root, DWMWA_CAPTION_COLOR, &fallback, sizeof(fallback));
    }
}

void ReleaseTitlebar(HWND root) {
    TitlebarState state;
    bool owned = false;
    {
        std::lock_guard lock(titlebarMutex);
        auto it = titlebarOwned.find(root);
        if (it != titlebarOwned.end()) {
            owned = true;
            state = it->second;
            titlebarOwned.erase(it);
        }
    }
    if (owned) RestoreTitlebar(root, state);
}

void ForgetTitlebar(HWND root) {
    std::lock_guard lock(titlebarMutex);
    titlebarOwned.erase(root);
}

void ResetOwnedTitlebars() {
    std::vector<std::pair<HWND, TitlebarState>> roots;
    {
        std::lock_guard lock(titlebarMutex);
        roots.reserve(titlebarOwned.size());
        for (auto const& entry : titlebarOwned) roots.emplace_back(entry.first, entry.second);
        titlebarOwned.clear();
    }
    for (auto const& [root, state] : roots) {
        if (IsWindow(root)) RestoreTitlebar(root, state);
    }
    // Reentrant theme notifications observe an empty owned map and stop.
}

void ReapplyOwnedTitlebars() {
    if (HighContrast()) {
        ResetOwnedTitlebars();
        return;
    }
    std::vector<HWND> roots;
    {
        std::lock_guard lock(titlebarMutex);
        roots.reserve(titlebarOwned.size());
        for (auto const& entry : titlebarOwned) roots.push_back(entry.first);
    }
    HWND foreground = GetForegroundWindow();
    for (HWND root : roots) {
        if (!IsWindow(root)) {
            ForgetTitlebar(root);
            continue;
        }
        ApplyTitlebar(root, foreground == root);
    }
}

// Applies captions directly to the process's own top-level windows. This is
// deliberately not a synthetic WM_THEMECHANGED broadcast: injecting system
// messages into arbitrary windows makes them reinitialize theme state, which
// can stall or confuse applications for no benefit.
void ApplyTitlebarToWindow(HWND window, void*) {
    HWND root = GetAncestor(window, GA_ROOT);
    if (!root) root = window;
    if (ShouldManageChrome(root))
        ApplyTitlebar(root, GetForegroundWindow() == root);
}

void ApplyTitlebarsToExistingWindows() {
    ForEachOwnWindow(ApplyTitlebarToWindow, nullptr, false);
}

void TitlebarObserve(HWND window, UINT message, WPARAM wParam = 0) {
    if (message != WM_NCCREATE && message != WM_NCACTIVATE && message != WM_NCDESTROY &&
        message != WM_THEMECHANGED && message != WM_SYSCOLORCHANGE &&
        message != WM_DWMCOLORIZATIONCOLORCHANGED && message != WM_SETTINGCHANGE)
        return;
    HWND root = GetAncestor(window, GA_ROOT);
    if (!root) root = window;
    if (message == WM_NCDESTROY) { if (window == root) ForgetTitlebar(root); return; }
    if (message == WM_THEMECHANGED || message == WM_SYSCOLORCHANGE) {
        InvalidateThemeColors();
        RefreshHighContrast();
    }
    if (message == WM_SETTINGCHANGE) {
        // The Windows app mode may have switched; owned captions follow it.
        appThemeDark = -1;
        InvalidateThemeColors();
        RefreshHighContrast();
        ReapplyOwnedTitlebars();
        return;
    }
    if (!ShouldManageChrome(root)) { ReleaseTitlebar(root); return; }
    if (g_stopping || !active || !TitlebarModeEnabled() || HighContrast()) {
        ReleaseTitlebar(root);
        return;
    }
    if (message == WM_NCACTIVATE)
        ApplyTitlebar(root, wParam != 0);
    else
        ApplyTitlebar(root, GetForegroundWindow() == root);
}

enum class NsisRole { None, Header, Branding };

bool IsStatic(HWND window) {
    wchar_t name[64]{};
    return window && GetClassNameW(window, name, ARRAYSIZE(name)) &&
           _wcsicmp(name, L"Static") == 0;
}

bool IsNsisDialog(HWND parent) {
    if (!GetModuleHandleW(L"nsDialogs.dll") || GetAncestor(parent, GA_ROOT) != parent)
        return false;
    wchar_t name[64]{};
    return GetClassNameW(parent, name, ARRAYSIZE(name)) && _wcsicmp(name, L"#32770") == 0 &&
           IsStatic(GetDlgItem(parent, 1034)) && IsStatic(GetDlgItem(parent, 1037)) &&
           IsStatic(GetDlgItem(parent, 1038)) && IsStatic(GetDlgItem(parent, 1028));
}

bool DuplicateBranding(HWND window) {
    if (GetDlgCtrlID(window) != 1028 || !IsStatic(window) || IsWindowEnabled(window)) return false;
    HWND replacement = GetDlgItem(GetParent(window), 1256);
    if (!IsStatic(replacement) || !IsWindowVisible(replacement) || !IsWindowEnabled(replacement) ||
        SendMessageW(window, WM_GETFONT, 0, 0) != SendMessageW(replacement, WM_GETFONT, 0, 0)) return false;
    RECT oldRect{}, newRect{};
    if (!GetWindowRect(window, &oldRect) || !GetWindowRect(replacement, &newRect) ||
        !EqualRect(&oldRect, &newRect)) return false;
    wchar_t oldText[512]{}, newText[512]{};
    int oldLength = GetWindowTextW(window, oldText, ARRAYSIZE(oldText));
    int newLength = GetWindowTextW(replacement, newText, ARRAYSIZE(newText));
    if (oldLength == ARRAYSIZE(oldText) - 1 || newLength == ARRAYSIZE(newText) - 1) return false;
    while (oldLength && oldText[oldLength - 1] == L' ') oldText[--oldLength] = 0;
    while (newLength && newText[newLength - 1] == L' ') newText[--newLength] = 0;
    return oldLength && wcscmp(oldText, newText) == 0;
}

NsisRole GetNsisRole(HWND parent, HWND child, bool* duplicate = nullptr) {
    int id = GetDlgCtrlID(child);
    if (id != 1034 && id != 1037 && id != 1038 && id != 1039 && id != 1028 && id != 1256)
        return NsisRole::None;
    // shortcut: recognize the observed nsDialogs/MUI layout; extend only after inspecting another NSIS layout.
    if (!IsNsisDialog(parent) ||
        !IsStatic(child) || GetParent(child) != parent) return NsisRole::None;
    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(child, GWL_STYLE));
    DWORD type = style & SS_TYPEMASK;
    if (type != SS_LEFT && (id != 1039 || type != SS_ICON)) return NsisRole::None;
    if (id == 1028 && DuplicateBranding(child)) {
        if (duplicate) *duplicate = true;
        return NsisRole::None;
    }
    return id == 1028 || id == 1256 ? NsisRole::Branding : NsisRole::Header;
}

// The background a control will really paint: a real solid brush, the system
// color pseudo brush (HBRUSH)(COLOR_x + 1), or the stock white brush User32
// substitutes for a static whose parent answered NULL. False when the answer
// is no solid brush at all (hollow, hatched, pattern).
bool NegotiatedBackground(LRESULT answer, HDC dc, COLORREF* background) {
    ULONG_PTR value = static_cast<ULONG_PTR>(answer);
    if (!value) {
        *background = RGB(255, 255, 255);
        return true;
    }
    // System color pseudo handles are small integers; real GDI handles are
    // pointers. COLOR_MENUBAR (30) is the last system color index.
    constexpr ULONG_PTR kLastSystemColor = 30;
    if (value <= kLastSystemColor + 1) {
        *background = GetSysColor(static_cast<int>(value) - 1);
        return true;
    }
    auto brush = reinterpret_cast<HBRUSH>(answer);
    LOGBRUSH info{};
    if (!GetObjectW(brush, sizeof(info), &info) || info.lbStyle != BS_SOLID) return false;
    *background = brush == GetStockObject(DC_BRUSH) ? GetDCBrushColor(dc) : info.lbColor;
    return true;
}

// Applications that draw their own hard-coded light artwork (WiX/MSI and
// Inno-style installers are the observed cases) still take their ink from the
// system, so a dark classic scheme paints light text on a white page. The
// artwork cannot be recolored, and the pair is unreadable, so swap the ink for
// the theme's dark surface color. Only unreadable pairs are touched.
COLORREF BridgeInk(COLORREF color, COLORREF background) {
    if (color != ThemeWindowText()) return color;
    if (Contrast(background, color) >= 4.5) return color;
    COLORREF ink = ThemeWindowColor();
    return Contrast(background, ink) >= 4.5 ? ink : color;
}

// Controls that paint their own face choose their ink to match it; a sample
// taken during their paint can catch the surface before the face is drawn.
// They are never bridged.
bool SelfPaintedControl(HDC dc) {
    HWND window = WindowFromDC(dc);
    if (!window) return false;
    wchar_t name[64]{};
    if (!GetClassNameW(window, name, ARRAYSIZE(name))) return false;
    constexpr PCWSTR skip[] = {L"Button", L"ComboBox", L"Edit", L"ListBox"};
    for (auto blocked : skip)
        if (_wcsicmp(name, blocked) == 0) return true;
    return false;
}

// The ink can only be judged against the surface it lands on. The DC's
// declared background is not reliable — themed controls leave it at the stock
// white while their theme paints a dark face — so the pixel under the text
// origin is sampled instead; it is already painted when text is drawn.
// Returns CLR_INVALID when the ink needs no bridge.
COLORREF BridgedDrawInk(HDC dc, int x, int y) {
    COLORREF ink = GetTextColor(dc);
    if (ink != ThemeWindowText()) return CLR_INVALID;
    // High contrast owns its colors; the documented promise is that it stays
    // untouched.
    if (HighContrast()) return CLR_INVALID;
    // The pixel read is the expensive part; run it only where a light ink can
    // plausibly meet a light surface.
    COLORREF declared = GetBkColor(dc);
    if (Contrast(declared, ink) >= 4.5) return CLR_INVALID;
    if (SelfPaintedControl(dc)) return CLR_INVALID;
    COLORREF surface = GetPixel(dc, x, y);
    if (surface == CLR_INVALID) return CLR_INVALID;
    COLORREF bridged = BridgeInk(ink, surface);
    return bridged == ink ? CLR_INVALID : bridged;
}

// Draw hooks: swap the ink for the duration of one call when it would land
// unreadable, then restore it so the application keeps its own DC state.
struct DrawInkScope {
    HDC dc = nullptr;
    COLORREF restore = CLR_INVALID;

    void Apply(HDC target, COLORREF bridged) {
        if (bridged == CLR_INVALID) return;
        dc = target;
        restore = GetTextColor(target);
        SetTextColor(target, bridged);
    }
    ~DrawInkScope() {
        if (dc) SetTextColor(dc, restore);
    }
};

int WINAPI DrawTextWHook(HDC dc, LPCWSTR text, int count, LPRECT rect, UINT flags) {
    HookGuard guard;
    DrawInkScope scope;
    if (!g_stopping && active && text && count != 0 && *text && rect && !(flags & DT_CALCRECT))
        scope.Apply(dc, BridgedDrawInk(dc, rect->left + 1, rect->top + 1));
    return drawTextWOriginal(dc, text, count, rect, flags);
}

int WINAPI DrawTextExWHook(HDC dc, LPWSTR text, int count, LPRECT rect, UINT flags,
                           LPDRAWTEXTPARAMS parameters) {
    HookGuard guard;
    DrawInkScope scope;
    if (!g_stopping && active && text && count != 0 && *text && rect && !(flags & DT_CALCRECT))
        scope.Apply(dc, BridgedDrawInk(dc, rect->left + 1, rect->top + 1));
    return drawTextExWOriginal(dc, text, count, rect, flags, parameters);
}

BOOL WINAPI TextOutWHook(HDC dc, int x, int y, LPCWSTR text, int count) {
    HookGuard guard;
    DrawInkScope scope;
    if (!g_stopping && active && text && count > 0)
        scope.Apply(dc, BridgedDrawInk(dc, x + 1, y + 1));
    return textOutWOriginal(dc, x, y, text, count);
}

// When ETO_OPAQUE is set with a rectangle, GDI fills that rectangle with the
// DC's background color before drawing the glyphs, so the surface under the
// text is GetBkColor(dc), not whatever pixel was on screen before the call.
COLORREF BridgedExtTextInk(HDC dc, int x, int y, UINT options, const RECT* rect) {
    if (rect && (options & ETO_OPAQUE)) {
        COLORREF ink = GetTextColor(dc);
        if (ink != ThemeWindowText() || HighContrast() || SelfPaintedControl(dc))
            return CLR_INVALID;
        COLORREF bridged = BridgeInk(ink, GetBkColor(dc));
        return bridged == ink ? CLR_INVALID : bridged;
    }
    int sampleX = x + 1, sampleY = y + 1;
    if (rect && (options & ETO_CLIPPED)) {
        sampleX = rect->left + 1;
        sampleY = rect->top + 1;
    }
    return BridgedDrawInk(dc, sampleX, sampleY);
}

BOOL WINAPI ExtTextOutWHook(HDC dc, int x, int y, UINT options, const RECT* rect,
                            LPCWSTR text, UINT count, const INT* dx) {
    HookGuard guard;
    DrawInkScope scope;
    if (!g_stopping && active && text && count > 0)
        scope.Apply(dc, BridgedExtTextInk(dc, x, y, options, rect));
    return extTextOutWOriginal(dc, x, y, options, rect, text, count, dx);
}

// What the parent's brush looked like when a repair inspected it. The arming
// check reuses this instead of reading the same brush a second time.
enum class AnswerShape { Unknown, Solid, NonSolid };

LRESULT RepairWhiteBox(HDC dc, LRESULT answer, COLORREF background, COLORREF text,
                       bool allowBlackInk, AnswerShape* shape = nullptr);

LRESULT RepairNsisColor(NsisRole role, HDC dc, LRESULT answer,
                       COLORREF background, COLORREF text, AnswerShape* shape = nullptr) {
    if (role == NsisRole::None || !dc || Contrast(background, text) < 4.5)
        return answer;
    COLORREF currentText = GetTextColor(dc);
    LOGBRUSH info{};
    auto brush = reinterpret_cast<HBRUSH>(answer);
    bool known = GetObjectW(brush, sizeof(info), &info) != 0;
    if (shape) *shape = known && info.lbStyle == BS_SOLID ? AnswerShape::Solid : AnswerShape::NonSolid;
    if (role == NsisRole::Branding) {
        if (!known) return answer;
        // NSIS /BRANDING can use button-face ink with a hollow brush and opaque text background.
        if (currentText != RGB(0, 0, 0) && currentText != GetSysColor(COLOR_BTNFACE)) return answer;
        if (info.lbStyle == BS_HOLLOW && Contrast(background, currentText) < 4.5) {
            SetTextColor(dc, text);
            if (GetBkMode(dc) == OPAQUE) SetBkColor(dc, background);
        }
        return answer;
    }
    if (currentText != RGB(0, 0, 0) && currentText != text) return answer;
    return RepairWhiteBox(dc, answer, background, text, true, shape);
}

bool Eligible(UINT message, HWND child) {
    if (!child || !IsWindowEnabled(child)) return false;
    wchar_t name[64]{};
    if (!GetClassNameW(child, name, ARRAYSIZE(name))) return false;
    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(child, GWL_STYLE));
    if (_wcsicmp(name, L"Static") == 0 && message == WM_CTLCOLORSTATIC) {
        DWORD type = style & SS_TYPEMASK;
        return type == SS_LEFT || type == SS_CENTER || type == SS_RIGHT ||
               type == SS_SIMPLE || type == SS_LEFTNOWORDWRAP;
    }
    if (_wcsicmp(name, L"Edit") == 0)
        return message == WM_CTLCOLOREDIT || message == WM_CTLCOLORSTATIC;
    if (_wcsicmp(name, L"ListBox") == 0)
        return message == WM_CTLCOLORLISTBOX &&
               !(style & (LBS_OWNERDRAWFIXED | LBS_OWNERDRAWVARIABLE));
    if (_wcsicmp(name, L"Button") == 0 && message == WM_CTLCOLORBTN) {
        DWORD type = style & BS_TYPEMASK;
        return !(style & BS_PUSHLIKE) &&
               (type == BS_CHECKBOX || type == BS_AUTOCHECKBOX ||
                type == BS_RADIOBUTTON || type == BS_AUTORADIOBUTTON ||
                type == BS_3STATE || type == BS_AUTO3STATE);
    }
    return false;
}

// One rule for the stock near-white box the theme cannot read: the box is
// near-white, the ink belongs to the theme (or is the black NSIS header ink),
// and the theme pair is readable. The generic control path and the NSIS header
// path both use it, so the rule cannot drift between them.
LRESULT RepairWhiteBox(HDC dc, LRESULT answer, COLORREF background, COLORREF text,
                       bool allowBlackInk, AnswerShape* shape) {
    COLORREF current = GetTextColor(dc);
    if (current != text && !(allowBlackInk && current == RGB(0, 0, 0))) return answer;
    COLORREF actual;
    if (!NegotiatedBackground(answer, dc, &actual)) {
        if (shape) *shape = AnswerShape::NonSolid;
        return answer;
    }
    if (shape) *shape = AnswerShape::Solid;
    int hi = std::max({GetRValue(actual), GetGValue(actual), GetBValue(actual)});
    int lo = std::min({GetRValue(actual), GetGValue(actual), GetBValue(actual)});
    if (hi - lo > 2 || lo < 240 || Contrast(actual, text) >= 4.5 ||
        Contrast(background, text) < 4.5) return answer;
    HBRUSH replacement = GetSysColorBrush(COLOR_WINDOW);
    if (!replacement) return answer;
    SetBkColor(dc, background);
    SetTextColor(dc, text);
    return reinterpret_cast<LRESULT>(replacement);
}

LRESULT RepairColor(UINT message, HWND child, HDC dc, LRESULT answer,
                    COLORREF background, COLORREF text, AnswerShape* shape = nullptr) {
    if (!dc || !Eligible(message, child)) return answer;
    return RepairWhiteBox(dc, answer, background, text, false, shape);
}

// A window that painted before the hooks were ready keeps its stock colors:
// a static paints only when invalidated, so nothing re-runs the negotiation on
// it. Repaint the process once a first window exists, and again a second later
// for pages created during startup. Later windows paint correctly on their
// own. Once per process; the thread is tracked so unload can wait for it.
std::atomic<bool> firstRepaintScheduled{false};
std::atomic<bool> repaintThreadRunning{false};

struct ProcessWindowSearch {
    DWORD process;
    bool found;
};

BOOL CALLBACK FindProcessWindow(HWND window, LPARAM data) {
    auto state = reinterpret_cast<ProcessWindowSearch*>(data);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process != state->process) return TRUE;
    state->found = true;
    return FALSE;
}

bool ProcessHasWindows() {
    ProcessWindowSearch state{GetCurrentProcessId(), false};
    EnumWindows(FindProcessWindow, reinterpret_cast<LPARAM>(&state));
    return state.found;
}

bool InstallerHost();

DWORD WINAPI FirstRepaintThread(LPVOID) {
    // Installers can extract for a while before showing a window; wait for one,
    // bounded to roughly the unload drain. Ordinary processes create their
    // window promptly; the second shot below still catches a late one.
    const int attempts = InstallerHost() ? 10 : 1;
    for (int i = 0; i < attempts && !g_stopping && !ProcessHasWindows(); ++i) Sleep(200);
    for (int shot = 0; shot < 2 && !g_stopping && active; ++shot) {
        HookGuard guard;
        if (g_stopping || !active) break;
        InvalidateProcessWindows();
        Sleep(1000);
    }
    repaintThreadRunning = false;
    return 0;
}

void ScheduleFirstRepaint() {
    bool expected = false;
    if (!firstRepaintScheduled.compare_exchange_strong(expected, true)) return;
    repaintThreadRunning = true;
    HANDLE thread = CreateThread(nullptr, 0, FirstRepaintThread, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else {
        repaintThreadRunning = false;
        firstRepaintScheduled = false;
    }
}

// The verified duplicate NSIS label is hidden instead of intercepted while it
// paints: a state change needs no Static class procedure. Hidden windows are
// tracked so a disable or unload can restore them.
std::mutex hiddenDuplicatesMutex;
std::vector<HWND> hiddenDuplicates;

void HideDuplicate(HWND window) {
    if (!window || !IsWindowVisible(window)) return;
    {
        std::lock_guard lock(hiddenDuplicatesMutex);
        if (std::find(hiddenDuplicates.begin(), hiddenDuplicates.end(), window) != hiddenDuplicates.end())
            return;
        hiddenDuplicates.push_back(window);
    }
    // ShowWindow sends WM_SHOWWINDOW. Do not hold the list lock while an
    // application can synchronously re-enter a color message.
    ShowWindow(window, SW_HIDE);
}

void RestoreHiddenDuplicates() {
    std::vector<HWND> windows;
    {
        std::lock_guard lock(hiddenDuplicatesMutex);
        windows.swap(hiddenDuplicates);
    }
    for (HWND window : windows) {
        // Window handles are reused. Only the label this mod hid — same process,
        // still a Static with id 1028 — may be shown again; a destroyed page can
        // leave a handle that now belongs to something else entirely.
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process != GetCurrentProcessId() || !IsStatic(window) ||
            GetDlgCtrlID(window) != 1028) continue;
        ShowWindow(window, SW_SHOWNA);
    }
}

// The draw hooks run on every text draw, and only artwork-based installers need
// them. They are installed after a classic control shows one of the states the
// bridge exists for, or at startup inside a known installer host. Installing
// happens on a thread: the engine patches code while applying hook operations,
// which must not run inside a hook body.
// Returns true when the hooks were installed.
bool bridgeHooksInstalled[4]{};
bool ArmBridgeHooks() {
    std::lock_guard lock(g_hookOperationsMutex);
    if (g_stopping) return false;
    if (InstallRuntimeHook(DrawTextW, DrawTextWHook, &drawTextWOriginal, bridgeHooksInstalled[0]) &&
        InstallRuntimeHook(DrawTextExW, DrawTextExWHook, &drawTextExWOriginal, bridgeHooksInstalled[1]) &&
        InstallRuntimeHook(TextOutW, TextOutWHook, &textOutWOriginal, bridgeHooksInstalled[2]) &&
        InstallRuntimeHook(ExtTextOutW, ExtTextOutWHook, &extTextOutWOriginal, bridgeHooksInstalled[3])) {
        bridgeArmed = true;
        Wh_Log(L"Ink bridge armed");
        return true;
    }
    Wh_Log(L"Ink bridge hook set incomplete");
    return false;
}

DWORD WINAPI BridgeArmThread(LPVOID) {
    HookGuard guard;
    Sleep(50); // Let the negotiating paint return before patching text functions.
    if (!g_stopping) {
        if (!ArmBridgeHooks() && !g_stopping) {
            // One retry covers a transient failure such as a conflicting
            // installation running at the same moment.
            // shortcut: two attempts only; a host that still blocks hooks stays
            // stock until the process restarts.
            Sleep(1000);
            if (!g_stopping) ArmBridgeHooks();
        }
        // A page may have painted before the hooks existed; repaint once so the
        // bridge sees it. Same shape as the install-time repaint.
        InvalidateProcessWindows();
    }
    bridgeArmThreadRunning = false;
    return 0;
}

void RequestBridgeArm() {
    bool expected = false;
    if (!bridgeArmRequested.compare_exchange_strong(expected, true)) return;
    bridgeArmThreadRunning = true;
    HANDLE thread = CreateThread(nullptr, 0, BridgeArmThread, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else {
        bridgeArmThreadRunning = false;
        bridgeArmRequested = false;
    }
}

// A repaired white box, or a static whose parent answers with no solid brush
// (the artwork-page shape): the two states the ink bridge exists for. Runs on
// color messages only until the hooks are armed, then costs one atomic read.
void ConsiderBridgeArm(LRESULT answer, LRESULT repaired, HDC dc, AnswerShape shape) {
    if (bridgeArmed.load(std::memory_order_relaxed)) return;
    if (repaired != answer || shape == AnswerShape::NonSolid) {
        RequestBridgeArm();
        return;
    }
    // Only when no repair inspected the brush (a control with custom ink) is the
    // read repeated here.
    if (shape != AnswerShape::Unknown) return;
    COLORREF background = 0;
    if (!NegotiatedBackground(answer, dc, &background)) RequestBridgeArm();
}

// Installer hosts where the bridge is needed before the first negotiation:
// msiexec hosts WiX/MSI UI, NSIS and Burn bundles load their UI library early,
// and Inno/NSIS setups name themselves setup/install.
// shortcut: name/module heuristic; extend after observing another installer.
bool InstallerHost() {
    wchar_t path[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) return false;
    auto name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (_wcsicmp(name, L"msiexec.exe") == 0 || GetModuleHandleW(L"msi.dll")) return true;
    if (GetModuleHandleW(L"nsDialogs.dll") || GetModuleHandleW(L"wixstdba.dll")) return true;
    return wcsstr(name, L"setup") || wcsstr(name, L"install") || wcsstr(name, L"unins");
}

// MDI frame windows (Event Viewer, Device Manager, mmc) never route caption
// messages through DefWindowProc. The frame procedure is hooked only while
// caption colouring is on, so the default configuration never touches it.
bool frameHookParts[2]{};
void EnsureFrameHooks(bool applyHooks = true) {
    // Init-time registration runs before workers exist; settings-time init is
    // already inside the hook-operation lock.
    std::unique_lock lock(g_hookOperationsMutex, std::defer_lock);
    if (applyHooks) lock.lock();
    if (g_stopping) return;
    if (frameHooksInstalled || !active) return;
    if (InstallRuntimeHook(DefFrameProcW, FrameWHook, &frameWOriginal, frameHookParts[0], applyHooks) &&
        InstallRuntimeHook(DefFrameProcA, FrameAHook, &frameAOriginal, frameHookParts[1], applyHooks)) {
        frameHooksInstalled = true;
    } else {
        Wh_Log(L"MDI frame caption hooks unavailable; frame windows keep standard captions");
    }
}

LRESULT Repair(HWND parent, UINT message, WPARAM wParam, LPARAM lParam, LRESULT answer) {
    HookGuard guard;
    if (g_stopping || !active || message < WM_CTLCOLOREDIT ||
        message > WM_CTLCOLORSTATIC || message == WM_CTLCOLORDLG ||
        message == WM_CTLCOLORSCROLLBAR) return answer;
    HWND child = reinterpret_cast<HWND>(lParam);
    if (GetParent(child) != parent || HighContrast()) return answer;
    HDC dc = reinterpret_cast<HDC>(wParam);
    if (message == WM_CTLCOLORSTATIC) {
        bool duplicate = false;
        NsisRole role = GetNsisRole(parent, child, &duplicate);
        if (duplicate) {
            HideDuplicate(child);
            return answer;
        }
        if (role != NsisRole::None) {
            AnswerShape shape = AnswerShape::Unknown;
            LRESULT repaired = RepairNsisColor(role, dc, answer, ThemeWindowColor(),
                                               ThemeWindowText(), &shape);
            ConsiderBridgeArm(answer, repaired, dc, shape);
            return repaired;
        }
    }
    AnswerShape shape = AnswerShape::Unknown;
    LRESULT repaired = RepairColor(message, child, dc, answer, ThemeWindowColor(), ThemeWindowText(), &shape);
    ConsiderBridgeArm(answer, repaired, dc, shape);
    return repaired;
}

LRESULT RunProcHook(Proc original, HWND h, UINT m, WPARAM w, LPARAM l) {
    HookGuard guard;
    LRESULT result = original(h, m, w, l);
    // Observe after the original so WM_NCCREATE has completed and DWM
    // accepts the caption attributes on the real window.
    TitlebarObserve(h, m, w);
    return Repair(h, m, w, l, result);
}

LRESULT WINAPI WindowWHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(windowWOriginal, h, m, w, l);
}
LRESULT WINAPI WindowAHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(windowAOriginal, h, m, w, l);
}
LRESULT WINAPI DialogWHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(dialogWOriginal, h, m, w, l);
}
LRESULT WINAPI DialogAHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(dialogAOriginal, h, m, w, l);
}
LRESULT WINAPI FrameWHook(HWND h, HWND mdi, UINT m, WPARAM w, LPARAM l) {
    HookGuard guard;
    LRESULT result = frameWOriginal(h, mdi, m, w, l);
    TitlebarObserve(h, m, w);
    return result;
}
LRESULT WINAPI FrameAHook(HWND h, HWND mdi, UINT m, WPARAM w, LPARAM l) {
    HookGuard guard;
    LRESULT result = frameAOriginal(h, mdi, m, w, l);
    TitlebarObserve(h, m, w);
    return result;
}

#ifndef _WIN64
Proc DialogProcedure(bool unicode) {
    HWND window = unicode ?
        CreateWindowExW(0, L"#32770", L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr) :
        CreateWindowExA(0, "#32770", "", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, nullptr, nullptr);
    if (!window) return nullptr;
    auto procedure = reinterpret_cast<Proc>(unicode ?
        GetWindowLongPtrW(window, GWLP_WNDPROC) : GetWindowLongPtrA(window, GWLP_WNDPROC));
    DestroyWindow(window);
    HMODULE owner = nullptr;
    // A procedure value can be an opaque handle or another mod's callback.
    // Dialog procedures live in user32, or in ntdll for WOW64 wrappers.
    if (!procedure || !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<PCWSTR>(procedure), &owner) ||
        (owner != GetModuleHandleW(L"user32.dll") && owner != GetModuleHandleW(L"ntdll.dll")))
        return nullptr;
    MEMORY_BASIC_INFORMATION memory{};
    constexpr DWORD executable = PAGE_EXECUTE | PAGE_EXECUTE_READ |
                                 PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!VirtualQuery(reinterpret_cast<void*>(procedure), &memory, sizeof(memory)) ||
        memory.State != MEM_COMMIT || (memory.Protect & PAGE_GUARD) ||
        !(memory.Protect & executable)) return nullptr;
    return procedure;
}

LRESULT WINAPI NativeDialogWHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(nativeDialogWOriginal, h, m, w, l);
}
LRESULT WINAPI NativeDialogAHook(HWND h, UINT m, WPARAM w, LPARAM l) {
    return RunProcHook(nativeDialogAOriginal, h, m, w, l);
}
#endif

// comdlg32 answers its dark-mode WM_CTLCOLOR* messages with a fixed white on
// #383838 pair that ignores the theme, and those messages never reach
// DefDlgProc. Only that exact pair, only from comdlg32, and only while the
// theme supplies dark content colors: a light theme keeps Windows' own dark
// palette untouched, because a light footer inside a dark dialog would be a
// new mismatch. The replacement colors always come from GetSysColor.
// Stock dialogs paint the footer band with the dialog face colour, one step
// away from the COLOR_WINDOW body; keep that relationship instead of
// flattening the dialog, and let the footer slider shift it.
// shortcut: matches the two literals plus the comdlg32 stack frame, not the
// call sites; extend if another comdlg32 surface starts using the same pair.
bool ThemeCommonDialogPair(COLORREF windowColor, bool highContrast) {
    return !highContrast && Luminance(windowColor) < 0.5;
}

COLORREF ShiftColor(COLORREF color, int delta) {
    return RGB(std::clamp(static_cast<int>(GetRValue(color)) + delta, 0, 255),
               std::clamp(static_cast<int>(GetGValue(color)) + delta, 0, 255),
               std::clamp(static_cast<int>(GetBValue(color)) + delta, 0, 255));
}

COLORREF CommonDialogFooterColor() {
    return ShiftColor(GetSysColor(COLOR_3DFACE),
        std::clamp(Wh_GetIntSetting(L"nativeControls.footerContrast"), -80, 80));
}

bool CalledFromComDlg32() {
    HMODULE comdlg32 = GetModuleHandleW(L"comdlg32.dll");
    if (!comdlg32) return false;
    void* frames[8];
    USHORT count = RtlCaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < count; ++i) {
        HMODULE owner = nullptr;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<PCWSTR>(frames[i]), &owner) && owner == comdlg32)
            return true;
    }
    return false;
}

bool CommonDialogRepairFor(bool calledFromComDlg32) {
    return active.load() &&
           ThemeCommonDialogPair(ThemeWindowColor(), HighContrast()) &&
           calledFromComDlg32;
}

bool CommonDialogRepair() {
    return CommonDialogRepairFor(CalledFromComDlg32());
}

using SetBkColorFn = COLORREF(WINAPI*)(HDC, COLORREF);
using CreateSolidBrushFn = HBRUSH(WINAPI*)(COLORREF);
SetBkColorFn setBkColorOriginal;
CreateSolidBrushFn createSolidBrushOriginal;

COLORREF WINAPI SetBkColorHook(HDC dc, COLORREF color) {
    HookGuard guard;
    if (color == RGB(0x38, 0x38, 0x38) && CommonDialogRepair()) {
        // comdlg32 sets the matching white ink immediately before the paper.
        SetTextColor(dc, GetSysColor(COLOR_BTNTEXT));
        color = CommonDialogFooterColor();
    }
    return setBkColorOriginal(dc, color);
}

HBRUSH WINAPI CreateSolidBrushHook(COLORREF color) {
    HookGuard guard;
    if (color == RGB(0x38, 0x38, 0x38) && CommonDialogRepair())
        color = CommonDialogFooterColor();
    return createSolidBrushOriginal(color);
}

bool Initialize() {
    // Wh_ModInit caches the settings before this runs; tests set the config
    // directly through ApplyTitlebarConfig.
    ApplyTitlebarConfig(g_settingsCache.titlebar);
    // A retained module can be re-enabled in the same process after a teardown
    // timeout. The engine removes every hook on disable, so per-load state must
    // not claim that the old hooks are still current, while any still-running
    // worker thread keeps its running flag for the unload drain.
    active = false;
    hooksInstalled = false;
    frameHooksInstalled = false;
    std::fill(std::begin(frameHookParts), std::end(frameHookParts), false);
    highContrastCacheEnabled = false;
    RefreshHighContrast();
    RestoreHiddenDuplicates();
    if (!Wh_GetIntSetting(L"nativeControls.enabled")) return false;
    if (!repaintThreadRunning) firstRepaintScheduled = false;
    if (!bridgeArmThreadRunning) {
        bridgeArmed = false;
        bridgeArmRequested = false;
        std::fill(std::begin(bridgeHooksInstalled), std::end(bridgeHooksInstalled), false);
    }
#ifndef _WIN64
    // WOW64's exports can be NTDLL wrappers, not the procedure User32 dispatches.
    Proc nativeW = DialogProcedure(true), nativeA = DialogProcedure(false);
#endif
    bool success = WindhawkUtils::SetFunctionHook(DefWindowProcW, WindowWHook, &windowWOriginal) &&
        WindhawkUtils::SetFunctionHook(DefWindowProcA, WindowAHook, &windowAOriginal) &&
        WindhawkUtils::SetFunctionHook(DefDlgProcW, DialogWHook, &dialogWOriginal) &&
        WindhawkUtils::SetFunctionHook(DefDlgProcA, DialogAHook, &dialogAOriginal) &&
        WindhawkUtils::SetFunctionHook(SetBkColor, SetBkColorHook, &setBkColorOriginal) &&
        WindhawkUtils::SetFunctionHook(CreateSolidBrush, CreateSolidBrushHook, &createSolidBrushOriginal);
#ifndef _WIN64
    success = success && nativeW && nativeA;
    if (success && nativeW != DefDlgProcW && nativeW != DefDlgProcA)
        success = WindhawkUtils::SetFunctionHook(nativeW, NativeDialogWHook, &nativeDialogWOriginal);
    if (success && nativeA != nativeW && nativeA != DefDlgProcW && nativeA != DefDlgProcA)
        success = WindhawkUtils::SetFunctionHook(nativeA, NativeDialogAHook, &nativeDialogAOriginal);
#endif
    active = success;
    hooksInstalled = success;
    // Only the complete native hook set observes all cache-invalidating messages.
    highContrastCacheEnabled = success;
    if (!success) Wh_Log(L"Native color hooks unavailable; preserving original colors");
    if (success) {
        if (TitlebarModeEnabled()) EnsureFrameHooks(false);
        InvalidateProcessWindows();
    }
    return success;
}
} // namespace ClassicControls

// Chromium/CEF processes (Spotify, browsers, Electron apps, WebView2 hosts)
// have no classic UI to repair; the only classic surface there is the system
// file dialog. They are skipped entirely because the Windhawk 2.0 engine
// crashed while unwinding their stacks during hook (un)installation
// (ntdll!RtlVirtualUnwind -> windhawk.dll, reproducible with this mod's
// hooks). No hooks installed means the engine never touches those stacks.
// The Experiments setting can re-enable hooking there for testing. Kept
// outside the test guard so the gate stays covered by the regression test.
// shortcut: the marker modules are sampled once at Wh_ModInit; a libcef loaded
// after injection is not detected. Upgrade to a loader notification only if a
// late-loading host is observed.
bool ChromiumProcess() {
    constexpr PCWSTR markers[] = {L"libcef.dll", L"chrome_elf.dll",
                                  L"vk_swiftshader.dll", L"EmbeddedBrowserWebView.dll"};
    for (auto marker : markers)
        if (GetModuleHandleW(marker)) return true;
    return false;
}

#if defined(_WIN64) && !defined(THEME_BRIDGE_CLASSIC_TEST)
namespace mux = winrt::Microsoft::UI::Xaml;
namespace controls = winrt::Microsoft::UI::Xaml::Controls;
namespace media = winrt::Microsoft::UI::Xaml::Media;
namespace wf = winrt::Windows::Foundation;

std::atomic<bool> g_explorerEnabled{false};
std::atomic<bool> g_respectCustom{true};
HANDLE g_stopEvent;
HANDLE g_worker;

namespace Branding {
using LoadImageFn = HANDLE(WINAPI*)(PCWSTR, PCWSTR, UINT, int, int, UINT);
LoadImageFn original;
HMODULE resources;
HMODULE library;
ULONG_PTR gdiplus;

std::wstring ThemePath() {
    // Explicit artwork override first. Otherwise follow Resource Redirect's
    // active pack, so its Basebrd rules keep working through their normal
    // pipeline; Bridge only intercepts the loader call RR cannot reach.
    auto specified = WindhawkUtils::StringSetting::make(L"winver.artworkPath");
    if (*specified) return specified.get();
    constexpr PCWSTR key = L"SOFTWARE\\Windhawk\\Engine\\Mods\\icon-resource-redirect\\Settings";
    DWORD bytes = 0;
    constexpr DWORD flags = RRF_RT_REG_SZ | RRF_SUBKEY_WOW6464KEY;
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"themePaths[0]", flags, nullptr,
                     nullptr, &bytes) != ERROR_SUCCESS || bytes < 2 || bytes > 65536)
        return {};
    std::wstring value(bytes / sizeof(wchar_t), L'\0');
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key, L"themePaths[0]", flags, nullptr,
                     value.data(), &bytes) != ERROR_SUCCESS) return {};
    value.resize(wcslen(value.c_str()));
    return value;
}

std::wstring ArtworkDllForPath(std::wstring path, bool isDirectory) {
    // Variant pack layout: artwork lives beside theme.ini.
    if (isDirectory) return path + L"\\Windhawk Resources\\basebrd.dll";
    if (path.size() >= 10 &&
        _wcsicmp(path.c_str() + path.size() - 10, L"\\theme.ini") == 0) {
        path.replace(path.size() - 9, 9, L"Windhawk Resources\\basebrd.dll");
        return path;
    }
    return path;
}

bool LoadArtwork() {
    auto path = ThemePath();
    if (path.empty()) return false;
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) return false;
    std::wstring dll = ArtworkDllForPath(path, (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
    resources = LoadLibraryExW(dll.c_str(), nullptr,
                               LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    return resources != nullptr;
}

bool NearColor(COLORREF a, COLORREF b) {
    int channel = 8;
    return abs(GetRValue(a) - GetRValue(b)) <= channel &&
           abs(GetGValue(a) - GetGValue(b)) <= channel &&
           abs(GetBValue(a) - GetBValue(b)) <= channel;
}

COLORREF StockBitmapPaper(HANDLE image) {
    HBITMAP bitmap = static_cast<HBITMAP>(image);
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return CLR_INVALID;
    HGDIOBJ old = SelectObject(dc, bitmap);
    COLORREF paper = GetPixel(dc, 0, 0);
    SelectObject(dc, old);
    DeleteDC(dc);
    return paper;
}

// Procedural banner in the theme's own window color. Used whenever the stock
// banner does not match, for any light or dark theme, without artwork files.
HBITMAP ThemeBanner(int width, int height) {
    COLORREF color = GetSysColor(COLOR_WINDOW);
    if (width <= 0 || height <= 0 || width > 8192 || height > 8192) return nullptr;
    HDC screen = GetDC(nullptr);
    HBITMAP bitmap = nullptr;
    if (screen) {
        HDC dc = CreateCompatibleDC(screen);
        if (dc) {
            bitmap = CreateCompatibleBitmap(screen, width, height);
            if (bitmap) {
                HGDIOBJ old = SelectObject(dc, bitmap);
                HBRUSH brush = CreateSolidBrush(color);
                if (brush) {
                    RECT rect{0, 0, width, height};
                    FillRect(dc, &rect, brush);
                    DeleteObject(brush);
                } else {
                    SelectObject(dc, old);
                    DeleteObject(bitmap);
                    bitmap = nullptr;
                }
                SelectObject(dc, old);
            }
            DeleteDC(dc);
        }
        ReleaseDC(nullptr, screen);
    }
    return bitmap;
}

HBITMAP Decode(PCWSTR id, int width, int height) {
    HRSRC resource = FindResourceW(resources, id, L"IMAGE");
    if (!resource) return nullptr;
    DWORD size = SizeofResource(resources, resource);
    void* data = LockResource(LoadResource(resources, resource));
    if (!data || size < 8 || size > 16 * 1024 * 1024) return nullptr;
    auto stream = SHCreateMemStream(static_cast<const BYTE*>(data), size);
    if (!stream) return nullptr;
    HBITMAP result = nullptr;
    {
        Gdiplus::Bitmap png(stream, FALSE);
        if (png.GetLastStatus() == Gdiplus::Ok && png.GetWidth() <= 8192 && png.GetHeight() <= 8192) {
            int w = width > 0 ? width : static_cast<int>(png.GetWidth());
            int h = height > 0 ? height : static_cast<int>(png.GetHeight());
            if (w > 0 && h > 0 && w <= 8192 && h <= 8192) {
                Gdiplus::Bitmap bitmap(w, h, PixelFormat32bppARGB);
                Gdiplus::Graphics graphics(&bitmap);
                if (bitmap.GetLastStatus() == Gdiplus::Ok && graphics.GetLastStatus() == Gdiplus::Ok &&
                    graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic) == Gdiplus::Ok &&
                    graphics.DrawImage(&png, 0, 0, w, h) == Gdiplus::Ok) {
                    if (bitmap.GetHBITMAP(Gdiplus::Color(255, 0, 0, 0), &result) != Gdiplus::Ok) {
                        if (result) DeleteObject(result);
                        result = nullptr;
                    }
                }
            }
        }
    }
    stream->Release();
    return result;
}

HANDLE WINAPI LoadImageHook(PCWSTR space, PCWSTR id, UINT type, int width,
                            int height, UINT flags) {
    HookGuard guard;
    auto numeric = IS_INTRESOURCE(id) ? reinterpret_cast<ULONG_PTR>(id) : 0;
    Wh_Log(L"BrandingLoadImage namespace=%s id=%zu type=%u size=%dx%d flags=%X",
           IS_INTRESOURCE(space) ? L"(ordinal)" : (space ? space : L"(null)"),
           numeric, type, width, height, flags);
    HANDLE stock = original(space, id, type, width, height, flags);
    // Basebrd's logical Winver banner request is 121. Windows resolves it to
    // edition/DPI-specific IMAGE artwork (123/1123/2123). Match the loader's
    // real bitmap dimensions rather than hardcoding dialog coordinates or DPI.
    // Explicit artwork wins when themePath names it; otherwise a procedural
    // theme-color banner replaces only a mismatched stock banner, for any
    // light or dark theme. Matching stock, low contrast, and high contrast
    // all fall back to the original bitmap.
    if (!g_stopping && stock && !HighContrast() && type == IMAGE_BITMAP && numeric == 121 &&
        space && !IS_INTRESOURCE(space) && _wcsicmp(space, L"Basebrd") == 0 &&
        !(flags & LR_SHARED)) {
        BITMAP description{};
        if (GetObjectW(stock, sizeof(description), &description)) {
            int w = description.bmWidth;
            int h = std::abs(description.bmHeight);
            HBITMAP replacement = nullptr;
            if (resources || LoadArtwork()) {
                WORD resourceId = w >= 640 ? 2123 : (w >= 520 ? 1123 : 123);
                replacement = Decode(MAKEINTRESOURCEW(resourceId), w, h);
                // A custom pack may provide only the 100% artwork. Scale that
                // rather than abandoning its banner at a higher monitor DPI.
                if (!replacement && resourceId != 123) replacement = Decode(MAKEINTRESOURCEW(123), w, h);
            }
            if (!replacement) {
                COLORREF window = GetSysColor(COLOR_WINDOW);
                COLORREF text = GetSysColor(COLOR_WINDOWTEXT);
                COLORREF paper = StockBitmapPaper(stock);
                if (paper != CLR_INVALID && !NearColor(paper, window) &&
                    ClassicControls::Contrast(window, text) >= 4.5)
                    replacement = ThemeBanner(w, h);
            }
            if (replacement) {
                DeleteObject(stock);
                return replacement;
            }
        }
    }
    return stock;
}

bool Initialize() {
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr) != Gdiplus::Ok) return false;
    library = LoadLibraryExW(L"winbrand.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto function = library ? GetProcAddress(library, "BrandingLoadImage") : nullptr;
    if (!function) {
        if (library) FreeLibrary(library);
        library = nullptr;
        Gdiplus::GdiplusShutdown(gdiplus);
        gdiplus = 0;
        return false;
    }
    bool success = WindhawkUtils::SetFunctionHook(
        reinterpret_cast<LoadImageFn>(function), LoadImageHook, &original);
    if (!success) {
        FreeLibrary(library);
        library = nullptr;
        Gdiplus::GdiplusShutdown(gdiplus);
        gdiplus = 0;
    }
    return success;
}

void Uninitialize() {
    if (resources) FreeLibrary(resources);
    resources = nullptr;
    if (gdiplus) Gdiplus::GdiplusShutdown(gdiplus);
    gdiplus = 0;
    if (library) FreeLibrary(library);
    library = nullptr;
}
} // namespace Branding

namespace Explorer {
// Only Windows theme-background surfaces are bridged. This is not a generic
// selector language, preset engine, image loader, or backdrop implementation.
struct Repair {
    winrt::weak_ref<mux::FrameworkElement> element;
    mux::DependencyProperty property{nullptr};
    wf::IInspectable originalValue{nullptr};
    media::SolidColorBrush applied{nullptr};
    winrt::Windows::UI::Color lastColor{};
};
thread_local std::vector<Repair> repairs;
thread_local std::vector<winrt::weak_ref<mux::FrameworkElement>> candidates;
thread_local std::vector<winrt::weak_ref<mux::FrameworkElement>> deferredCandidates;
thread_local bool updatingRepairs;
struct RepairUpdate {
    RepairUpdate() { updatingRepairs = true; }
    ~RepairUpdate() { updatingRepairs = false; }
};
std::atomic<bool> teardownFailed{false};
std::atomic<bool> competingConsumer{false};
thread_local bool ourAttach;

bool Neutral(winrt::Windows::UI::Color color) {
    if (color.A != 255) return false;
    int hi = std::max({color.R, color.G, color.B});
    int lo = std::min({color.R, color.G, color.B});
    return hi - lo <= 2 && (hi <= 40 || lo >= 240);
}

bool BrushUnchanged(winrt::Windows::UI::Color current, double opacity,
                    winrt::Windows::UI::Color expected) {
    return current == expected && opacity == 1;
}

bool OwnsBrush(Repair const& repair) {
    return BrushUnchanged(repair.applied.Color(), repair.applied.Opacity(), repair.lastColor);
}

mux::DependencyProperty BackgroundProperty(mux::FrameworkElement const& e) {
    if (e.try_as<controls::Panel>()) return controls::Panel::BackgroundProperty();
    if (e.try_as<controls::Border>()) return controls::Border::BackgroundProperty();
    if (e.try_as<controls::Control>()) return controls::Control::BackgroundProperty();
    return nullptr;
}

bool IsGalleryControl(mux::FrameworkElement const& e) {
    // Explorer sets the friendly name on this control; fall back to the class
    // name for themes/builds that do not.
    return e.Name() == L"GalleryViewControl" ||
           winrt::get_class_name(e) == L"FileExplorerExtensions.GalleryViewControl";
}

bool IsSurface(mux::FrameworkElement const& e) {
    auto name = e.Name();
    if (name == L"HomeViewRootGrid" || name == L"GalleryRootGrid" ||
        name == L"NavigationBarControlGrid" || name == L"CommandBarControlRootGrid" ||
        name == L"DetailsViewControlRootGrid") return true;
    if ((name == L"FileExplorerCommandBar" || name == L"FileExplorerSecondaryCommandBar") &&
        e.try_as<controls::CommandBar>()) return true;
    auto parent = media::VisualTreeHelper::GetParent(e).try_as<mux::FrameworkElement>();
    if (!parent) return false;
    bool isGrid = e.try_as<controls::Grid>() != nullptr;
    if (isGrid && parent.Name() == L"DetailsViewThumbnail") return true;
    if (name == L"ContentRoot" && parent.Name() == L"LayoutRoot") {
        auto bar = media::VisualTreeHelper::GetParent(parent).try_as<controls::CommandBar>();
        if (bar && (bar.Name() == L"FileExplorerCommandBar" ||
                    bar.Name() == L"FileExplorerSecondaryCommandBar")) return true;
    }
    if (isGrid && IsGalleryControl(parent)) return true;
    if (e.try_as<controls::ScrollViewer>()) {
        auto grandparent = media::VisualTreeHelper::GetParent(parent).try_as<mux::FrameworkElement>();
        if (grandparent && IsGalleryControl(grandparent)) return true;
    }
    return false;
}

void ForgetCandidate(mux::FrameworkElement const& element) {
    std::erase_if(candidates, [&](auto const& weak) { return weak.get() == element; });
}

// Full-tree reconciliation for save-time refresh: mutation callbacks only
// see arriving elements, so walk from known candidates up to their roots
// and back down, painting eligible surfaces the callbacks never saw.
void Consider(mux::FrameworkElement const& e);
void DrainCandidates() {
    auto pending = std::move(deferredCandidates);
    deferredCandidates.clear();
    for (auto& weak : pending) {
        try { if (auto e = weak.get()) Consider(e); }
        catch (...) { Wh_Log(L"Explorer deferred surface skipped: %08X", winrt::to_hresult()); }
    }
}
void ReconcileTrees() {
    if (g_stopping || !g_explorerEnabled || competingConsumer || HighContrast()) return;
    std::vector<mux::FrameworkElement> roots;
    std::unordered_set<::IUnknown*> knownRoots;
    for (auto& weak : candidates) {
        try {
            auto e = weak.get();
            if (!e) continue;
            auto top = e;
            for (auto parent = media::VisualTreeHelper::GetParent(top).try_as<mux::FrameworkElement>();
                 parent; parent = media::VisualTreeHelper::GetParent(top).try_as<mux::FrameworkElement>())
                top = parent;
            if (knownRoots.insert(winrt::get_unknown(top)).second) roots.push_back(top);
        } catch (...) {}
    }
    std::vector<mux::FrameworkElement> stack = std::move(roots);
    while (!stack.empty()) {
        auto current = std::move(stack.back());
        stack.pop_back();
        // Snapshot children before setting properties can change the tree.
        try {
            int count = media::VisualTreeHelper::GetChildrenCount(current);
            for (int i = 0; i < count; ++i) {
                if (auto child = media::VisualTreeHelper::GetChild(current, i)
                                     .try_as<mux::FrameworkElement>())
                    stack.push_back(std::move(child));
            }
        } catch (...) {}
        try { Consider(current); } catch (...) {}
    }
}

void Restore() {
    if (updatingRepairs) return;
    {
        RepairUpdate update;
        for (auto& r : repairs) {
            try {
                auto e = r.element.get();
                if (!e || e.GetValue(r.property) != r.applied) continue;
                if (!OwnsBrush(r)) { ForgetCandidate(e); continue; }
                if (r.originalValue == mux::DependencyProperty::UnsetValue()) e.ClearValue(r.property);
                else e.SetValue(r.property, r.originalValue);
            } catch (...) {}
        }
        repairs.clear();
    }
    DrainCandidates();
}

// Removal bursts (virtualized lists, navigation) fire for every element in the
// tree while repairs holds only a few container surfaces. Pruning every 64th
// removal avoids scanning repairs on every item removal; Refresh and Restore
// already skip dead weak references.
void PruneDead() {
    if (updatingRepairs) return;
    thread_local unsigned removals = 0;
    if (repairs.empty() || (++removals & 63) != 0) return;
    std::erase_if(repairs, [](Repair const& r) { return !r.element.get(); });
}

void Refresh() {
    if (updatingRepairs) return;
    if (g_stopping || !g_explorerEnabled || competingConsumer || HighContrast()) { Restore(); return; }
    COLORREF color = GetSysColor(COLOR_WINDOW);
    winrt::Windows::UI::Color desired{255, GetRValue(color), GetGValue(color), GetBValue(color)};
    {
        RepairUpdate update;
        for (auto it = repairs.begin(); it != repairs.end();) {
            try {
                auto e = it->element.get();
                bool sameBrush = e && e.GetValue(it->property) == it->applied;
                if (!sameBrush || !OwnsBrush(*it)) {
                    // A different mod/application takes ownership: do not overwrite it.
                    // A stock neutral brush can also be assigned during XAML's
                    // initial layout; keep that surface eligible for propagation.
                    auto solid = e ? e.GetValue(it->property).try_as<media::SolidColorBrush>() : nullptr;
                    if (e && (sameBrush || !solid || !Neutral(solid.Color()) || solid.Opacity() != 1))
                        ForgetCandidate(e);
                    it = repairs.erase(it);
                    continue;
                }
                it->applied.Color(desired);
                it->lastColor = desired;
            } catch (...) { it = repairs.erase(it); continue; }
            ++it;
        }
    }
    DrainCandidates();
    // Reconsider live surfaces after high contrast/theme changes, without
    // pinning them or taking ownership from another customization. Snapshot
    // candidates because property callbacks can append or remove candidates.
    auto snapshot = candidates;
    for (auto& weak : snapshot) {
        try { if (auto e = weak.get()) Consider(e); }
        catch (...) { Wh_Log(L"Explorer surface refresh skipped: %08X", winrt::to_hresult()); }
    }
    candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
        [](auto const& weak) { return !weak.get(); }), candidates.end());
    if (g_stopping || !g_explorerEnabled || competingConsumer || HighContrast()) Restore();
}

void Consider(mux::FrameworkElement const& e) {
    if (g_stopping || !g_explorerEnabled || competingConsumer || !IsSurface(e)) return;
    bool recorded = false;
    for (auto& weak : candidates) if (weak.get() == e) { recorded = true; break; }
    if (!recorded) candidates.push_back(winrt::make_weak(e));
    if (candidates.size() > 4096) {
        candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
            [](auto const& weak) { return !weak.get(); }), candidates.end());
    }
    if (updatingRepairs) {
        deferredCandidates.push_back(winrt::make_weak(e));
        return;
    }
    if (HighContrast()) return;
    auto property = BackgroundProperty(e);
    if (!property) return;
    auto current = e.GetValue(property).try_as<media::SolidColorBrush>();
    if (g_respectCustom && current && !Neutral(current.Color())) return;
    // Transparent/acrylic/image brushes express an intentional design: don't
    // flatten them. Null/default backgrounds are eligible for theme propagation.
    auto brush = e.GetValue(property).try_as<media::Brush>();
    if (g_respectCustom && brush && (!current || current.Opacity() != 1)) return;
    for (auto& r : repairs) if (r.element.get() == e) return;
    COLORREF color = GetSysColor(COLOR_WINDOW);
    auto applied = media::SolidColorBrush(winrt::Windows::UI::Color{
        255, GetRValue(color), GetGValue(color), GetBValue(color)});
    repairs.push_back({winrt::make_weak(e), property, e.ReadLocalValue(property), applied, applied.Color()});
    e.SetValue(property, applied);
}

void RetainAfterFailedTeardown() {
    // Native/COM callbacks must not point into unloaded code after a failed detach.
    RetainModule();
    if (teardownFailed.exchange(true)) return;
    Wh_Log(L"Explorer callback cleanup incomplete; module retained until process exit. Restart Explorer before re-enabling.");
}

// Minimal diagnostics TAP. No capture variables, preset selector parser,
// image downloads, composition hooks, native painting hooks, or statistics.
constexpr GUID TestHooksId{0x735941a2,0x3ee3,0x495a,{0x8d,0xa9,0x97,0x26,0x27,0x00,0x30,0x75}};
struct TestHooks : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE UnregisterInstance(InstanceHandle) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetDispatcherQueueForObject(InstanceHandle, void**) = 0;
};

class Watcher : public winrt::implements<Watcher, IVisualTreeServiceCallback2, winrt::non_agile> {
public:
    winrt::com_ptr<IXamlDiagnostics> diagnostics;
    winrt::com_ptr<TestHooks> releases;
    HANDLE advisingThread = nullptr;
    std::atomic<bool> subscribed{false};
    std::atomic<bool> stopping{false};
    explicit Watcher(winrt::com_ptr<IXamlDiagnostics> d) : diagnostics(d) {
        diagnostics->QueryInterface(TestHooksId, releases.put_void());
    }
    ~Watcher() { if (advisingThread) CloseHandle(advisingThread); }
    bool CanSubscribe() const {
        return !stopping && !g_stopping && g_explorerEnabled &&
               !competingConsumer && !teardownFailed;
    }
    void Unsubscribe() {
        try {
            if (subscribed.exchange(false))
                winrt::check_hresult(diagnostics.as<IVisualTreeService3>()->UnadviseVisualTreeChange(this));
        } catch (...) { RetainAfterFailedTeardown(); }
    }
    bool StartSubscription() {
        if (!CanSubscribe()) { SetLastError(ERROR_OPERATION_ABORTED); return false; }
        if (subscribed || (advisingThread && WaitForSingleObject(advisingThread, 0) != WAIT_OBJECT_0))
            return true;
        if (advisingThread) CloseHandle(advisingThread);
        AddRef();
        advisingThread = CreateThread(nullptr, 0, [](void* data) -> DWORD {
            auto self = static_cast<Watcher*>(data);
            try {
                if (self->CanSubscribe()) {
                    winrt::check_hresult(self->diagnostics.as<IVisualTreeService3>()->AdviseVisualTreeChange(self));
                    self->subscribed = true;
                    if (!self->CanSubscribe()) self->Unsubscribe();
                }
            } catch (...) { Wh_Log(L"Explorer diagnostics attachment failed; retrying after worker exits"); }
            self->Release();
            return 0;
        }, this, 0, nullptr);
        if (!advisingThread) {
            DWORD error = GetLastError();
            Release();
            SetLastError(error);
            return false;
        }
        return true;
    }
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation, VisualElement element,
                                                 VisualMutationType mutation) noexcept override {
        try {
            // Mutation-only painting: new surfaces read the current theme
            // color now. Reopened windows are correct without any polling.
            if (mutation == Add && CanSubscribe()) {
                wf::IInspectable object{nullptr};
                if (SUCCEEDED(diagnostics->GetIInspectableFromHandle(element.Handle,
                    reinterpret_cast<::IInspectable**>(winrt::put_abi(object))))) {
                    if (auto e = object.try_as<mux::FrameworkElement>()) Consider(e);
                }
            }
            if (mutation == Remove) PruneDead();
            // Keep only weak references; return diagnostics' temporary reference.
        } catch (...) { Wh_Log(L"Explorer bridge callback skipped: %08X", winrt::to_hresult()); }
        if (releases) releases->UnregisterInstance(element.Handle);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState,
                                                     LPCWSTR) noexcept override { return S_OK; }
};

constexpr CLSID TapId{0x8a4772ca,0xcf61,0x4e76,{0xa8,0x90,0x46,0xdb,0x7c,0x81,0x7d,0x33}};
std::mutex watcherMutex;
winrt::com_ptr<Watcher> watcher;

class Tap : public winrt::implements<Tap, IObjectWithSite, winrt::non_agile> {
    winrt::com_ptr<IUnknown> site;
    bool balancedLoaderReference = false;
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* value) noexcept override {
        try {
            site.copy_from(value);
            if (!site || g_stopping || !g_explorerEnabled || competingConsumer || teardownFailed) return S_OK;
            // InitializeXamlDiagnosticsEx loads this DLL to obtain the TAP
            // factory. Balance that extra loader reference, as in UWPSpy;
            // Windhawk retains the owning module reference for this mod.
            if (!balancedLoaderReference) {
                HMODULE module;
                if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                       GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                       reinterpret_cast<PCWSTR>(&HighContrast), &module)) {
                    FreeLibrary(module);
                    balancedLoaderReference = true;
                }
            }
            auto next = winrt::make_self<Watcher>(site.as<IXamlDiagnostics>());
            std::lock_guard lock(watcherMutex);
            if (g_stopping || !g_explorerEnabled || competingConsumer || teardownFailed) return S_OK;
            if (watcher) return HRESULT_FROM_WIN32(ERROR_ALREADY_INITIALIZED);
            // Advise from a worker, never synchronously inside SetSite/UI thread.
            if (!next->StartSubscription()) return HRESULT_FROM_WIN32(GetLastError());
            watcher = next;
            return S_OK;
        } catch (...) { return winrt::to_hresult(); }
    }
    HRESULT STDMETHODCALLTYPE GetSite(REFIID id, void** object) noexcept override {
        return site.as(id, object);
    }
};

using InitFn = decltype(&InitializeXamlDiagnosticsEx);
InitFn initOriginal;
HRESULT WINAPI InitHook(PCWSTR endpoint, DWORD pid, PCWSTR cls, PCWSTR dll,
                        CLSID id, PCWSTR extra) {
    HookGuard guard;
    HRESULT result = initOriginal(endpoint, pid, cls, dll, id, extra);
    if (SUCCEEDED(result) && !ourAttach && pid == GetCurrentProcessId()) {
        competingConsumer = true;
        Wh_Log(L"Another XAML consumer takes precedence; background bridge yields");
    }
    return result;
}

// A diagnostics consumer which started before us cannot trigger InitHook.
// Recognize common existing owners and yield rather than stealing the TAP.
// Match on a stack copy: this runs on every save, so no allocation per module.
bool IsCompetitorModule(PCWSTR module) {
    wchar_t lowered[MAX_PATH]{};
    size_t i = 0;
    for (; i < ARRAYSIZE(lowered) - 1 && module[i]; ++i)
        lowered[i] = static_cast<wchar_t>(towlower(module[i]));
    lowered[i] = 0;
    return wcsstr(lowered, L"windows-11-file-explorer-styler") ||
           wcscmp(lowered, L"uwpspy.dll") == 0 ||
           wcsstr(lowered, L"explorerblurmica");
}

bool CompetitorPresent() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snapshot == INVALID_HANDLE_VALUE) {
        Wh_Log(L"Could not inspect XAML consumers; keeping Explorer bridge yielded");
        return true;
    }
    MODULEENTRY32W entry{sizeof(entry)};
    bool occupied = false;
    if (Module32FirstW(snapshot, &entry)) {
        do {
            if (IsCompetitorModule(entry.szModule)) { occupied = true; break; }
        } while (Module32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return occupied;
}

bool Attach() {
    if (g_stopping || !g_explorerEnabled || competingConsumer || teardownFailed) return false;
    if (CompetitorPresent()) {
        competingConsumer = true;
        Wh_Log(L"An existing XAML customization consumer takes precedence");
        return false;
    }
    auto framework = GetModuleHandleW(L"Microsoft.Internal.FrameworkUdk.dll");
    if (!framework) return false;
    auto fn = reinterpret_cast<InitFn>(GetProcAddress(framework, "InitializeXamlDiagnosticsEx"));
    if (!fn) return false;
    {
        std::lock_guard lock(g_hookOperationsMutex);
        if (g_stopping) return false;
        static bool installed = false;
        if (!initOriginal) installed = false;
        if (!InstallRuntimeHook(fn, InitHook, &initOriginal, installed)) return false;
    }
    HMODULE self;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<PCWSTR>(&Attach), &self)) return false;
    wchar_t dll[32768];
    if (!GetModuleFileNameW(self, dll, ARRAYSIZE(dll))) return false;
    ourAttach = true;
    HRESULT result = HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    for (int i = 1; i <= 10000 && !g_stopping && g_explorerEnabled &&
         !competingConsumer && !teardownFailed; i++) {
        wchar_t connection[64];
        swprintf_s(connection, L"WinUIVisualDiagConnection%d", i);
        // Use the module export, not a trampoline that unload can reclaim.
        result = fn(connection, GetCurrentProcessId(), L"", dll, TapId, nullptr);
        if (result != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) break;
    }
    ourAttach = false;
    return SUCCEEDED(result);
}

// Backoff for the attach retries. The connection scan probes thousands of
// names, so a failing attempt must not repeat every second. Extracted so the
// cadence is covered by the lifecycle test.
DWORD WorkerWaitMilliseconds(int failures) {
    return failures < 3 ? 1000 : (failures < 6 ? 10000 : 60000);
}

void RefreshAllThreads(bool restoreFirst = false, bool deepRequested = false);

DWORD WINAPI Worker(void* stop) {
    HANDLE stopEvent = static_cast<HANDLE>(stop);
    bool attached = false;
    int failures = 0;
    while (true) {
        if (competingConsumer) {
            // Another consumer owns the TAP. Poll for its exit instead of
            // requiring a manual disable/enable round-trip.
            for (int i = 0; i < 10; ++i) {
                if (WaitForSingleObject(stopEvent, 1000) != WAIT_TIMEOUT) return 0;
            }
            if (CompetitorPresent()) continue;
            competingConsumer = false;
            failures = 0;
            Wh_Log(L"Competing XAML consumer gone; background bridge resumes");
            if (attached) RefreshAllThreads(false, true);
        } else {
            if (WaitForSingleObject(stopEvent, WorkerWaitMilliseconds(failures)) != WAIT_TIMEOUT)
                return 0;
        }
        if (g_stopping || !g_explorerEnabled || teardownFailed) return 0;
        if (!attached) attached = Attach();
        bool haveWatcher = false;
        bool subscribed = false;
        {
            std::lock_guard lock(watcherMutex);
            haveWatcher = watcher != nullptr;
            if (watcher) {
                if (!watcher->subscribed) watcher->StartSubscription();
                subscribed = watcher->subscribed;
            }
        }
        // Attach may report success before SetSite creates the TAP. Treat that
        // as a failure so the backoff applies instead of waking every second.
        attached = attached && haveWatcher;
        failures = (attached && subscribed) ? 0 : std::min(failures + 1, 6);
    }
}

void EnsureWorker() {
    if (!g_explorerEnabled || g_stopping || teardownFailed || g_worker) return;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (g_stopEvent) g_worker = CreateThread(nullptr, 0, Worker, g_stopEvent, 0, nullptr);
    if (!g_worker && g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
}

void ReconsiderYield() {
    if (CompetitorPresent()) {
        competingConsumer = true;
        EnsureWorker();
        return;
    }
    if (competingConsumer) {
        competingConsumer = false;
        Wh_Log(L"Competing XAML consumer gone; background bridge resumes");
    }
    EnsureWorker();
}

void RefreshCurrentThread(bool restoreFirst, bool deepRequested) {
    // A settings save is also the boundary at which high contrast is re-read;
    // all control paints that follow share the cached answer.
    RefreshHighContrast();
    // The full-tree sweep only finds surfaces the mutation callbacks never
    // saw: created before attach, or during a disabled period. Run it on this
    // thread's first refresh, when the theme color changed, and when the save
    // changed Explorer repair state; plain saves stay cheap.
    thread_local DWORD reconciledColor = 0xFFFFFFFF;
    DWORD color = GetSysColor(COLOR_WINDOW);
    bool deep = restoreFirst || deepRequested || reconciledColor != color;
    if (restoreFirst) Restore();
    Refresh();
    if (deep) {
        ReconcileTrees();
        reconciledColor = color;
    }
}

LRESULT CALLBACK RefreshHookProc(int code, WPARAM w, LPARAM l) {
    HookGuard guard;
    if (code == HC_ACTION) {
        auto message = reinterpret_cast<CWPSTRUCT*>(l);
        if (message && message->message == refreshMessage) {
            try { RefreshCurrentThread((message->wParam & 1) != 0, (message->wParam & 2) != 0); }
            catch (...) { Wh_Log(L"Explorer thread refresh skipped: %08X", winrt::to_hresult()); }
        }
    }
    return CallNextHookEx(nullptr, code, w, l);
}

void CollectRefreshThread(HWND window, void* data) {
    auto list = reinterpret_cast<std::vector<DWORD>*>(data);
    DWORD thread = GetWindowThreadProcessId(window, nullptr);
    if (thread && std::find(list->begin(), list->end(), thread) == list->end())
        list->push_back(thread);
}

// One-shot refresh of old XAML surfaces on their owning threads. No window,
// no clock: a momentary hook per thread runs Refresh where the thread-local
// repair lists live. A failed dispatch/unhook retains the module because a
// timed-out hook may still be running after UnhookWindowsHookEx returns.
// wParam packs bit 0 (restoreFirst) and bit 1 (deepRequested).
void RefreshAllThreads(bool restoreFirst, bool deepRequested) {
    if (!refreshMessage) refreshMessage = RegisterWindowMessageW(L"Chu0nThemeBridgeRefresh");
    if (!refreshMessage) { Wh_Log(L"Explorer refresh message registration failed"); return; }
    std::vector<DWORD> threads;
    ForEachOwnWindow(CollectRefreshThread, &threads, false);
    DWORD self = GetCurrentThreadId();
    for (DWORD thread : threads) {
        if (thread == self) {
            try { RefreshCurrentThread(restoreFirst, deepRequested); } catch (...) {}
            continue;
        }
        HWND target = nullptr;
        EnumThreadWindows(thread, [](HWND window, LPARAM out) -> BOOL {
            *reinterpret_cast<HWND*>(out) = window;
            return FALSE;
        }, reinterpret_cast<LPARAM>(&target));
        if (!target) continue;
        HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RefreshHookProc, nullptr, thread);
        if (!hook) continue;
        WPARAM flags = (restoreFirst ? 1u : 0u) | (deepRequested ? 2u : 0u);
        bool delivered = SendMessageTimeoutW(target, refreshMessage, flags, 0,
                                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, nullptr) != 0;
        bool removed = UnhookWindowsHookEx(hook) != FALSE;
        if (!delivered || !removed) RetainAfterFailedTeardown();
    }
}

void StopWorker() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    bool stopped = !g_worker || WaitForSingleObject(g_worker, teardownFailed ? 0 : 5000) == WAIT_OBJECT_0;
    if (stopped) {
        if (g_worker) CloseHandle(g_worker);
        if (g_stopEvent) CloseHandle(g_stopEvent);
    } else {
        // The worker is still inside a service call; keep its handles and the
        // code mapped instead of closing what it still uses.
        RetainAfterFailedTeardown();
        return;
    }
    g_worker = nullptr;
    g_stopEvent = nullptr;
}

void Stop() {
    {
        std::lock_guard lock(watcherMutex);
        if (watcher) watcher->stopping = true;
    }
    StopWorker();
    winrt::com_ptr<Watcher> previous;
    {
        std::lock_guard lock(watcherMutex);
        previous = std::move(watcher);
    }
    if (!previous) return;
    if (previous->advisingThread &&
        WaitForSingleObject(previous->advisingThread, 2000) != WAIT_OBJECT_0) {
        // The advise call may still be blocked inside the diagnostics service.
        // Keep the code mapped instead of hanging the disable forever.
        RetainAfterFailedTeardown();
        return;
    }
    if (!previous->subscribed) return;
    previous->AddRef();
    HANDLE thread = CreateThread(nullptr, 0, [](void* data) -> DWORD {
        auto self = static_cast<Watcher*>(data);
        self->Unsubscribe();
        self->Release();
        return 0;
    }, previous.get(), 0, nullptr);
    if (!thread) {
        // Keep the extra reference: the service can still call this watcher.
        RetainAfterFailedTeardown();
        return;
    }
    if (WaitForSingleObject(thread, 2000) != WAIT_OBJECT_0) RetainAfterFailedTeardown();
    CloseHandle(thread);
}
} // namespace Explorer

template<class T> struct Factory : winrt::implements<Factory<T>, IClassFactory, winrt::non_agile> {
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID id, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        try { return winrt::make<T>().as(id, value); } catch (...) { return winrt::to_hresult(); }
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
extern "C" __declspec(dllexport) HRESULT WINAPI DllGetClassObject(REFCLSID cls, REFIID id, void** value) {
    if (!value) return E_POINTER;
    *value = nullptr;
    if (cls != Explorer::TapId) return CLASS_E_CLASSNOTAVAILABLE;
    try { return winrt::make<Factory<Explorer::Tap>>().as(id, value); }
    catch (...) { return winrt::to_hresult(); }
}
extern "C" __declspec(dllexport) HRESULT WINAPI DllCanUnloadNow() {
    return winrt::get_module_lock() ? S_FALSE : S_OK;
}
#pragma clang diagnostic pop

// Guarded Control Panel compatibility component.
namespace ThemeBridgeControlPanel {
using PaintFn = void(__cdecl*)(void*, HDC, void*, const RECT&, const RECT&,
                              const RECT&, const RECT&);
PaintFn original;
HMODULE library;
std::atomic<int> contrastOffset{0};
std::atomic<bool> repairActive{true};

void ReloadSettings() {
    contrastOffset.store(std::clamp(Wh_GetIntSetting(L"controlPanel.contrastOffset"), -80, 80));
}

// DirectUI does not expose its background-value layout publicly. Read only
// the known 16-byte prefix, and fail open on inaccessible/guarded memory.
bool IsHeaderBackground(const void* value) {
    if (!value) return false;
    MEMORY_BASIC_INFORMATION info{};
    if (!VirtualQuery(value, &info, sizeof(info)) || info.State != MEM_COMMIT ||
        (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) return false;
    auto start = reinterpret_cast<ULONG_PTR>(value);
    auto limit = reinterpret_cast<ULONG_PTR>(info.BaseAddress) + info.RegionSize;
    if (limit < start || limit - start < 16) return false;
    DWORD tag;
    ULONGLONG payload;
    memcpy(&tag, value, sizeof(tag));
    memcpy(&payload, static_cast<const BYTE*>(value) + 8, sizeof(payload));
    // The header/sidebar category observed in dui70. Never repaint the
    // selection/hover categories or ordinary themed-brush values (tag 9).
    return (tag & 0x3F) != 9 && ((payload + 20) & 7) == 4;
}

bool GetPanelColor(HDC dc, COLORREF* color) {
    HWND window = WindowFromDC(dc);
    if (HighContrast()) return false;
    if (!window) {
        EnumThreadWindows(GetCurrentThreadId(), [](HWND candidate, LPARAM data) -> BOOL {
            wchar_t name[128]{};
            GetClassNameW(candidate, name, ARRAYSIZE(name));
            if (IsWindowVisible(candidate) &&
                (_wcsicmp(name, L"CabinetWClass") == 0 ||
                 _wcsicmp(name, L"ApplicationFrameWindow") == 0)) {
                *reinterpret_cast<HWND*>(data) = candidate;
                return FALSE;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&window));
    }
    if (!window) return false;
    HWND root = GetAncestor(window, GA_ROOT);
    wchar_t className[128]{};
    GetClassNameW(root, className, ARRAYSIZE(className));
    // Only Shell/Control Panel hosts; leave unrelated windows alone.
    if (_wcsicmp(className, L"CabinetWClass") != 0 &&
        _wcsicmp(className, L"ApplicationFrameWindow") != 0) return false;
    // DirectUI paints this band often; the theme color only changes with a
    // color/theme notification. Cache the raw body, then apply the live offset.
    if (!ClassicControls::themeColorsValid.load(std::memory_order_relaxed))
        ClassicControls::RefreshThemeColors();
    uint32_t generation = ClassicControls::themeColorsGeneration.load(std::memory_order_relaxed);
    thread_local uint32_t cachedGeneration = ~0u;
    thread_local COLORREF cachedBody = 0;
    if (!highContrastCacheEnabled || cachedGeneration != generation) {
        HTHEME theme = OpenThemeData(window, L"ControlPanel");
        if (!theme) return false;
        COLORREF body = RGB(255, 255, 255);
        HRESULT result = GetThemeColor(theme, 2, 0, 3802 /* TMT_FILLCOLOR */, &body);
        CloseThemeData(theme);
        if (FAILED(result)) return false;
        cachedBody = body;
        cachedGeneration = generation;
    }
    COLORREF body = cachedBody;
    // Stock/light Control Panel has no hardcoded-white mismatch to fix.
    if (GetRValue(body) >= 253 && GetGValue(body) >= 253 && GetBValue(body) >= 253)
        return false;
    *color = ClassicControls::ShiftColor(body, contrastOffset.load());
    return true;
}

void __cdecl PaintHook(void* element, HDC dc, void* value, const RECT& rect,
                       const RECT& clip, const RECT& exclude, const RECT& target) {
    HookGuard guard;
    if (g_stopping || !repairActive) {
        original(element, dc, value, rect, clip, exclude, target);
        return;
    }
    COLORREF color;
    if (!dc || rect.right <= rect.left || rect.bottom <= rect.top ||
        !IsHeaderBackground(value) || !GetPanelColor(dc, &color)) {
        original(element, dc, value, rect, clip, exclude, target);
        return;
    }
    int saved = SaveDC(dc);
    if (!saved) {
        original(element, dc, value, rect, clip, exclude, target);
        return;
    }
    if (clip.right > clip.left && clip.bottom > clip.top)
        IntersectClipRect(dc, clip.left, clip.top, clip.right, clip.bottom);
    if (exclude.right > exclude.left && exclude.bottom > exclude.top)
        ExcludeClipRect(dc, exclude.left, exclude.top, exclude.right, exclude.bottom);
    SetDCBrushColor(dc, color);
    FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
    RestoreDC(dc, saved);
}

bool Initialize() {
    ReloadSettings();
    repairActive = true;
    library = LoadLibraryExW(L"dui70.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!library) return false;
    WindhawkUtils::SYMBOL_HOOK hook = {
        {L"public: void __cdecl DirectUI::Element::PaintBackground(struct HDC__ *,class DirectUI::Value *,struct tagRECT const &,struct tagRECT const &,struct tagRECT const &,struct tagRECT const &)"},
        &original, PaintHook, false
    };
    bool result = WindhawkUtils::HookSymbols(library, &hook, 1);
    if (!result) {
        FreeLibrary(library);
        library = nullptr;
        Wh_Log(L"Control Panel symbol unavailable; preserving stock rendering");
    }
    return result;
}

void Uninitialize() {
    if (library) FreeLibrary(library);
    library = nullptr;
}
} // namespace ThemeBridgeControlPanel
#endif

// Windows 26H2 can save an "Unsaved Theme" based on Aero when Settings applies
// a custom theme without the UXTheme hook. This opt-in guard only checks the
// active visual style and reapplies the user's chosen .theme file. It is not a
// theme engine and does not modify the theme file.
namespace ThemeGuard {
std::atomic<bool> running{false};
HANDLE stopEvent = nullptr;
HANDLE thread = nullptr;
HANDLE singleInstance = nullptr;
std::wstring desiredTheme;
std::wstring desiredStyle;

void ReplaceInsensitive(std::wstring& text, PCWSTR token, PCWSTR replacement) {
    size_t tokenLength = wcslen(token);
    size_t position = 0;
    while ((position = text.find(L'%', position)) != std::wstring::npos) {
        if (_wcsnicmp(text.c_str() + position, token, tokenLength) == 0) {
            text.replace(position, tokenLength, replacement);
            position += wcslen(replacement);
        } else {
            ++position;
        }
    }
}

bool ReadThemeStyle(PCWSTR themePath, std::wstring& stylePath) {
    wchar_t raw[32768]{};
    GetPrivateProfileStringW(L"VisualStyles", L"Path", L"", raw, ARRAYSIZE(raw), themePath);
    if (!raw[0]) return false;
    std::wstring value = raw;
    wchar_t windows[MAX_PATH]{};
    if (GetWindowsDirectoryW(windows, ARRAYSIZE(windows))) {
        std::wstring resource = std::wstring(windows) + L"\\resources";
        ReplaceInsensitive(value, L"%ResourceDir%", resource.c_str());
    }
    wchar_t expanded[32768]{};
    if (ExpandEnvironmentStringsW(value.c_str(), expanded, ARRAYSIZE(expanded)))
        value = expanded;
    for (auto& c : value) if (c == L'/') c = L'\\';
    while (!value.empty() && (value.front() == L' ' || value.front() == L'"')) value.erase(value.begin());
    while (!value.empty() && (value.back() == L' ' || value.back() == L'"')) value.pop_back();
    if (value.empty() || value.find(L'%') != std::wstring::npos) return false;
    stylePath = value;
    return true;
}

bool SamePath(std::wstring left, std::wstring right) {
    for (auto& c : left) if (c == L'/') c = L'\\';
    for (auto& c : right) if (c == L'/') c = L'\\';
    return _wcsicmp(left.c_str(), right.c_str()) == 0;
}

bool ReadActiveStyle(std::wstring& stylePath) {
    wchar_t buffer[32768]{};
    DWORD size = sizeof(buffer);
    LSTATUS status = RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\ThemeManager",
        L"DllName", RRF_RT_REG_SZ, nullptr, buffer, &size);
    if (status != ERROR_SUCCESS || !buffer[0]) return false;
    stylePath = buffer;
    return true;
}

bool ReadActiveTheme(std::wstring& themePath) {
    wchar_t buffer[32768]{};
    DWORD size = sizeof(buffer);
    LSTATUS status = RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes",
        L"CurrentTheme", RRF_RT_REG_SZ, nullptr, buffer, &size);
    if (status != ERROR_SUCCESS || !buffer[0]) return false;
    themePath = buffer;
    return true;
}

bool ApplyTheme(PCWSTR themePath) {
    // The shell association applies the theme; themecpl's OpenThemeAction only
    // opens the picker on current Windows builds.
    HINSTANCE result = ShellExecuteW(nullptr, L"open", themePath, nullptr, nullptr,
                                     SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(result) > 32;
}

void CheckAndApply(std::wstring& lastMismatch, ULONGLONG& lastAttempt) {
    if (g_stopping || HighContrast()) return;
    std::wstring activeStyle, activeTheme;
    bool styleOk = ReadActiveStyle(activeStyle) && SamePath(activeStyle, desiredStyle);
    bool themeOk = ReadActiveTheme(activeTheme) && SamePath(activeTheme, desiredTheme);
    if (styleOk && themeOk) {
        lastMismatch.clear();
        return;
    }
    std::wstring mismatch = activeStyle + L"|" + activeTheme;
    ULONGLONG now = GetTickCount64();
    // Suppress only an identical mismatch caused by our own apply; a new
    // mismatch is still handled immediately. This is not a timer.
    if (mismatch == lastMismatch && now < lastAttempt) return;
    lastMismatch = mismatch;
    lastAttempt = now + 2000;
    if (ApplyTheme(desiredTheme.c_str()))
        Wh_Log(L"Theme guard reapplied the configured theme");
    else
        Wh_Log(L"Theme guard could not start the theme apply");
}

DWORD WINAPI Worker(void*) {
    HKEY styleKey = nullptr;
    HKEY themeKey = nullptr;
    HANDLE styleChange = nullptr;
    HANDLE themeChange = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\ThemeManager",
            0, KEY_NOTIFY, &styleKey) == ERROR_SUCCESS &&
        RegOpenKeyExW(HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes",
            0, KEY_NOTIFY, &themeKey) == ERROR_SUCCESS) {
        styleChange = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        themeChange = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    }
    if (styleKey && themeKey && styleChange && themeChange) {
        std::wstring lastMismatch;
        ULONGLONG lastAttempt = 0;
        while (!g_stopping) {
            // Register before checking so a change between the check and the
            // wait is not lost.
            if (RegNotifyChangeKeyValue(styleKey, TRUE, REG_NOTIFY_CHANGE_LAST_SET,
                                        styleChange, TRUE) != ERROR_SUCCESS ||
                RegNotifyChangeKeyValue(themeKey, TRUE, REG_NOTIFY_CHANGE_LAST_SET,
                                        themeChange, TRUE) != ERROR_SUCCESS)
                break;
            CheckAndApply(lastMismatch, lastAttempt);
            HANDLE waits[3] = {stopEvent, styleChange, themeChange};
            DWORD wait = WaitForMultipleObjects(3, waits, FALSE, INFINITE);
            if (wait == WAIT_OBJECT_0) break;
            if (wait != WAIT_OBJECT_0 + 1 && wait != WAIT_OBJECT_0 + 2) break;
        }
    } else {
        Wh_Log(L"Theme guard could not watch the theme registry");
    }
    if (styleChange) CloseHandle(styleChange);
    if (themeChange) CloseHandle(themeChange);
    if (styleKey) RegCloseKey(styleKey);
    if (themeKey) RegCloseKey(themeKey);
    running = false;
    return 0;
}

void Stop() {
    if (stopEvent) SetEvent(stopEvent);
    bool stopped = true;
    if (thread) {
        stopped = WaitForSingleObject(thread, 5000) == WAIT_OBJECT_0;
        if (stopped) {
            CloseHandle(thread);
            thread = nullptr;
        }
    }
    if (!stopped) {
        Wh_Log(L"Theme guard still running; module retained");
        return;
    }
    running = false;
    if (singleInstance) {
        ReleaseMutex(singleInstance);
        CloseHandle(singleInstance);
        singleInstance = nullptr;
    }
    if (stopEvent) {
        CloseHandle(stopEvent);
        stopEvent = nullptr;
    }
    desiredTheme.clear();
    desiredStyle.clear();
}

void Start(const std::wstring& themePath) {
    if (running || thread) Stop();
    if (running || thread) return;
    if (themePath.empty() ||
        GetFileAttributesW(themePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"Theme guard theme file is missing");
        return;
    }
    std::wstring style;
    if (!ReadThemeStyle(themePath.c_str(), style)) {
        Wh_Log(L"Theme guard could not read the theme visual style");
        return;
    }
    HANDLE mutex = CreateMutexW(nullptr, FALSE, L"Local\\ThemeBridgeThemeGuard");
    if (!mutex) return;
    DWORD wait = WaitForSingleObject(mutex, 0);
    if (wait != WAIT_OBJECT_0 && wait != WAIT_ABANDONED) {
        CloseHandle(mutex);
        return;
    }
    HANDLE event = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!event) {
        ReleaseMutex(mutex);
        CloseHandle(mutex);
        return;
    }
    desiredTheme = themePath;
    desiredStyle = style;
    singleInstance = mutex;
    stopEvent = event;
    running = true;
    thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    if (!thread) {
        running = false;
        CloseHandle(event);
        ReleaseMutex(mutex);
        CloseHandle(mutex);
        stopEvent = nullptr;
        singleInstance = nullptr;
        desiredTheme.clear();
        desiredStyle.clear();
    }
}
} // namespace ThemeGuard

#ifndef THEME_BRIDGE_CLASSIC_TEST
BOOL Wh_ModInit() {
    Wh_Log(L"init");
    if (g_hookDrainFailed) return FALSE;
    RefreshHighContrast();
    // Service and other non-visible window stations have no desktop to repair.
    // Skipping them keeps the hooks out of most background processes.
    HWINSTA station = GetProcessWindowStation();
    USEROBJECTFLAGS stationFlags{};
    if (station && GetUserObjectInformationW(station, UOI_FLAGS, &stationFlags,
                                            sizeof(stationFlags), nullptr) &&
        !(stationFlags.dwFlags & WSF_VISIBLE)) {
        Wh_Log(L"Non-visible window station; skipping repairs");
        return FALSE;
    }
    if (ChromiumProcess() && !Wh_GetIntSetting(L"experiments.chromiumHooks")) {
        Wh_Log(L"Chromium/CEF process detected; skipping repairs for stability");
        return FALSE;
    }
#ifdef _WIN64
    if (Explorer::teardownFailed) return FALSE;
    Explorer::initOriginal = nullptr;
    wchar_t path[32768];
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) return FALSE;
    auto name = wcsrchr(path, L'\\');
    name = name ? name + 1 : path;
    if (_wcsicmp(name, L"winver.exe") == 0) g_process = Process::Winver;
    else if (_wcsicmp(name, L"explorer.exe") == 0) g_process = Process::Explorer;
    else if (_wcsicmp(name, L"systemsettings.exe") == 0) g_process = Process::Settings;
    else g_process = Process::Other;
#endif
    g_stopping = false;
    g_settingsCache = ReadSettings();
    bool classic = ClassicControls::Initialize();
#ifdef _WIN64
    if (g_process == Process::Other) return classic;
    if (g_process == Process::Winver)
        return (Wh_GetIntSetting(L"winver.enabled") && Branding::Initialize()) || classic;
    g_explorerEnabled = g_process == Process::Explorer && Wh_GetIntSetting(L"explorer.enabled");
    g_respectCustom = Wh_GetIntSetting(L"explorer.preserveCustom") != 0;
    bool panel = Wh_GetIntSetting(L"controlPanel.enabled") && ThemeBridgeControlPanel::Initialize();
    return panel || g_explorerEnabled || classic;
#else
    return classic;
#endif
}

void Wh_ModAfterInit() {
    bool repaint = ClassicControls::hooksInstalled;
#ifdef _WIN64
    repaint = repaint || ThemeBridgeControlPanel::library != nullptr;
    Explorer::EnsureWorker();
    if (g_process == Process::Explorer && g_settingsCache.themeGuard &&
        !g_settingsCache.themeGuardPath.empty())
        ThemeGuard::Start(g_settingsCache.themeGuardPath);
#endif
    // Existing native windows need another paint after either repair activates.
    if (repaint) InvalidateProcessWindows();
    if (ClassicControls::hooksInstalled) {
        if (ClassicControls::TitlebarModeEnabled())
            ClassicControls::ApplyTitlebarsToExistingWindows();
        // Repaint once more shortly after startup creates its first window.
        ClassicControls::ScheduleFirstRepaint();
        if (ClassicControls::InstallerHost())
            ClassicControls::RequestBridgeArm();
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"before-uninit");
    bool repaint = ClassicControls::hooksInstalled && ClassicControls::active;
#ifdef _WIN64
    repaint = repaint || (ThemeBridgeControlPanel::library &&
                          ThemeBridgeControlPanel::repairActive);
#endif
    g_stopping = true;
    ThemeGuard::Stop();
    // Hook APIs expire when this callback returns, even if the DLL stays pinned.
    { std::lock_guard lock(g_hookOperationsMutex); }
    ClassicControls::active = false;
    ClassicControls::RestoreHiddenDuplicates();
    ClassicControls::ResetOwnedTitlebars();
    auto busy = [] {
        return g_hooksInFlight > 0 || ClassicControls::repaintThreadRunning.load() ||
               ClassicControls::bridgeArmThreadRunning.load() || ThemeGuard::running.load();
    };
    for (int i = 0; i < 20 && busy(); ++i) Sleep(100);
    if (busy()) {
        // A repair body (including an inline caption apply) or the startup
        // repaint is still running; keep the code mapped rather than let it
        // return into unloaded code.
        RetainModule();
        g_hookDrainFailed = true;
        Wh_Log(L"Repair hook body still running; module retained until process exit");
    }
#ifdef _WIN64
    Explorer::StopWorker();
    if (g_process == Process::Explorer) Explorer::RefreshAllThreads();
#endif
    // Queue paints only in processes with active native repairs. Do not wait
    // for the window thread while Windhawk is unloading hooks.
    if (repaint) InvalidateProcessWindows();
    Wh_Log(L"before-uninit done");
}

void Wh_ModUninit() {
    Wh_Log(L"uninit");
    g_stopping = true;
#ifdef _WIN64
    if (g_explorerEnabled) Explorer::Stop();
    if (g_hookDrainFailed) return;
    if (g_process == Process::Winver) Branding::Uninitialize();
    ThemeBridgeControlPanel::Uninitialize();
#endif
}
BOOL Wh_ModSettingsChanged(BOOL* reload) {
    Wh_Log(L"settings-changed");
    *reload = FALSE;
    RefreshHighContrast();
    SettingsSnapshot fresh = ReadSettings();
    // Repaint only when a repair this process draws changed. Redrawing on every
    // save stalls heavy windows for a change that never affected them.
    bool repaint = false;
#ifdef _WIN64
    if (g_process == Process::Winver &&
        SettingsChangeNeedsReload(g_settingsCache, fresh, true)) *reload = TRUE;
    if (g_process == Process::Explorer &&
        (fresh.themeGuard != g_settingsCache.themeGuard ||
         fresh.themeGuardPath != g_settingsCache.themeGuardPath))
        *reload = TRUE;
#endif
    if (fresh.classic != g_settingsCache.classic) {
        if (!fresh.classic) {
            ClassicControls::active = false;
            ClassicControls::RestoreHiddenDuplicates();
            ClassicControls::ResetOwnedTitlebars();
        } else if (ClassicControls::hooksInstalled) {
            ClassicControls::active = true;
            if (fresh.titlebar.mode != 0) {
                ClassicControls::EnsureFrameHooks();
                ClassicControls::ApplyTitlebarsToExistingWindows();
            }
        } else {
            bool installed;
            {
                std::lock_guard lock(g_hookOperationsMutex);
                installed = ClassicControls::Initialize() && Wh_ApplyHookOperations();
                if (!installed) {
                    ClassicControls::active = false;
                    ClassicControls::hooksInstalled = false;
                    highContrastCacheEnabled = false;
                    *reload = TRUE;
                    Wh_Log(L"Native hook activation failed; reloading");
                }
            }
            if (installed) {
                if (fresh.titlebar.mode != 0)
                    ClassicControls::ApplyTitlebarsToExistingWindows();
                ClassicControls::ScheduleFirstRepaint();
            }
        }
        repaint = true;
    }
    if (fresh.classic && ClassicControls::hooksInstalled &&
        fresh.footerContrast != g_settingsCache.footerContrast)
        ClassicControls::InvalidateCommonDialogs();
    if (!(fresh.titlebar == g_settingsCache.titlebar)) {
        ClassicControls::ApplyTitlebarConfig(fresh.titlebar);
        if (fresh.titlebar.mode == 0) {
            ClassicControls::ResetOwnedTitlebars();
        } else {
            ClassicControls::EnsureFrameHooks();
            ClassicControls::ReapplyOwnedTitlebars();
            if (g_settingsCache.titlebar.mode == 0)
                ClassicControls::ApplyTitlebarsToExistingWindows();
        }
    }
    if (fresh.classic && fresh.titlebar.mode != 0 && !ClassicControls::frameHooksInstalled)
        ClassicControls::EnsureFrameHooks();
#ifdef _WIN64
    if (g_process == Process::Explorer) {
        bool explorerChanged = fresh.explorer != g_settingsCache.explorer;
        if (explorerChanged) {
            if (!fresh.explorer) {
                if (g_explorerEnabled) {
                    g_explorerEnabled = false;
                    Explorer::Stop();
                }
            } else {
                if (Explorer::teardownFailed) {
                    Wh_Log(L"Explorer cleanup failed; restart Explorer before re-enabling repair");
                } else {
                    g_explorerEnabled = true;
                    Explorer::ReconsiderYield();
                    if (!g_worker) *reload = TRUE;
                }
            }
        } else if (fresh.explorer) {
            Explorer::ReconsiderYield();
        }
        // Per-thread XAML state stays on its UI thread; the sweep below
        // refreshes old surfaces where they live, new ones on arrival.
        bool respectChanged = fresh.respectCustom != g_settingsCache.respectCustom;
        if (respectChanged) g_respectCustom = fresh.respectCustom;
        // A save that leaves Explorer repair untouched only updates owned
        // colors; the full-tree sweep runs when repair state changed.
        if (g_settingsCache.explorer || fresh.explorer)
            Explorer::RefreshAllThreads(respectChanged && fresh.respectCustom,
                                        explorerChanged || respectChanged);
    }
    if ((g_process == Process::Explorer || g_process == Process::Settings) &&
        (fresh.panel != g_settingsCache.panel || fresh.contrast != g_settingsCache.contrast)) {
        if (fresh.panel && !ThemeBridgeControlPanel::library) {
            std::lock_guard lock(g_hookOperationsMutex);
            if (!ThemeBridgeControlPanel::Initialize()) *reload = TRUE;
            else if (!Wh_ApplyHookOperations()) {
                ThemeBridgeControlPanel::repairActive = false;
                *reload = TRUE;
                Wh_Log(L"Control Panel hook activation failed; reloading");
            }
        } else {
            ThemeBridgeControlPanel::repairActive = fresh.panel;
            ThemeBridgeControlPanel::ReloadSettings();
        }
        repaint = true;
    }
#endif
    if (repaint) InvalidateProcessWindows();
    g_settingsCache = fresh;
    return TRUE;
}
#endif
