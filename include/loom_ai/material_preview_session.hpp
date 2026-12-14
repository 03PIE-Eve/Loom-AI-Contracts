#pragma once
#include "session.hpp"

namespace loom_ai::ports {
inline constexpr char materialPreviewSessionKey[] = "loom.ai.session.material-preview";

struct MaterialReference {
    QString historyId, sessionId, runId, materialId, name;
    QByteArray sha256;
    bool cited = false;
};

// Current conversation metadata only. Resolve approved UTF-8 snapshot bytes
// on demand after checking the original history, run, material and digest.
class MaterialPreviewSessionPort {
public:
    virtual ~MaterialPreviewSessionPort() = default;
    virtual QVector<MaterialReference> materials(QString sessionId) const = 0;
    virtual Task preview(MaterialReference, std::shared_ptr<QByteArray>) = 0;
};
}
