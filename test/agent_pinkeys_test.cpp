// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief Which keys a PIN guards and offers, and the one decision after a
///        listing — the rules the credential dialog, the token section and the
///        live controller all take from `agent/pinkeys.h`.

#include "agent/pinkeys.h"

#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/Types.h>

#include <QByteArray>
#include <QList>

#include <gtest/gtest.h>

#include <optional>

using librecelik::agent::AfterListing;
using librecelik::agent::afterListing;
using librecelik::agent::combinedStepKey;
using librecelik::agent::keysOfPin;
using librecelik::agent::keysOnOffer;
using LibreSCRS::AgentClient::CredentialRecord;
using LibreSCRS::AgentClient::CredentialState;
using LibreSCRS::AgentClient::KeyInfo;

namespace {

KeyInfo keyWith(char seed, bool pending, bool activatable)
{
    KeyInfo key;
    key.keyIdentity = QByteArray(32, seed);
    key.label = QStringLiteral("key %1").arg(QLatin1Char(seed));
    key.activationPending = pending;
    key.activatable = activatable;
    return key;
}

CredentialRecord pinProtecting(const QList<QByteArray>& protects, CredentialState state)
{
    CredentialRecord record;
    record.id = QStringLiteral("pin-1");
    record.state = state;
    record.protects = protects;
    return record;
}

QList<QByteArray> identitiesOf(const QList<KeyInfo>& keys)
{
    QList<QByteArray> identities;
    for (const KeyInfo& key : keys)
        identities << key.keyIdentity;
    return identities;
}

} // namespace

TEST(PinKeys, KeysOfAPinFollowItsProtectsAndSkipUnknownIdentities)
{
    const KeyInfo a = keyWith('a', true, true);
    const KeyInfo b = keyWith('b', false, false);
    const KeyInfo c = keyWith('c', true, true);
    const QList<KeyInfo> card{a, b, c};

    // keysOfPin: the order of `protects`, an identity no key describes skipped,
    // a key the PIN does not protect left out, nothing while keys are unknown.
    const CredentialRecord pin =
        pinProtecting({c.keyIdentity, QByteArray(32, 'z'), a.keyIdentity}, CredentialState::Operational);
    EXPECT_EQ(identitiesOf(keysOfPin(pin, card)), (QList<QByteArray>{c.keyIdentity, a.keyIdentity}));
    EXPECT_TRUE(keysOfPin(pin, std::nullopt).isEmpty());

    // keysOnOffer: only pending AND activatable keys, behind a PIN that is not
    // in its transport state; nothing while keys are unknown.
    const CredentialRecord operational =
        pinProtecting({a.keyIdentity, b.keyIdentity, c.keyIdentity}, CredentialState::Operational);
    EXPECT_EQ(identitiesOf(keysOnOffer(operational, card)), (QList<QByteArray>{a.keyIdentity, c.keyIdentity}));
    const CredentialRecord transport = pinProtecting({a.keyIdentity}, CredentialState::Transport);
    EXPECT_TRUE(keysOnOffer(transport, card).isEmpty());
    EXPECT_TRUE(keysOnOffer(operational, std::nullopt).isEmpty());
    const KeyInfo pendingOnly = keyWith('p', true, false);
    const KeyInfo activatableOnly = keyWith('q', false, true);
    EXPECT_TRUE(
        keysOnOffer(pinProtecting({pendingOnly.keyIdentity, activatableOnly.keyIdentity}, CredentialState::Operational),
                    QList<KeyInfo>{pendingOnly, activatableOnly})
            .isEmpty());

    // combinedStepKey: exactly one key on offer names it; none, two, or
    // unknown keys name none.
    EXPECT_EQ(combinedStepKey(transport, card), std::optional<QByteArray>(a.keyIdentity));
    EXPECT_EQ(combinedStepKey(pinProtecting({b.keyIdentity}, CredentialState::Transport), card), std::nullopt);
    EXPECT_EQ(combinedStepKey(pinProtecting({a.keyIdentity, c.keyIdentity}, CredentialState::Transport), card),
              std::nullopt);
    EXPECT_EQ(combinedStepKey(transport, std::nullopt), std::nullopt);

    // afterListing: a held-back retry goes first and alone, even with the
    // keys unread; unread keys with no read running are read; a read in
    // flight or keys already read leave nothing to do. A failed or cancelled
    // read leaves the keys unread, so the next listing asks again.
    EXPECT_EQ(afterListing(true, false, false), AfterListing::Retry);
    EXPECT_EQ(afterListing(true, true, false), AfterListing::Retry);
    EXPECT_EQ(afterListing(true, false, true), AfterListing::Retry);
    EXPECT_EQ(afterListing(false, false, false), AfterListing::ReadKeys);
    EXPECT_EQ(afterListing(false, false, true), AfterListing::Nothing);
    EXPECT_EQ(afterListing(false, true, false), AfterListing::Nothing);
}
