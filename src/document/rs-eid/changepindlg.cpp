// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include "changepindlg.h"

#include "agent/agentgateway.h"
#include "agent/cardcontroller.h"
#include "agent/errortext.h"
#include "agent/pinkeys.h"
#include "utils/buttonbox.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLatin1StringView>
#include <QPushButton>
#include <QStringList>
#include <QVBoxLayout>

#include <optional>

using LibreSCRS::AgentClient::CredentialKind;
using LibreSCRS::AgentClient::CredentialList;
using LibreSCRS::AgentClient::CredentialRecord;
using LibreSCRS::AgentClient::CredentialState;
using LibreSCRS::AgentClient::KeyInfo;
using LibreSCRS::AgentClient::ManagePinOptions;
using LibreSCRS::AgentClient::OperationPhase;
using LibreSCRS::AgentClient::PinResult;
using LibreSCRS::AgentClient::PinVerb;
using LibreSCRS::AgentClient::RecoveryPath;

namespace {

/// The credential's display name. The agent authors the label; the opaque id
/// is the only honest fallback when it authored none (the token section's own
/// rule, kept identical so one credential reads the same in both places).
[[nodiscard]] QString displayName(const CredentialRecord& credential)
{
    return credential.label.isEmpty() ? credential.id : credential.label;
}

/// What the credential secures, in the holder's words. An unrecognised wire
/// kind renders nothing rather than a guess — the label above it already says
/// what the agent calls this credential.
[[nodiscard]] QString kindText(CredentialKind kind)
{
    switch (kind) {
    case CredentialKind::User:
        return qtTrId("lc-pin-kind-user");
    case CredentialKind::Sign:
        return qtTrId("lc-pin-kind-sign");
    case CredentialKind::Puk:
        return qtTrId("lc-pin-kind-puk");
    case CredentialKind::Can:
        return qtTrId("lc-pin-kind-can");
    case CredentialKind::Unknown:
    default:
        return {};
    }
}

/// Lifecycle badge, sharing the token section's copy so the row a holder
/// right-clicked and the dialog it opened cannot disagree.
[[nodiscard]] QString stateText(CredentialState state)
{
    switch (state) {
    case CredentialState::Transport:
        return qtTrId("lc-eid-pin-transport");
    case CredentialState::Blocked:
        return qtTrId("lc-eid-pin-blocked");
    case CredentialState::NeedsChange:
        return qtTrId("lc-eid-pin-needs-change");
    case CredentialState::Operational:
    case CredentialState::Unknown:
    default:
        return {};
    }
}

/// The retry counter, in whichever of the two shapes the card reported.
[[nodiscard]] QString retriesText(const CredentialRecord& credential)
{
    if (!credential.retriesLeft.has_value())
        return {};
    return credential.retriesMax.has_value()
               ? qtTrId("lc-eid-pin-tries-remaining-of").arg(*credential.retriesLeft).arg(*credential.retriesMax)
               : qtTrId("lc-eid-pin-tries-remaining").arg(*credential.retriesLeft);
}

/// The separator every multi-part line in this dialog joins on — the same
/// middle dot the token section's rows use.
[[nodiscard]] QString joinParts(const QStringList& parts)
{
    return parts.join(QStringLiteral(" · "));
}

} // namespace

