#pragma once

#include <QDateTime>
#include <QList>
#include <QString>

namespace calc::app {

struct HistoryEntry {
    /// Kanonik ifade (ondalık '.', argüman ';'); görüntüleme sırasında yerelleştirilir.
    QString expression;
    /// Decimal::toString() çıktısı, tam duyarlıklı.
    QString value;
    QDateTime time;
};

class HistoryRepository {
public:
    virtual ~HistoryRepository() = default;
    [[nodiscard]] virtual QList<HistoryEntry> load() = 0;
    virtual void save(const QList<HistoryEntry> &entries) = 0;
};

} // namespace calc::app
