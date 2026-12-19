#pragma once

#include <ports/SettingsStore.h>

#include <QSettings>

namespace calc::infra {

class QSettingsStore final : public app::SettingsStore {
public:
    [[nodiscard]] QVariant value(const QString &key, const QVariant &fallback) const override;
    void setValue(const QString &key, const QVariant &value) override;

private:
    QSettings m_settings;
};

} // namespace calc::infra