ChangePinDlg::ChangePinDlg(const CredentialRecord& record, librecelik::agent::AgentGateway* gateway,
                           const QString& cardId, QWidget* parent)
    : QDialog(parent), credential(record), gateway(gateway), cardId(cardId)
{
    const QString name = displayName(credential);
    // clang-format off
    const auto initT = qtTrId("lc-changepin-initialize-title"); // i18n-audit: ignore D1, modal dialog re-opened fresh after language switch
    // clang-format on
    const auto changeT = qtTrId("lc-changepin-change-title");
    setWindowTitle(credential.state == CredentialState::Transport ? initT.arg(name) : changeT.arg(name));
    setMinimumWidth(400);

    auto* layout = new QVBoxLayout(this);

    credentialLabel = new QLabel(this);
    credentialLabel->setObjectName(QStringLiteral("credentialLabel"));
    credentialLabel->setWordWrap(true);
    const QString kind = kindText(credential.kind);
    credentialLabel->setText(kind.isEmpty() ? name : joinParts({name, kind}));
    layout->addWidget(credentialLabel);

    stateLabel = new QLabel(this);
    stateLabel->setObjectName(QStringLiteral("stateLabel"));
    stateLabel->setWordWrap(true);
    refreshStateLine();
    layout->addWidget(stateLabel);

    guidanceLabel = new QLabel(this);
    guidanceLabel->setObjectName(QStringLiteral("guidanceLabel"));
    guidanceLabel->setWordWrap(true);
    guidanceLabel->setVisible(false); // filled from the record and the keys below
    layout->addWidget(guidanceLabel);

    // The whole point of this dialog: it says where the secrets will be asked
    // for, because they will not be asked for here.
    hintLabel = new QLabel(qtTrId("lc-pin-prompter-hint"), this);
    hintLabel->setObjectName(QStringLiteral("hintLabel"));
    hintLabel->setWordWrap(true);
    layout->addWidget(hintLabel);

    activateKeyCheck = new QCheckBox(qtTrId("lc-pin-activate-key-check"), this);
    activateKeyCheck->setObjectName(QStringLiteral("activateKeyCheck"));
    // Offered only when exactly one key waits behind this PIN: the option rides
    // the SAME mutation, so ticking it spares the holder a second prompt for a
    // code that has just been spent. Shown or hidden in applyVerbAvailability.
    activateKeyCheck->setVisible(false);
    layout->addWidget(activateKeyCheck);

    phaseLabel = new QLabel(this);
    phaseLabel->setObjectName(QStringLiteral("phaseLabel"));
    phaseLabel->setWordWrap(true);
    phaseLabel->setVisible(false); // nothing has happened yet
    layout->addWidget(phaseLabel);

    statusLabel = new QLabel(this);
    statusLabel->setObjectName(QStringLiteral("statusLabel"));
    statusLabel->setWordWrap(true);
    layout->addWidget(statusLabel);

    auto* verbRow = new QHBoxLayout;
    changeButton = new QPushButton(qtTrId("lc-pin-verb-change"), this);
    changeButton->setObjectName(QStringLiteral("changeButton"));
    unblockButton = new QPushButton(qtTrId("lc-pin-verb-unblock"), this);
    unblockButton->setObjectName(QStringLiteral("unblockButton"));
    activateButton = new QPushButton(qtTrId("lc-pin-verb-activate"), this);
    activateButton->setObjectName(QStringLiteral("activateButton"));
    verbRow->addWidget(changeButton);
    verbRow->addWidget(unblockButton);
    verbRow->addWidget(activateButton);
    verbRow->addStretch();
    layout->addLayout(verbRow);

    // A key waiting behind a PIN that is already in service is activated on
    // its own, one button per key.
    keyRow = new QVBoxLayout;
    layout->addLayout(keyRow);

    auto* buttonBox = new librecelik::ButtonBox(QDialogButtonBox::Close, this);
    layout->addWidget(buttonBox);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    connect(changeButton, &QPushButton::clicked, this, [this] { requestVerb(PinVerb::Change); });
    connect(unblockButton, &QPushButton::clicked, this, [this] { requestVerb(PinVerb::Unblock); });
    connect(activateButton, &QPushButton::clicked, this, [this] { requestVerb(PinVerb::ActivatePin); });

    applyVerbAvailability();

    // Modal hygiene lives HERE, not in the window that opened this dialog: a
    // card that leaves takes it along, and so does agent loss — the gateway
    // fans `cardRemoved` out over every card when presence drops.
    if (gateway != nullptr) {
        connect(gateway, &librecelik::agent::AgentGateway::cardRemoved, this,
                [this, cardId](const QString& removedCardId) {
                    if (removedCardId == cardId)
                        done(QDialog::Rejected);
                });
        // The keys and the record move while the dialog is open: keys arrive
        // after the listing, become unknown after an activation, and the
        // re-listing after every mutation carries this PIN's new state. Each
        // move re-derives the offers. The connections go with the controller.
        if (librecelik::agent::CardController* controller = gateway->cardController(cardId)) {
            connect(controller, &librecelik::agent::CardController::keysChanged, this,
                    [this] { applyVerbAvailability(); });
            connect(controller, &librecelik::agent::CardController::credentialsReady, this,
                    [this](const CredentialList& credentials) {
                        for (const CredentialRecord& fresh : credentials) {
                            if (fresh.id == credential.id) {
                                credential = fresh;
                                refreshStateLine();
                                break;
                            }
                        }
                        applyVerbAvailability();
                    });
        }
    }
}

