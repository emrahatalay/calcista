#include "QSettingsStore.h"

namespace calc::infra {

QVariant QSettingsStore::value(const QString &key, const QVariant &fallback) const
{
    return m_settings.value(key, fallback);
}

void QSettingsStore::setValue(const QString &key, const QVariant &value)
{
    m_settings.setValue(key, value);
}

} // namespace calc::infra
