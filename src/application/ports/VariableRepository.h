#pragma once

#include <QMap>
#include <QString>

namespace calc::app {

class VariableRepository {
public:
    virtual ~VariableRepository() = default;
    /// ad -> Decimal::toString() değeri
    [[nodiscard]] virtual QMap<QString, QString> load() = 0;
    virtual void save(const QMap<QString, QString> &variables) = 0;
};

} // namespace calc::app
