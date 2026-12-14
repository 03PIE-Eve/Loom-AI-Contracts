#pragma once
#include "gateway.hpp"

namespace loom_ai::ports {
inline constexpr char retrySessionKey[] = "loom.ai.session.retry";

// A view of a retryable run in the selected session. The original prompt
// remains in SessionTurn. Attachment bytes never cross this port.
struct RetryOffer {
    QString sessionId, runId, model, endpoint, presetId;
    bool agent = false, image = false;
    QStringList attachmentNames, skillChoices;
    QByteArray token;
};

class RetrySessionPort {
public:
    virtual ~RetrySessionPort() = default;
    virtual QVector<RetryOffer> retries() const = 0;
    // Revalidate the original task and route on admission. One request ID
    // identifies one user confirmation, even if transport delivery repeats.
    virtual Task retry(QByteArray token, QString requestId, ModelRoute route) = 0;
};
}
