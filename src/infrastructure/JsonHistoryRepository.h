#pragma once

#include "JsonFile.h"

#include <ports/HistoryRepository.h>

namespace calc::infra {

class JsonHistoryRepository final : public app::HistoryRepository {
public:
    JsonHistoryRepository();

    [[nodiscard]] QList<app::HistoryEntry> load() override;
    void save(const QList<app::HistoryEntry> &entries) override;

private:
    JsonFile m_file;
};

} // namespace calc::infra
