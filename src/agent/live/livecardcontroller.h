// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief The production `CardController`: one card's flows over the agent
///        client, in the LC vocabulary the GUI consumes.
///
/// Adds two things the client deliberately does not provide. The photo MERGE: the wire delivers a portrait through a
/// second operation, and every LC surface consumes it as a field of the identity model, so the read is not finished
/// until the two are one model. And the FEATURE GATE on the optional sections: against an agent predating token info /
/// credentials the client refuses those verbs LOUDLY, which would surface as an error on every insertion for surfaces
/// LC should simply not show.

#pragma once

#include "agent/cardcontroller.h"

#include <LibreSCRS/AgentClient/Types.h>

#include <QList>
#include <QPointer>
#include <QString>

#include <cstdint>
#include <functional>
#include <optional>

namespace LibreSCRS::AgentClient {
class AgentCard;
class AgentClient;
class AgentOperation;
} // namespace LibreSCRS::AgentClient

namespace librecelik::agent {

class LiveCardController final : public CardController
{
    Q_OBJECT
public:
    LiveCardController(LibreSCRS::AgentClient::AgentCard* card, LibreSCRS::AgentClient::AgentClient* client,
                       QObject* parent = nullptr);
    ~LiveCardController() override;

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
    void activateSigningKey(const QByteArray& keyIdentity) override;
    void cancel() override;

private:
    /// Remember @p operation so `cancel()` can reach it; forgotten again when
    /// it terminates.
    void track(LibreSCRS::AgentClient::AgentOperation* operation);
    void forget(LibreSCRS::AgentClient::AgentOperation* operation);

    /// The identity read's second half: fetch the portrait (when the card
    /// carries identity data at all), merge it into @p groups, and finish.
    void chainPhoto(QList<LibreSCRS::AgentClient::FieldGroup> groups);
    /// Emit the completed read. @p photoMerged streams the merged photo group
    /// as a FINAL `groupReady` first — the progressive path cannot carry it
    /// otherwise. The merge happens before the dispatch, never after it.
    void finishRead(const QList<LibreSCRS::AgentClient::FieldGroup>& groups, bool photoMerged);
    /// Start a credential listing and run @p onListed when it COMPLETES, told
    /// whether it succeeded. Completion is the point the agent's snapshot
    /// exists: it writes the snapshot at the end of the read, so a mutation
    /// issued merely because a listing was ISSUED is refused exactly as if
    /// nothing had been listed.
    void listCredentials(std::function<void(bool)> onListed);
    /// The end of every listing, after `credentialsReady` and after the
    /// listing's own continuation: the one place a held-back key activation
    /// is repeated and the keys are read (`afterListing`), and where a
    /// held-back first refusal is finally shown when no listing came of it.
    void listingEnded(bool listed);
    /// The keys are unknown again until the next read: a mutation that named
    /// a key has changed what the card would say about it.
    void forgetKeys();

    /// The read-path failure shape: one localized line, then the terminal.
    /// One re-list-and-retry is allowed per managePin request. The agent's
    /// credential snapshot expires on an idle window, and a dialog left open
    /// across it holds ids the agent has already forgotten -- the refusal is
    /// named UnknownCredential precisely so a client can re-list and try again
    /// rather than show the holder a failure that repeating would have fixed.
    /// One, not a loop: a second identical refusal is a real disagreement.
    bool pinRetryUsed = false;

    /// The keys of the last successful certificate read (`keys()`), whether
    /// that read happened, and the read in flight, if any.
    std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> knownKeys;
    bool keysRead = false;
    QPointer<LibreSCRS::AgentClient::AgentOperation> keysReadInFlight;
    /// Moves whenever what the keys were may have changed (`forgetKeys()`,
    /// `cancel()`). A read started under an older value still delivers its
    /// certificates, but its keys are stale and are not taken.
    quint64 keysGeneration = 0;
    /// One repeat per key activation. The agent looks the key up in its last
    /// listing of the card, which it forgets after an idle window, so a first
    /// `Unsupported` may only mean that listing expired: the identity waits
    /// here for a fresh listing (and that first outcome with it, shown only
    /// if no listing comes). The flag stays set until the final outcome, so a
    /// second `Unsupported` is final.
    bool keyRetryUsed = false;
    std::optional<QByteArray> heldKeyActivation;
    std::optional<LibreSCRS::AgentClient::PinResult> heldKeyResult;

    void failRead(const QString& message, LibreSCRS::AgentClient::ErrorCode code);

    /// The card is DELETED by the client on removal while queued slots may
    /// still run, so it is held weakly and null-checked at every use — never a
    /// raw cached pointer.
    QPointer<LibreSCRS::AgentClient::AgentCard> card;
    /// Owned by the process-wide shared client the gateway holds alive, and
    /// the gateway parents this controller, so it cannot dangle here. Used for
    /// the feature membership checks only.
    LibreSCRS::AgentClient::AgentClient* client = nullptr;

    /// In-flight operations, weakly held: the client parents them to the card
    /// and sweeps them when the card vanishes.
    QList<QPointer<LibreSCRS::AgentClient::AgentOperation>> inFlight;
};

} // namespace librecelik::agent
