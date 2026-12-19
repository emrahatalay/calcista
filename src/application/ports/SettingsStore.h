#pragma once

#include <QString>
#include <QVariant>

namespace calc::app {

class SettingsStore {
public:
    virtual ~SettingsStore() = default;
    [[nodiscard]] virtual QVariant value(const QString &key, const QVariant &fallback) const = 0;
    virtual void setValue(const QString &key, const QVariant &value) = 0;
};

} // namespace calc::app
