#pragma once
#include "ports.hpp"
#include <optional>

namespace loom_ai::ports {
inline constexpr char modelCatalogKey[] = "loom.ai.model-catalog";

class ModelCatalogPort {
public:
    virtual ~ModelCatalogPort() = default;
    virtual bool supports(const QString& endpoint) const = 0;
    // nullopt permits the configured endpoint's saved credential. Empty forces
    // anonymous discovery. Nonempty input is transient and must never be saved.
    virtual plugin_runtime::Task<QStringList> discover(QString endpoint, quint64 settingsRevision,
        std::optional<QByteArray> credentialOverride, plugin_runtime::CancellationToken) = 0;
};
}