ChangePinDlg::~ChangePinDlg() = default;

std::optional<QList<KeyInfo>> ChangePinDlg::currentKeys() const
{
    if (gateway == nullptr)
        return std::nullopt;
    // Asked afresh every time, never held: the gateway deletes a card's
    // controller when the card leaves.
    const librecelik::agent::CardController* controller = gateway->cardController(cardId);
    return controller != nullptr ? controller->keys() : std::nullopt;
}

void ChangePinDlg::refreshStateLine()
{
    QStringList stateParts;
    if (const QString state = stateText(credential.state); !state.isEmpty())
        stateParts << state;
    if (const QString retries = retriesText(credential); !retries.isEmpty())
        stateParts << retries;
    stateLabel->setText(joinParts(stateParts));
    stateLabel->setVisible(!stateParts.isEmpty());
}

void ChangePinDlg::applyVerbAvailability()
{
    // Visible == the record permits this verb. A verb the card cannot perform
    // is absent from the dialog rather than present and dead: an offer that
    // always fails is worse than no offer.
    const bool blocked = credential.state == CredentialState::Blocked;
    changeButton->setVisible(credential.canChange);
    // Only the holder-recoverable path is offered. An issuer process is not
    // something this dialog can start, and the guidance line says so instead.
    unblockButton->setVisible(credential.unblockable && credential.recovery == RecoveryPath::HolderViaPuk);
    activateButton->setVisible(credential.activatable);

    changeButton->setEnabled(!attemptInFlight && !blocked);
    unblockButton->setEnabled(!attemptInFlight);
    activateButton->setEnabled(!attemptInFlight && !blocked);
    activateKeyCheck->setEnabled(!attemptInFlight);

    const std::optional<QList<KeyInfo>> keys = currentKeys();
    const QList<KeyInfo> pinKeys = librecelik::agent::keysOfPin(credential, keys);

    // The combined step names a key only when there is exactly one to name,
    // and only alongside the PIN activation that carries it.
    combinedKey = credential.activatable ? librecelik::agent::combinedStepKey(credential, keys) : std::nullopt;
    if (combinedKey.has_value()) {
        QString label;
        for (const KeyInfo& key : pinKeys) {
            if (key.keyIdentity == *combinedKey)
                label = key.label;
        }
        activateKeyCheck->setText(label.isEmpty() ? qtTrId("lc-pin-activate-key-check")
                                                  : qtTrId("lc-pin-activate-named-key-check").arg(label));
    }
    activateKeyCheck->setVisible(combinedKey.has_value());

    // One button per key on offer; a key that left the offer keeps its
    // button, hidden — the same absent-not-dead rule as the verbs above.
    for (QPushButton* button : std::as_const(keyButtons))
        button->setVisible(false);
    for (const KeyInfo& key : librecelik::agent::keysOnOffer(credential, keys)) {
        QPushButton*& button = keyButtons[key.keyIdentity];
        if (button == nullptr) {
            button = new QPushButton(this);
            button->setObjectName(QStringLiteral("activateKey:%1").arg(QString::fromLatin1(key.keyIdentity.toHex())));
            const QByteArray identity = key.keyIdentity;
            connect(button, &QPushButton::clicked, this, [this, identity] { requestKeyActivation(identity); });
            keyRow->addWidget(button);
        }
        button->setText(key.label.isEmpty() ? qtTrId("lc-pin-verb-activate-signing-key")
                                            : qtTrId("lc-pin-verb-activate-key").arg(key.label));
        button->setVisible(true);
        button->setEnabled(!attemptInFlight && !blocked);
    }

    // Guidance: the blocked PIN's own, then that of each key waiting for a
    // step the agent cannot take for it.
    QStringList guidance;
    if (blocked) {
        if (const QString text = librecelik::agent::credentialGuidanceText(credential.blockedGuidanceKey,
                                                                           credential.blockedGuidanceFallback);
            !text.isEmpty())
            guidance << text;
    }
    for (const KeyInfo& key : pinKeys) {
        if (!key.activationPending || key.activatable)
            continue;
        if (const QString text =
                librecelik::agent::credentialGuidanceText(key.activationGuidanceKey, key.activationGuidanceFallback);
            !text.isEmpty() && !guidance.contains(text))
            guidance << text;
    }
    guidanceLabel->setText(guidance.join(QLatin1Char('\n')));
    guidanceLabel->setVisible(!guidance.isEmpty());
}

