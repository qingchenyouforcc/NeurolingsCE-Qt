#pragma once

#include <QRect>
#include <shijima/mascot/environment.hpp>

namespace ShijimaManagerRuntimeInternal {

enum class ScreenPolicy { Taskbar, MacOS };

#ifdef Q_OS_MACOS
inline constexpr auto nativeScreenPolicy = ScreenPolicy::MacOS;
#else
inline constexpr auto nativeScreenPolicy = ScreenPolicy::Taskbar;
#endif

inline void setScreenBounds(shijima::mascot::environment &env,
    QRect geometry, QRect available, ScreenPolicy policy = nativeScreenPolicy)
{
    available = geometry.intersected(available);
    if (available.isEmpty()) {
        available = geometry;
    }

    // Keep the physical bottom for long falls, which temporarily override
    // the normal floor to pass through the taskbar or Dock.
    QRect screen = geometry;
    QRect work = geometry;
    if (policy == ScreenPolicy::MacOS) {
        work = available;
        screen = available;
        screen.setBottom(geometry.bottom());
    }
    else {
        screen.setTop(available.top());
        work.setBottom(available.bottom());
    }

    env.screen = { double(screen.top()), double(screen.right()),
        double(screen.bottom()), double(screen.left()) };
    env.work_area = { double(work.top()), double(work.right()),
        double(work.bottom()), double(work.left()) };
    env.floor = env.work_area.bottom_border();
    env.ceiling = env.work_area.top_border();
}

}
