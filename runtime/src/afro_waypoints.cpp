// Afro Samurai: the enemy that can get stuck in the first courtyard (the disc's own fault).
//
// In "combatintro" an enemy walks along a ledge to a waypoint and jumps down from there. If
// Afro stands where it lands, it can end up below the ledge, following a waypoint it can no
// longer reach: it neither comes nor fights and the wave never ends. After ten seconds like
// that it stops following waypoints, as it does after its last one, and fights.
// An enemy ABOVE its waypoint is on a roof, about to jump: it is left alone.
// Cause and cure found by LomoXSoft's Afro Samurai recompilation; the code here is our own.
//
// sub_827E4930(AI): follows the waypoint. AI +384 character, +436 waypoint's handle,
// +441 reached, +442 following. Character +0x260 position, +0x280 health. Waypoint +0x70.
#include "game.h"

#if GAME_AFRO
#include "gpu/renderer.h"
#include "log.h"

#include "ppc_context.h"

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <unordered_map>

extern "C" void __imp__sub_827E4930(PPCContext& ctx, uint8_t* base);

namespace
{
    std::atomic<bool> s_courtyard{ false };

    float LoadF(uint8_t* base, uint32_t a)
    {
        uint32_t u = PPC_LOAD_U32(a);
        float f;
        std::memcpy(&f, &u, 4);
        return f;
    }

    struct Still
    {
        float x = 0, y = 0, z = 0;
        double seconds = 0;
        std::chrono::steady_clock::time_point last{};
    };
}

namespace afro::camera
{
    void InterludeOpened();   // afro_camera.cpp
}

namespace afro::waypoints
{
    // Every file the game opens (kernel/fs.cpp): which level is loaded.
    void FileOpened(const std::string& path)
    {
        const size_t at = path.find("\\levels\\");
        if (at != std::string::npos && path.ends_with(".nrm.bin"))
        {
            s_courtyard = path.compare(at + 8, 12, "combatintro\\") == 0;
            afro::renderer::NoteMenus(false);
        }
        else if (path.find("\\interludes\\") != std::string::npos && path.ends_with(".nrm.bin"))
            afro::camera::InterludeOpened();
        else if (path.ends_with("\\background_movie.bik"))   // behind the title screen and the main menu
            afro::renderer::NoteMenus(true);
    }
}

PPC_FUNC(sub_827E4930)
{
    const uint32_t ai = ctx.r3.u32;
    __imp__sub_827E4930(ctx, base);
    // For tests: this much is taken off every enemy's height, in every level.
    static const float s_test = std::getenv("AFRO_TEST_WAYPOINT") ? float(std::atof(std::getenv("AFRO_TEST_WAYPOINT"))) : 0.0f;
    if (!s_courtyard && s_test == 0.0f)
        return;
    static const bool s_off = std::getenv("AFRO_NO_WAYPOINT_FIX") != nullptr;
    static std::mutex s_lock;
    static std::unordered_map<uint32_t, Still> s_still;
    if (s_off)
        return;
    const uint32_t character = PPC_LOAD_U32(ai + 384);
    const uint32_t handle = PPC_LOAD_U32(ai + 436);
    const uint32_t waypoint = handle ? PPC_LOAD_U32(handle) : 0;
    std::lock_guard lock(s_lock);
    if (!character || !waypoint || !PPC_LOAD_U8(ai + 442) || PPC_LOAD_U8(ai + 441) || !(LoadF(base, character + 0x280) > 0.0f))
    {
        s_still.erase(ai);
        return;
    }
    const float x = LoadF(base, character + 0x260), y = LoadF(base, character + 0x264), z = LoadF(base, character + 0x268);
    const float below = LoadF(base, waypoint + 0x74) - y + s_test;
    static bool s_said = false;
    if (!s_said)
    {
        s_said = true;
        afro::Log("Waypoints: watching the first enemy on its way to a waypoint (%.1f above it)", -below);
    }
    const auto now = std::chrono::steady_clock::now();
    Still& s = s_still[ai];
    // Not called while the game is paused: a gap counts as no time.
    const double dt = std::chrono::duration<double>(now - s.last).count();
    s.last = now;
    if (below <= 1.5f || std::hypot(x - s.x, y - s.y, z - s.z) > 0.25f)
    {
        s.x = x, s.y = y, s.z = z;
        s.seconds = 0;
        return;
    }
    if (dt < 0.5)
        s.seconds += dt;
    if (s.seconds < 10.0)
        return;
    PPC_STORE_U8(ai + 442, 0);
    s_still.erase(ai);
    afro::Log("Waypoints: an enemy stood %.1f below its waypoint for 10 s, it joins the fight", below);
}
#endif
