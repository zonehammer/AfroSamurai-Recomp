// Sampling profiler (Windows; no-op elsewhere). See profiler.cpp.
#pragma once

namespace afro::profiler
{
    void Start(double seconds);     // 0 = until Toggle()
    void Toggle();                  // F10
    void StartFromEnv();            // AFRO_PROFILE=<seconds>[,<delay>]
}
