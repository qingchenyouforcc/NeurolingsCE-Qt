#pragma once

#include <QSettings>
#include <QStringList>
#include <QVariantMap>
#include <optional>

// Template names are the library keys. Keep them as values inside a map,
// never as QSettings paths (both names and categories can contain '/').
class MascotCategories {
public:
    explicit MascotCategories(QSettings const& settings) {
        auto saved = settings.value(QStringLiteral("library/categories")).toMap();
        m_names = saved.value(QStringLiteral("names")).toStringList();
        m_members = saved.value(QStringLiteral("members")).toMap();
    }

    void save(QSettings& settings) const {
        settings.setValue(QStringLiteral("library/categories"), QVariantMap {
            { QStringLiteral("names"), m_names },
            { QStringLiteral("members"), m_members }
        });
    }

    QStringList const& names() const { return m_names; }

    // No filter means all templates. An empty string means uncategorized.
    bool matches(QString const& mascot, std::optional<QString> const& filter) const {
        return !filter || m_members.value(mascot).toString() == *filter;
    }

    bool addOrRename(QString const& oldName, QString const& name) {
        if (name.isEmpty() || name != name.trimmed() || name.size() > 64 ||
            (!oldName.isEmpty() && !m_names.contains(oldName))) {
            return false;
        }
        for (auto const& existing : m_names) {
            if (existing != oldName && existing.compare(name, Qt::CaseInsensitive) == 0) {
                return false;
            }
        }
        if (!oldName.isEmpty()) {
            m_names.removeOne(oldName);
            for (auto& category : m_members) {
                if (category.toString() == oldName) {
                    category = name;
                }
            }
        }
        m_names.append(name);
        m_names.sort(Qt::CaseInsensitive);
        return true;
    }

    void remove(QString const& name) {
        m_names.removeOne(name);
        m_members.removeIf([&](auto it) { return it.value().toString() == name; });
    }

    void assign(QStringList const& mascots, QString const& name) {
        if (!name.isEmpty() && !m_names.contains(name)) {
            return;
        }
        for (auto const& mascot : mascots) {
            if (name.isEmpty()) {
                m_members.remove(mascot);
            } else {
                m_members.insert(mascot, name);
            }
        }
    }

private:
    QStringList m_names;
    QVariantMap m_members;
};
