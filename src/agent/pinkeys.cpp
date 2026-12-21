// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include "agent/pinkeys.h"

namespace librecelik::agent {

using LibreSCRS::AgentClient::CredentialRecord;
using LibreSCRS::AgentClient::CredentialState;
using LibreSCRS::AgentClient::KeyInfo;

namespace {

/// A key waiting for activation that the agent can activate.
[[nodiscard]] bool isOnOffer(const KeyInfo& key)
{
    return key.activationPending && key.activatable;
}

} // namespace

QList<KeyInfo> keysOfPin(const CredentialRecord& record, const std::optional<QList<KeyInfo>>& keys)
{
    QList<KeyInfo> result;
    if (!keys.has_value())
        return result;
    // In the PIN's own order. An identity the read did not describe is
    // skipped: there is nothing to say about a key nobody described.
    for (const QByteArray& identity : record.protects) {
        for (const KeyInfo& key : *keys) {
            if (key.keyIdentity == identity) {
                result.append(key);
                break;
            }
        }
    }
    return result;
}

QList<KeyInfo> keysOnOffer(const CredentialRecord& record, const std::optional<QList<KeyInfo>>& keys)
{
    // A PIN still in its transport state is activated first; its keys ride
    // that step (combinedStepKey) rather than being offered on their own.
    if (record.state == CredentialState::Transport)
        return {};
    QList<KeyInfo> result;
    for (const KeyInfo& key : keysOfPin(record, keys)) {
        if (isOnOffer(key))
            result.append(key);
    }
    return result;
}

std::optional<QByteArray> combinedStepKey(const CredentialRecord& record, const std::optional<QList<KeyInfo>>& keys)
{
    std::optional<QByteArray> named;
    for (const KeyInfo& key : keysOfPin(record, keys)) {
        if (!isOnOffer(key))
            continue;
        // Two keys on offer: naming either would be a choice the holder did
        // not make. Each is activated on its own afterwards.
        if (named.has_value())
            return std::nullopt;
        named = key.keyIdentity;
    }
    return named;
}

AfterListing afterListing(bool retryPending, bool keysRead, bool keysReadInFlight)
{
    // The held-back activation goes first and alone: the listing it waited
    // for is the one that just ended, and the read that follows its outcome
    // fetches the keys anyway.
    if (retryPending)
        return AfterListing::Retry;
    if (!keysRead && !keysReadInFlight)
        return AfterListing::ReadKeys;
    return AfterListing::Nothing;
}

} // namespace librecelik::agent
