#include "../ui/interface/MascotCategories.hpp"
#include <QTemporaryDir>
#include <QtTest>

class MascotCategoryTests : public QObject {
    Q_OBJECT

private slots:
    void persistAndFilter() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        auto file = dir.filePath("library.ini");
        {
            QSettings settings(file, QSettings::IniFormat);
            MascotCategories categories(settings);
            QVERIFY(categories.addOrRename({}, "A/B"));
            QVERIFY(categories.addOrRename({}, "Empty"));
            categories.assign({ "one", "two/2" }, "A/B");
            categories.save(settings);
        }
        QSettings settings(file, QSettings::IniFormat);
        MascotCategories categories(settings);
        QCOMPARE(categories.names(), QStringList({ "A/B", "Empty" }));
        QVERIFY(categories.matches("one", std::nullopt));
        QVERIFY(categories.matches("one", QString("A/B")));
        QVERIFY(!categories.matches("two/2", QString {}));
        QVERIFY(categories.matches("new", QString {}));
        QVERIFY(categories.addOrRename("A/B", "Show"));
        QVERIFY(categories.matches("two/2", QString("Show")));
        categories.assign({ "one" }, "Empty");
        categories.remove("Show");
        QVERIFY(categories.matches("one", QString("Empty")));
        QVERIFY(categories.matches("two/2", QString {}));
        categories.assign({ "one" }, {});
        QVERIFY(categories.matches("one", QString {}));
    }

    void rejectInvalidChanges() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QSettings settings(dir.filePath("library.ini"), QSettings::IniFormat);
        MascotCategories categories(settings);
        QVERIFY(!categories.addOrRename({}, {}));
        QVERIFY(!categories.addOrRename({}, "  "));
        QVERIFY(!categories.addOrRename({}, QString(65, 'x')));
        QVERIFY(categories.addOrRename({}, "Games"));
        QVERIFY(!categories.addOrRename({}, "games"));
        QVERIFY(categories.addOrRename({}, "Shows"));
        categories.assign({ "one" }, "Shows");
        QVERIFY(!categories.addOrRename("Shows", "GAMES"));
        categories.assign({ "one" }, "Missing");
        QVERIFY(categories.matches("one", QString("Shows")));
    }
};

QTEST_APPLESS_MAIN(MascotCategoryTests)
#include "MascotCategoryTests.moc"
