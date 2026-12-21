// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief Scripted `CardController` for offscreen GUI tests.
///
/// Test-only scaffolding: compiled into test targets, never shipped. Every
/// verb appends its own name to `callLog` and replays the scripted reply
/// synchronously, in the SAME order the live controller guarantees — the
/// ordering itself is asserted through `controllercontract.h`, which both this
/// fake and the live controller are pinned against.

#pragma once

#include "agent/cardcontroller.h"

#include <QList>
#include <QString>
#include <QStringList>

#include <cstdint>
#include <optional>

namespace librecelik::test::agent {

class FakeCardController : public librecelik::agent::CardController
{
    Q_OBJECT
public:
    explicit FakeCardController(QObject* parent = nullptr);

    // ---- scripted state -----------------------------------------------------
    QString scriptedCardId;
    QString scriptedReaderId;
    QString scriptedCardType;
    QString scriptedAtr;
    std::uint32_t scriptedCaps = 0;
    bool scriptedUnlockRequired = false;
    /// What `isResolving()` answers. Move it with `endResolution()` (which
    /// announces the end) or `endResolutionUnannounced()` (which does not).
    bool scriptedResolving = false;
    QList<LibreSCRS::AgentClient::FieldGroup> scriptedGroups;
    /// Engaged script => startRead() replays the merge emission: a FINAL
    /// groupReady with this group (key "photo") BEFORE identityReady, and
    /// identityReady carries it as the last group.
    std::optional<LibreSCRS::AgentClient::FieldGroup> scriptedPhotoGroup;
    QList<LibreSCRS::AgentClient::CertificateInfo> scriptedCerts;
    LibreSCRS::AgentClient::FieldGroup scriptedTokenInfo;
    LibreSCRS::AgentClient::CredentialList scriptedCredentials;
    LibreSCRS::AgentClient::PinResult scriptedPinResult;
    /// Replayed as `pinPhaseChanged` emissions from `managePin()`, in order,
    /// BEFORE the result — the same slice of the operation phase stream the
    /// live controller forwards from that verb and from no other.
    QList<LibreSCRS::AgentClient::OperationPhase> scriptedPinPhases;
    /// The localized line a failed read surfaces. Scripted by the caller from
    /// `librecelik::agent::errorText`, so a GUI suite asserts the SAME text the
    /// window renders rather than a literal of its own.
    QString scriptedError;
    /// The taxonomy value that rides with scriptedError. Defaults to a
    /// terminal one so an existing case still exercises the latch-and-drop
    /// path it was written for; a case about a retryable failure sets it.
    LibreSCRS::AgentClient::ErrorCode scriptedErrorCode = LibreSCRS::AgentClient::ErrorCode::CommunicationError;
    /// Engaged => the NEXT `startRead()` fails instead of reading (one-shot,
    /// as the name says — it clears itself). The failure replays the live
    /// controller's shape exactly: `errorOccurred` and NEVER `identityReady` —
    /// a read that failed produced no model, and the shared contract's
    /// expectError arm pins that.
    bool failNextRead = false;
    /// Engaged => `startRead()` records the call and emits nothing: a read
    /// still in flight, so the page that announced it is still on screen to be
    /// asserted.
    bool holdRead = false;
    /// What `keys()` answers; `std::nullopt` (the default) is "not known".
    std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> scriptedKeys;
    /// Records verb calls for assertions.
    QStringList callLog;

    // ---- scripting verbs -----------------------------------------------------
    /// Replace @ref scriptedKeys and announce it, as the live controller does
    /// when a read delivers keys or a mutation makes them unknown again.
    void setKeys(std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> keys);
    /// The agent finished recognising the card: `isResolving()` turns false
    /// and `resolutionEnded` fires, as a live property change delivers it.
    void endResolution();
    /// The same end, with the announcement lost (it preceded the client's
    /// subscription). `announceLostResolutionEnd()` delivers it later, as the
    /// client's re-discovery does.
    void endResolutionUnannounced();
    /// Fire the `resolutionEnded` that `endResolutionUnannounced()` held back,
    /// if any; nothing otherwise.
    void announceLostResolutionEnd();
    /// Emit `credentialsReady` with @p credentials, as a re-listing does.
    void announceCredentials(const LibreSCRS::AgentClient::CredentialList& credentials);

    // ---- CardController ------------------------------------------------------
    [[nodiscard]] QString cardId() const override;
    [[nodiscard]] QString readerId() const override;
    [[nodiscard]] QString cardType() const override;
    [[nodiscard]] QString atrHex() const override;
    [[nodiscard]] std::uint32_t capabilityBits() const override;
    [[nodiscard]] bool preReadUnlockRequired() const override;
    [[nodiscard]] bool isResolving() const override;
    [[nodiscard]] std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> keys() const override;

    void startRead() override;
    void requestCertificates() override;
    void requestTokenInfo() override;
    void requestCredentials() override;
    void managePin(const QString& pinId, LibreSCRS::AgentClient::PinVerb verb,
                   const LibreSCRS::AgentClient::ManagePinOptions& options = {}) override;
    /// Records `activateSigningKey:<hex identity>` and replays the scripted
    /// phases and result, as `managePin` does.
    void activateSigningKey(const QByteArray& keyIdentity) override;
    void cancel() override;

private:
    /// Replay @ref scriptedPinPhases for the mutation verb.
    void replayPinPhases();
    bool lostResolutionEnd = false;
};

} // namespace librecelik::test::agent
