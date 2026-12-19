#include "AppContext.h"

#include <QCoreApplication>

namespace calc::app {

AppContext::AppContext(SettingsStore &settingsStore, HistoryRepository &historyRepository,
                       VariableRepository &variableRepository, QObject *parent)
    : QObject(parent)
    , m_settings(settingsStore)
    , m_history(historyRepository, m_settings)
    , m_variables(variableRepository, m_settings)
    , m_calculator(m_settings, m_history, m_variables)
    , m_programmer(m_settings)
    , m_graph(m_settings, m_variables)
    , m_converter(m_settings)
{
}

bool AppContext::isMobile()
{
#if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
    return true;
#else
    return false;
#endif
}

QString AppContext::version()
{
    return QCoreApplication::applicationVersion();
}

} // namespace calc::app
