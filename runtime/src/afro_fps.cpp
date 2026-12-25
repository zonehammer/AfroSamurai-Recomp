// Afro Samurai: frame rate and game speed.
#include "game.h"

#if GAME_AFRO
#include "log.h"
#include "options.h"
#include "os.h"

#include "ppc_context.h"

#include <atomic>

namespace
{
    std::atomic<double> s_gameSeconds{ 0 }, s_realSeconds{ 0 };
}

namespace afro::options
{
    double GameSpeed()
    {
        double game = s_gameSeconds.exchange(0), real = s_realSeconds.exchange(0);
        return real > 0 ? game / real : 0;
    }
}
#endif
