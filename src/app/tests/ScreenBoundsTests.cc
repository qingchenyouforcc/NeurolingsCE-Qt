#include "../runtime/ManagerScreenBounds.hpp"

#include <QtTest/QTest>

using namespace ShijimaManagerRuntimeInternal;

class ScreenBoundsTests : public QObject {
    Q_OBJECT

private slots:
    void menuBarAndDock() {
        shijima::mascot::environment env;
        QRect screen(-1440, -200, 1440, 1000);
        QRect available = screen.adjusted(0, 25, 0, -80);
        setScreenBounds(env, screen, available, ScreenPolicy::MacOS);
        QCOMPARE(env.ceiling.y, -175.0);
        QCOMPARE(env.work_area.top, env.ceiling.y);
        QCOMPARE(env.screen.top, env.ceiling.y);
        QCOMPARE(env.floor.y, 719.0);
        QCOMPARE(env.work_area.bottom, env.floor.y);
        // The long-fall override takes its landing position from screen.bottom.
        QCOMPARE(env.screen.bottom, env.floor.y);

        setScreenBounds(env, screen, screen, ScreenPolicy::MacOS);
        QCOMPARE(env.ceiling.y, -200.0);
        QCOMPARE(env.floor.y, 799.0);
    }

    void sideDock() {
        shijima::mascot::environment env;
        QRect screen(0, 0, 1440, 900);
        setScreenBounds(env, screen, screen.adjusted(60, 24, 0, 0), ScreenPolicy::MacOS);
        QCOMPARE(env.screen.left, 60.0);
        QCOMPARE(env.floor.xstart, 60.0);
        QCOMPARE(env.ceiling.xstart, 60.0);
    }

    void taskbarStillAllowsLongFalls() {
        shijima::mascot::environment env;
        QRect screen(0, 0, 1920, 1080);
        setScreenBounds(env, screen, screen.adjusted(0, 0, 0, -40), ScreenPolicy::Taskbar);
        QCOMPARE(env.floor.y, 1039.0);
        QCOMPARE(env.screen.bottom, 1079.0);
    }
};

QTEST_APPLESS_MAIN(ScreenBoundsTests)
#include "ScreenBoundsTests.moc"
