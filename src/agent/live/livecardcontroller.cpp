// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include "agent/live/livecardcontroller.h"

#include "agent/errortext.h"
#include "agent/fieldmerge.h"
#include "agent/optionalsections.h" // the ONE spelling of the feature tokens
#include "agent/pinkeys.h"

#include <LibreSCRS/AgentClient/AgentCapabilities.h>
#include <LibreSCRS/AgentClient/AgentCard.h>
#include <LibreSCRS/AgentClient/AgentClient.h>
#include <LibreSCRS/AgentClient/AgentOperation.h>

#include <QLatin1StringView>

#include <memory>
#include <utility>

namespace librecelik::agent {

using LibreSCRS::AgentClient::AgentCard;
using LibreSCRS::AgentClient::AgentOperation;
using LibreSCRS::AgentClient::CallError;
using LibreSCRS::AgentClient::CredentialOutcome;
using LibreSCRS::AgentClient::ErrorCode;
using LibreSCRS::AgentClient::FieldGroup;
using LibreSCRS::AgentClient::OperationStatus;
/// `Cap` is a namespace of bit constants, not a type — an alias, not a
/// using-declaration.
namespace Cap = LibreSCRS::AgentClient::Cap;

namespace {

/// The localized line for a failed terminal. A stalled operation is the
/// client library's to end (it times the operation out with
/// `CallError::Timeout`), so it renders like any other failure.
[[nodiscard]] QString terminalText(AgentOperation* operation)
{
    return errorText(operation->errorCode(), operation->callError(), operation->messageKey(),
                     operation->messageFallback());
}

/// How many fields the model's photo group carries — the before/after measure
/// that says whether a merge actually added anything.
[[nodiscard]] qsizetype photoFieldCount(const QList<FieldGroup>& groups)
{
    for (const FieldGroup& group : groups) {
        if (group.key == QLatin1StringView("photo")) {
            return group.fields.size();
        }
    }
    return 0;
}

} // namespace

LiveCardController::LiveCardController(AgentCard* cardProxy, LibreSCRS::AgentClient::AgentClient* agentClient,
                                       QObject* parent)
    : CardController(parent), card(cardProxy), client(agentClient)
{
    if (card.isNull()) {
        return;
    }
    // cardType() is empty until a read resolves a multi-candidate card, and
    // plugin dispatch keys on it, so the flip is a first-class event rather
    // than something a consumer polls for.
    connect(card.data(), &AgentCard::cardTypeChanged, this, [this] {
        if (!card.isNull()) {
            Q_EMIT cardTypeResolved(card->cardType());
        }
    });
    // The client reports the end of resolution however it learned it — a
    // live property change, the first read after subscribing (asked again a
    // few times if it fails), or a re-discovery. If none of them sees it, a
    // window waiting on it waits for the card's next change.
    connect(card.data(), &AgentCard::resolutionEnded, this, &CardController::resolutionEnded);
}

LiveCardController::~LiveCardController() = default;

QString LiveCardController::cardId() const
{
    return card.isNull() ? QString() : card->id();
}

QString LiveCardController::readerId() const
{
    return card.isNull() ? QString() : card->readerId();
}

QString LiveCardController::cardType() const
{
    return card.isNull() ? QString() : card->cardType();
}

QString LiveCardController::atrHex() const
{
    return card.isNull() ? QString() : card->atrHex();
}

std::uint32_t LiveCardController::capabilityBits() const
{
    return card.isNull() ? Cap::None : LibreSCRS::AgentClient::capabilityBits(card->capabilities());
}

bool LiveCardController::isResolving() const
{
    return !card.isNull() && card->isResolving();
}

bool LiveCardController::preReadUnlockRequired() const
{
    return !card.isNull() && LibreSCRS::AgentClient::preReadUnlockRequired(card->preReadAuth());
}

std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> LiveCardController::keys() const
{
    return knownKeys;
}

void LiveCardController::startRead()
{
    if (card.isNull()) {
        failRead(cardGoneText(), ErrorCode::CardRemoved);
        return;
    }

    AgentOperation* operation = card->readIdentity();
    track(operation);
    // Progressive delivery straight through: the client's groups are already
    // the LC field model, so there is nothing to convert on this path.
    connect(operation, &AgentOperation::groupReady, this, &CardController::groupReady);

    connect(operation, &AgentOperation::finished, this, [this, operation] {
        forget(operation);
        const bool ok = operation->status() == OperationStatus::Ok;
        const QString failure = ok ? QString() : terminalText(operation);
        QList<FieldGroup> groups = operation->identityResult();
        operation->deleteLater();

        if (!ok) {
            failRead(failure, operation->errorCode());
            return;
        }
        chainPhoto(std::move(groups));
    });
}

void LiveCardController::chainPhoto(QList<FieldGroup> groups)
{
    // Gated on IdentityData because that is the capability the agent gates
    // GetPhoto on: asking a PKI-only card for a portrait buys a refusal, not a
    // photo, and would turn a healthy read into an error line.
    if (card.isNull() || !LibreSCRS::AgentClient::has(capabilityBits(), Cap::IdentityData)) {
        finishRead(groups, false);
        return;
    }

    AgentOperation* operation = card->getPhoto();
    track(operation);

    connect(operation, &AgentOperation::finished, this, [this, operation, groups = std::move(groups)]() mutable {
        forget(operation);
        bool merged = false;
        if (operation->status() == OperationStatus::Ok) {
            const qsizetype before = photoFieldCount(groups);
            groups = mergePhotoIntoGroups(std::move(groups), operation->takePhotos());
            merged = photoFieldCount(groups) > before;
        }
        // A failed or empty photo fetch is NOT a failed read: the
        // identity model is complete and a card without a portrait
        // renders the placeholder. Failing here would throw away a
        // successful read over its least essential field.
        operation->deleteLater();
        finishRead(groups, merged);
    });
}

void LiveCardController::finishRead(const QList<FieldGroup>& groups, bool photoMerged)
{
    if (photoMerged) {
        // The photo group is streamed FIRST, as the final groupReady: a
        // progressive consumer never sees it otherwise (it arrives from a
        // separate operation, after identity streaming has ended), and would
        // render photoless forever.
        for (const FieldGroup& group : groups) {
            if (group.key == QLatin1StringView("photo")) {
                Q_EMIT groupReady(group);
                break;
            }
        }
    }
    Q_EMIT identityReady(groups);
}

void LiveCardController::failRead(const QString& message, ErrorCode code)
{
    Q_EMIT errorOccurred(message, code);
}

void LiveCardController::requestCertificates()
{
    if (card.isNull()) {
        Q_EMIT errorOccurred(cardGoneText(), ErrorCode::CardRemoved);
        return;
    }

    // Opportunistic warm alongside the read it accompanies: the agent dedups
    // overlapping certificate reads onto one card read, so this costs nothing
    // here and leaves the agent's cache warm for the next consumer of this
    // card — including a different component of the same desktop session.
    card->warmCertificates();

    AgentOperation* operation = card->readCertificates();
    track(operation);
    // The keys ride this read. It is an operation of its own: a mutation or
    // a re-listing does not cancel it; only cancel() does.
    keysReadInFlight = operation;

    connect(operation, &AgentOperation::finished, this, [this, operation, generation = keysGeneration] {
        forget(operation);
        if (keysReadInFlight == operation) {
            keysReadInFlight = nullptr;
        }
        if (operation->status() == OperationStatus::Ok) {
            // Keys first: a consumer handed the certificates can already
            // tell which of them offer a key.
            // A read that began before the keys were made stale describes
            // them as they were: its keys are not taken, and the listing
            // that follows the change reads them afresh.
            if (generation == keysGeneration) {
                knownKeys = operation->keysResult();
                keysRead = true;
                Q_EMIT keysChanged();
            }
            Q_EMIT certificatesReady(operation->certificatesResult());
        } else {
            // A failed or cancelled read leaves the keys as they were —
            // unknown unless an earlier read succeeded — and the next
            // listing asks again.
            Q_EMIT errorOccurred(terminalText(operation), operation->errorCode());
        }
        operation->deleteLater();
    });
}

void LiveCardController::requestTokenInfo()
{
    // Feature double-guard. An agent predating token info refuses the verb
    // LOUDLY (the client fails ReadTokenInfo at entry), so without this gate
    // every insertion against such an agent surfaces a capability error for a
    // block LC should simply not show. The empty group is a SUCCESS shape.
    if (client == nullptr || !client->hasFeature(kTokenInfoFeature)) {
        Q_EMIT tokenInfoReady(FieldGroup{QStringLiteral("token"), {}, {}});
        return;
    }
    if (card.isNull()) {
        Q_EMIT errorOccurred(cardGoneText(), ErrorCode::CardRemoved);
        return;
    }

    AgentOperation* operation = card->readTokenInfo();
    track(operation);

    connect(operation, &AgentOperation::finished, this, [this, operation] {
        forget(operation);
        if (operation->status() == OperationStatus::Ok) {
            // readTokenInfo binds the SAME accessor readIdentity() does: a
            // single "token" group. A plugin without token info answers a
            // present-but-empty group, which is still a success.
            FieldGroup tokenGroup{QStringLiteral("token"), {}, {}};
            const QList<FieldGroup> groups = operation->identityResult();
            for (const FieldGroup& group : groups) {
                if (group.key == QLatin1StringView("token")) {
                    tokenGroup = group;
                    break;
                }
            }
            Q_EMIT tokenInfoReady(tokenGroup);
        } else {
            // An ancillary surface hides on failure, exactly like the
            // absent-feature guard above — errorOccurred is the READ's
            // channel, and the window kills a still-spinning page on it
            // (caught on the hardware bench: a per-card refusal raced the
            // running identity read and released its page).
            Q_EMIT tokenInfoReady(FieldGroup{QStringLiteral("token"), {}, {}});
        }
        operation->deleteLater();
    });
}

void LiveCardController::requestCredentials()
{
    listCredentials({});
}

void LiveCardController::listCredentials(std::function<void(bool)> onListed)
{
    // A refused listing still answers the continuation: a caller waiting to
    // retry must learn it never got a snapshot, not wait forever.
    const auto refuse = [this, &onListed]() {
        if (onListed) {
            onListed(false);
        }
        listingEnded(false);
    };
    // The same double-guard as token info: the socket transport drops
    // credential frames against an agent that never advertised them, so an
    // ungated listing is an error line for a section LC should hide.
    if (client == nullptr || !client->hasFeature(kCredentialsFeature)) {
        Q_EMIT credentialsReady({});
        refuse();
        return;
    }
    if (card.isNull()) {
        Q_EMIT errorOccurred(cardGoneText(), ErrorCode::CardRemoved);
        refuse();
        return;
    }

    AgentOperation* operation = card->listCredentials();
    track(operation);

    connect(operation, &AgentOperation::finished, this, [this, operation, onListed = std::move(onListed)] {
        forget(operation);
        const bool listed = operation->status() == OperationStatus::Ok;
        if (listed) {
            // An empty list is a legitimate result, not a missing one.
            Q_EMIT credentialsReady(operation->credentialsResult());
        } else {
            // Same hide-on-failure posture as token info above: the
            // credentials block simply does not render, and the page the
            // identity read is filling stays alive.
            Q_EMIT credentialsReady({});
        }
        operation->deleteLater();
        if (onListed) {
            onListed(listed);
        }
        listingEnded(listed);
    });
}

void LiveCardController::listingEnded(bool listed)
{
    if (!listed) {
        // No fresh listing, so a held-back activation would be refused the
        // same way: its first outcome is the final one after all.
        if (heldKeyActivation.has_value()) {
            const LibreSCRS::AgentClient::PinResult first = heldKeyResult.value_or(LibreSCRS::AgentClient::PinResult{});
            heldKeyActivation.reset();
            heldKeyResult.reset();
            keyRetryUsed = false;
            Q_EMIT pinResultReady(first);
        }
        return;
    }
    switch (afterListing(heldKeyActivation.has_value(), keysRead, !keysReadInFlight.isNull())) {
    case AfterListing::Retry: {
        const QByteArray identity = *heldKeyActivation;
        heldKeyActivation.reset();
        heldKeyResult.reset();
        activateSigningKey(identity);
        break;
    }
    case AfterListing::ReadKeys:
        // Keys are read from the certificates, and the agent reads those only
        // from a card that has them.
        if (LibreSCRS::AgentClient::has(capabilityBits(), Cap::Pki)) {
            requestCertificates();
        }
        break;
    case AfterListing::Nothing:
        break;
    }
}

void LiveCardController::forgetKeys()
{
    ++keysGeneration;
    // A read still in flight is now stale and no longer counts as the read
    // that will deliver the keys: the next listing starts a fresh one.
    keysReadInFlight = nullptr;
    knownKeys.reset();
    keysRead = false;
    Q_EMIT keysChanged();
}

void LiveCardController::managePin(const QString& pinId, LibreSCRS::AgentClient::PinVerb verb,
                                   const LibreSCRS::AgentClient::ManagePinOptions& options)
{
    if (card.isNull()) {
        Q_EMIT errorOccurred(cardGoneText(), ErrorCode::CardRemoved);
        return;
    }
    AgentOperation* operation = card->managePin(pinId, verb, options);
    track(operation);
    // The mutation's phase stream is forwarded to the human as well as to the
    // watchdog: this is the one verb where the wait is long, interactive, and
    // owned by a dialog that has a row to put it in.
    connect(operation, &AgentOperation::phaseChanged, this, &CardController::pinPhaseChanged);

    connect(operation, &AgentOperation::finished, this, [this, operation, pinId, verb, options] {
        forget(operation);
        // The agent forgets a card's credential listing after an idle window,
        // and a dialog left open across it still holds the ids from before.
        // That refusal carries its own name so a client can re-list and try
        // again instead of showing a failure repeating would have fixed —
        // nothing was presented to the card, so the retry costs no attempt.
        // Once only: a second identical refusal is a real disagreement, not a
        // stale snapshot.
        const bool staleIds = operation->syncError() == LibreSCRS::AgentClient::SyncError::UnknownCredential;
        const auto result = operation->pinResult(); // read BEFORE scheduling deletion
        operation->deleteLater();
        if (staleIds && !pinRetryUsed) {
            pinRetryUsed = true;
            // The retry waits for the listing to COMPLETE. The agent writes its
            // snapshot at the end of the read, and resolves a mutation's pinId
            // against the cache at method entry -- so a retry issued in this
            // turn would draw the very same refusal, every time.
            listCredentials([this, pinId, verb, options](bool listed) {
                if (listed) {
                    managePin(pinId, verb, options);
                    return;
                }
                // No fresh snapshot, so the ids are still unresolvable and
                // repeating would refuse again. Deliver the outcome the caller
                // is waiting on rather than leaving the dialog spinning.
                pinRetryUsed = false;
                Q_EMIT pinResultReady({});
                if (verb == LibreSCRS::AgentClient::PinVerb::ActivatePin && !options.activateKey.isEmpty()) {
                    forgetKeys();
                }
            });
            return;
        }
        pinRetryUsed = false;
        // ALWAYS: the client delivers a PinResult even for the soft-fail
        // outcomes that finish Error (a wrong PIN, a blocked credential), and
        // the outcome — with its retry counter — is exactly what the caller
        // must render. An error line here would hide it behind a generic
        // failure.
        Q_EMIT pinResultReady(result);
        // A mutation that named a key changed what the card says about that
        // key: the keys are unknown until the listing below reads them again.
        if (verb == LibreSCRS::AgentClient::PinVerb::ActivatePin && !options.activateKey.isEmpty()) {
            forgetKeys();
        }
        // Mandatory re-list: a mutation may have changed a counter, a state,
        // or the credential set itself, and no other event announces that.
        requestCredentials();
    });
}

void LiveCardController::activateSigningKey(const QByteArray& keyIdentity)
{
    if (card.isNull()) {
        Q_EMIT errorOccurred(cardGoneText(), ErrorCode::CardRemoved);
        return;
    }
    AgentOperation* operation = card->activateSigningKey(keyIdentity);
    track(operation);
    // The same human-facing phase stream as managePin: the wait is the same
    // kind of wait, at the same prompter.
    connect(operation, &AgentOperation::phaseChanged, this, &CardController::pinPhaseChanged);

    connect(operation, &AgentOperation::finished, this, [this, operation, keyIdentity] {
        forget(operation);
        const auto result = operation->pinResult(); // read BEFORE scheduling deletion
        operation->deleteLater();
        // The agent finds the key in its last listing of the card, which it
        // forgets after an idle window, and answers a key it cannot find
        // Unsupported without prompting. So the first Unsupported may only
        // mean that listing expired: it is not shown, and the activation is
        // repeated once, after a fresh listing has COMPLETED (listingEnded).
        // Nothing was presented to the card, so the repeat costs nothing.
        if (result.outcome == CredentialOutcome::Unsupported && !keyRetryUsed) {
            keyRetryUsed = true;
            heldKeyActivation = keyIdentity;
            heldKeyResult = result;
            requestCredentials();
            return;
        }
        keyRetryUsed = false;
        heldKeyActivation.reset();
        heldKeyResult.reset();
        Q_EMIT pinResultReady(result);
        // The key's state changed, or may have: unknown until the listing
        // below reads the keys again.
        forgetKeys();
        requestCredentials();
    });
}

void LiveCardController::cancel()
{
    // A held-back activation dies with the operations it waited behind, and
    // so does any key read: whatever it delivers is not taken.
    ++keysGeneration;
    keysReadInFlight = nullptr;
    keyRetryUsed = false;
    heldKeyActivation.reset();
    heldKeyResult.reset();
    // A copy, because cancelling may terminate an operation synchronously
    // enough to reach forget() and mutate the list under the loop.
    const QList<QPointer<AgentOperation>> pending = inFlight;
    for (const QPointer<AgentOperation>& operation : pending) {
        if (!operation.isNull()) {
            operation->cancel();
        }
    }
}

void LiveCardController::track(AgentOperation* operation)
{
    inFlight.append(operation);
}

void LiveCardController::forget(AgentOperation* operation)
{
    inFlight.removeAll(QPointer<AgentOperation>(operation));
}

} // namespace librecelik::agent
