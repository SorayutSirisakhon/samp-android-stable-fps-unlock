// Add near the top of patches.cpp.
#include <algorithm>
#include <atomic>
#include <cmath>

namespace {
constexpr int kDefaultFPSLimit = 60;
constexpr int kMinFPSLimit = 30;
constexpr int kMaxFPSLimit = 120;

std::atomic<int> gDisplayRefreshRateHz{0};

static int ClampFPSLimit(int fps)
{
    if (fps < kMinFPSLimit) return kMinFPSLimit;
    if (fps > kMaxFPSLimit) return kMaxFPSLimit;
    return fps;
}

static int NormalizeRefreshRate(float refreshRate)
{
    if (!std::isfinite(refreshRate) || refreshRate < static_cast<float>(kMinFPSLimit))
        return 0;

    return ClampFPSLimit(static_cast<int>(std::lround(refreshRate)));
}

static int ResolveFPSLimit()
{
    int fps = pSettings ? pSettings->Get().iFPSCount : kDefaultFPSLimit;
    fps = ClampFPSLimit(fps);

    const int displayHz = gDisplayRefreshRateHz.load(std::memory_order_relaxed);
    if (displayHz >= kMinFPSLimit)
        fps = std::min(fps, displayHz);

    return ClampFPSLimit(fps);
}
}

void SetDisplayRefreshRate(float refreshRate)
{
    const int displayHz = NormalizeRefreshRate(refreshRate);
    gDisplayRefreshRateHz.store(displayHz, std::memory_order_relaxed);
    FLog("[FPS] Display refresh %.2f Hz, normalized cap source %d", refreshRate, displayHz);
}

// Replace the old fixed 120 FPS logic inside ApplyFPSPatch().
void ApplyFPSPatch()
{
    const int fpsLimit = ResolveFPSLimit();
    const int settingsFPS = pSettings ? pSettings->Get().iFPSCount : 0;
    const int displayHz = gDisplayRefreshRateHz.load(std::memory_order_relaxed);
    FLog("[FPS] Applying cap %d (settings=%d display=%d)", fpsLimit, settingsFPS, displayHz);
    uint8_t fps = static_cast<uint8_t>(fpsLimit);

#if VER_x32
    CHook::WriteMemory(g_libGTASA + 0x005E49E0, (uintptr_t)&fps, 1);
    CHook::WriteMemory(g_libGTASA + 0x005E492E, (uintptr_t)&fps, 1);
#else
    CHook::NOP(g_libGTASA + 0x70A474, 1);
    CHook::NOP(g_libGTASA + 0x70A398, 1);

    pGame->PostToMainThread([=] {
        auto RsGlobal = (RsGlobalType*)(g_libGTASA + 0xC9B320);
        CHook::UnFuck(g_libGTASA + 0xC9B320);
        RsGlobal->maxFPS = fpsLimit;
    });
#endif
}