void ChangePinDlg::requestVerb(PinVerb verb)
{
    if (attemptInFlight)
        return;
    attemptInFlight = true;
    statusLabel->setStyleSheet(QString());
    statusLabel->clear();
    applyVerbAvailability();

    ManagePinOptions options;
    // `activateKey` is legal only alongside ActivatePin, and names a key only
    // when the box offering exactly that key is ticked; every other request
    // sends no options at all.
    if (verb == PinVerb::ActivatePin && combinedKey.has_value() && activateKeyCheck->isChecked())
        options.activateKey = *combinedKey;

    emit verbRequested(credential.id, verb, options);
}

void ChangePinDlg::requestKeyActivation(const QByteArray& keyIdentity)
{
    // The same in-flight discipline as the PIN verbs: one attempt at a time.
    if (attemptInFlight)
        return;
    attemptInFlight = true;
    statusLabel->setStyleSheet(QString());
    statusLabel->clear();
    applyVerbAvailability();
    emit keyActivationRequested(keyIdentity);
}

void ChangePinDlg::onPhase(OperationPhase phase)
{
    // The phase is the whole progress story a credential mutation has to tell:
    // its steps are not measurable in units, and a moving bar would sit on a
    // wait whose length is decided by a human at the prompter.
    phaseLabel->setText(librecelik::agent::phaseText(phase));
    phaseLabel->setVisible(true);
}

void ChangePinDlg::onPinResult(const PinResult& result)
{
    attemptInFlight = false;
    phaseLabel->setVisible(false);
    phaseLabel->clear();

    // The attempt is now history and the record moves with it: a blocked
    // result takes the change/activate verbs away before any fresh listing
    // arrives, and the counter the result carries replaces the one the dialog
    // opened with.
    if (result.blocked)
        credential.state = CredentialState::Blocked;
    if (result.retriesLeft.has_value())
        credential.retriesLeft = result.retriesLeft;

    QStringList parts;
    parts << librecelik::agent::outcomeText(result.outcome);
    if (result.retriesLeft.has_value())
        parts << qtTrId("lc-changepin-retries-remaining").arg(*result.retriesLeft);
    if (result.blocked)
        parts << qtTrId("lc-changepin-blocked");

    const bool ok = result.outcome == LibreSCRS::AgentClient::CredentialOutcome::Ok;
    statusLabel->setStyleSheet(ok ? QStringLiteral("color: green;") : QStringLiteral("color: red;"));
    statusLabel->setText(joinParts(parts));

    refreshStateLine();

    applyVerbAvailability();
}
