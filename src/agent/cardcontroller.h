// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#pragma once
#include <LibreSCRS/AgentClient/AgentCapabilities.h> // PreReadAuth, Cap::, UiState
#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/ErrorCode.h>
#include <LibreSCRS/AgentClient/OperationPhase.h>
#include <LibreSCRS/AgentClient/SignOptions.h> // PinVerb, ManagePinOptions
#include <LibreSCRS/AgentClient/Types.h>
#include <QByteArray>
#include <QList>
#include <QObject>

#include <optional>

namespace librecelik::agent {

class CardController : public QObject
{
    Q_OBJECT
public:
    explicit CardController(QObject* parent = nullptr);
    ~CardController() override;

    [[nodiscard]] virtual QString cardId() const = 0;
    [[nodiscard]] virtual QString readerId() const = 0;
    [[nodiscard]] virtual QString cardType() const = 0; // G10, empty until resolved
    [[nodiscard]] virtual QString atrHex() const = 0;   // uppercase, no separators
    [[nodiscard]] virtual std::uint32_t capabilityBits() const = 0;
    /// Whether the card wants an unlock (CAN, MRZ, or a method this build
    /// cannot name) before its identity can be read. An unknown method counts
    /// as one: reading such a card as if it needed nothing would start a read
    /// the holder never unlocked.
    [[nodiscard]] virtual bool preReadUnlockRequired() const = 0;
    /// Whether the agent is still recognising the card. While it is, the
    /// capabilities, the unlock question and the card type mean nothing yet,
    /// so the card must not be judged; `resolutionEnded()` reports the end.
    [[nodiscard]] virtual bool isResolving() const = 0;
    /// The keys the card's last successful certificate read described, or
    /// `std::nullopt` while they are unknown: not read yet, a read still in
    /// flight, a read that failed or was cancelled, and after a mutation that
    /// named a key until the next read. `keysChanged()` reports every move.
    [[nodiscard]] virtual std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> keys() const = 0;

    /// ReadIdentity (streams groupReady) then GetPhoto; the controller merges
    /// the photo into the final field model before identityReady.
    virtual void startRead() = 0;
    virtual void requestCertificates() = 0; // + warmCertificates opportunistically
    virtual void requestTokenInfo() = 0;
    virtual void requestCredentials() = 0;
    virtual void managePin(const QString& pinId, LibreSCRS::AgentClient::PinVerb verb,
                           const LibreSCRS::AgentClient::ManagePinOptions& options = {}) = 0;
    /// Activate the key @p keyIdentity (`KeyInfo::keyIdentity`) with the PIN
    /// that protects it. The outcome arrives as `pinResultReady`, the
    /// progress as `pinPhaseChanged`, exactly as for `managePin`.
    virtual void activateSigningKey(const QByteArray& keyIdentity) = 0;
    virtual void cancel() = 0;

signals:
    void groupReady(const LibreSCRS::AgentClient::FieldGroup& group);
    void identityReady(const QList<LibreSCRS::AgentClient::FieldGroup>& groups);
    void certificatesReady(const QList<LibreSCRS::AgentClient::CertificateInfo>& certs);
    void tokenInfoReady(const LibreSCRS::AgentClient::FieldGroup& tokenGroup);
    void credentialsReady(const LibreSCRS::AgentClient::CredentialList& credentials);
    void pinResultReady(const LibreSCRS::AgentClient::PinResult& result);
    /// `keys()` moved: they arrived, or became unknown again.
    void keysChanged();
    /// Progress of a MUTATION only — `managePin`.
    /// The credential dialog is the sole consumer and it renders one phase
    /// row, so the read/certificate/token verbs deliberately stay silent here:
    /// a card read repainting that row would say the dialog is doing something
    /// it is not. The operation's own phase stream still feeds the watchdog on
    /// every verb; this signal is the slice of it a human is shown.
    void pinPhaseChanged(LibreSCRS::AgentClient::OperationPhase phase);
    void cardTypeResolved(const QString& cardType);
    /// `isResolving()` went from true to false: the card can be judged now.
    void resolutionEnded();
    /// @p code is the agent's taxonomy value behind @p localizedMessage. The
    /// window needs it to tell a failure a holder can retry (an entry window
    /// that expired, a dismissed prompt) from one that repeating cannot fix,
    /// because it drops the card's page on failure and only a re-insertion
    /// brings it back.
    void errorOccurred(const QString& localizedMessage,
                       LibreSCRS::AgentClient::ErrorCode code); // via errortext
};

} // namespace librecelik::agent
