#pragma once

#include "JsonFile.h"

#include <ports/VariableRepository.h>

namespace calc::infra {

class JsonVariableRepository final : public app::VariableRepository {
public:
    JsonVariableRepository();

    [[nodiscard]] QMap<QString, QString> load() override;
    void save(const QMap<QString, QString> &variables) override;

private:
    JsonFile m_file;
};

} // namespace calc::infra
