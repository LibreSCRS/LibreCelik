// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#pragma once

#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/Types.h>

#include "utils/cardheadercard.h"
#include "utils/collapsiblesection.h"

#include <QList>
#include <QString>

#include <optional>

class QEvent;
class QToolButton;
class QTreeWidget;
class QTreeWidgetItem;
class QVBoxLayout;

namespace librecelik::document {

/// @brief Returns @p value if non-empty, otherwise the em-dash placeholder
///        @c "—" (U+2014).
///
/// Used by @ref TokenSection to render token header fields the card read could
/// not populate (partial card data). The header card is structural UX and must
/// render even when individual values are missing; the placeholder makes the
/// gap visually explicit instead of silently producing a blank cell.
[[nodiscard]] QString formatFieldOrPlaceholder(const QString& value);

} // namespace librecelik::document

class TokenSection : public CollapsibleSection
{
    Q_OBJECT
public:
    explicit TokenSection(QWidget* parent = nullptr);

    /// @brief Bind the card whose objects this section renders.
    ///
    /// The id is opaque and travels back out unchanged on @ref signRequested,
    /// so whoever launches the signing flow can address the same card without
    /// this widget knowing what the string denotes.
    void setCardId(const QString& cardId);

public slots:
    void setTokenInfo(const LibreSCRS::AgentClient::FieldGroup& tokenGroup);
    void setCertificates(const QList<LibreSCRS::AgentClient::CertificateInfo>& certs);
    void setCredentials(const LibreSCRS::AgentClient::CredentialList& credentials);
    /// @brief The card's keys as its controller knows them; `std::nullopt`
    ///        while they are unknown. They decide which PINs offer a key to
    ///        activate.
    void setKeys(std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> keys);

signals:
    void changePinRequested(const LibreSCRS::AgentClient::CredentialRecord& credential);
    void signRequested(const LibreSCRS::AgentClient::CertificateInfo& cert, const QString& cardId);
    void certificateDetailsRequested(const LibreSCRS::AgentClient::CertificateInfo& cert);

private slots:
    void onContextMenu(const QPoint& pos);

protected:
    void changeEvent(QEvent* event) override;

private:
    void retranslateUi();
    void applyTreeStyleSheet();
    void updateTreeMinimumHeight();
    QList<LibreSCRS::AgentClient::CertificateInfo> signingCertificates() const;
    void showCertificateDropdown();

    QList<LibreSCRS::AgentClient::CertificateInfo> certificateList;
    LibreSCRS::AgentClient::CredentialList credentialList;
    std::optional<QList<LibreSCRS::AgentClient::KeyInfo>> keyList;
    // Cached for retranslate-on-language-change: setTokenInfo() rebuilds
    // the header card from the original FieldGroup; the cache lets
    // retranslateUi re-run that path with the new translator active.
    LibreSCRS::AgentClient::FieldGroup tokenGroup;
    bool hasTokenGroup = false;
    QString cardId;

    QVBoxLayout* contentLayout = nullptr;
    librecelik::utils::CardHeaderCard* headerCard = nullptr;
    QTreeWidget* treeWidget = nullptr;
    QTreeWidgetItem* tokenCertsItem = nullptr;
    QTreeWidgetItem* tokenPinItem = nullptr;

    QToolButton* signBtn = nullptr;
};
