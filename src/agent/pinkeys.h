// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief Which keys a PIN guards, which of them the holder can bring into
///        service, and what the controller does after a listing.
///
/// The ONE place these rules live: the credential dialog, the token section
/// and the live controller all ask here, so the offer a holder sees and the
/// request the controller sends cannot drift apart.
///
/// `keys` is everywhere the controller's `keys()`: `std::nullopt` means the
/// keys are not known (not read yet, the read is in flight, it failed or was
/// cancelled, or a mutation that named a key made them stale).

#pragma once

#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/Types.h>

#include <QByteArray>
#include <QList>

#include <optional>

namespace librecelik::agent {

/// @brief The known keys @p record protects, in the order of its `protects`.
///
/// An identity in `protects` that the keys do not describe is skipped. Empty
/// while the keys are unknown.
[[nodiscard]] QList<LibreSCRS::AgentClient::KeyInfo>
keysOfPin(const LibreSCRS::AgentClient::CredentialRecord& record,
          const std::optional<QList<LibreSCRS::AgentClient::KeyInfo>>& keys);

/// @brief The keys of @p record that can be activated on their own: known,
///        waiting for activation, and activatable by the agent.
///
/// Empty for a PIN still in its transport state — such a PIN offers only the
/// combined step (`combinedStepKey`) — and while the keys are unknown.
[[nodiscard]] QList<LibreSCRS::AgentClient::KeyInfo>
keysOnOffer(const LibreSCRS::AgentClient::CredentialRecord& record,
            const std::optional<QList<LibreSCRS::AgentClient::KeyInfo>>& keys);

/// @brief The key the PIN's own activation also activates, by identity.
///
/// Set only when exactly one known key of @p record waits for activation and
/// the agent can activate it. None, more than one, or unknown keys: no key is
/// named, and none is chosen implicitly.
[[nodiscard]] std::optional<QByteArray>
combinedStepKey(const LibreSCRS::AgentClient::CredentialRecord& record,
                const std::optional<QList<LibreSCRS::AgentClient::KeyInfo>>& keys);

/// @brief What the controller does once a credential listing has succeeded.
enum class AfterListing {
    Nothing,  ///< Nothing more.
    Retry,    ///< Repeat the key activation held back for this listing, and nothing else.
    ReadKeys, ///< Read the card's keys (a certificate read).
};

/// @brief The one decision after a successful listing.
///
/// @p retryPending: a key activation was refused because the agent's listing
/// had expired, and waits for this one. @p keysRead: the last key read
/// succeeded and nothing has made its result stale. @p keysReadInFlight: a
/// key read is running.
[[nodiscard]] AfterListing afterListing(bool retryPending, bool keysRead, bool keysReadInFlight);

} // namespace librecelik::agent
