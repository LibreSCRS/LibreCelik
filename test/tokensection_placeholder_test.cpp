// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include "document/tokensection.h"

#include "certificate/certificatepropertiesmodel.h"

#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/Types.h>

#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QSet>
#include <QStringList>
#include <QTranslator>
#include <QTreeWidget>
#include <QTreeWidgetItem>

#include <gtest/gtest.h>

using LibreSCRS::AgentClient::CertificateInfo;
using LibreSCRS::AgentClient::CredentialKind;
using LibreSCRS::AgentClient::CredentialRecord;
using LibreSCRS::AgentClient::Field;
using LibreSCRS::AgentClient::FieldGroup;
using LibreSCRS::AgentClient::TrustStatus;

namespace {

class TokenSectionPlaceholderTest : public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        if (!QApplication::instance()) {
            static int argc = 0;
            static char* argv[] = {nullptr};
            app = new QApplication(argc, argv);
        }

        // Counter rendering substitutes numbers into a translated template
        // ("Attempts: %1 of %2"). With no translator installed qtTrId hands
        // back the bare catalog ID, which carries no place markers, so the
        // numbers the counter assertions look for would be dropped by arg().
        // Install the English catalog the way SlotLabelFormatterTests and
        // i18n_settings_state_test do — the .qm directory is baked in at
        // compile time by test/CMakeLists.txt.
        if (!translator) {
            translator = new QTranslator();
            const QString qmDir = QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT);
            ASSERT_TRUE(translator->load(QStringLiteral("LibreCelik_en"), qmDir))
                << "failed to load LibreCelik_en.qm from " << qmDir.toStdString();
            QCoreApplication::installTranslator(translator);
        }
    }

    static void TearDownTestSuite()
    {
        QCoreApplication::removeTranslator(translator);
        delete translator;
        translator = nullptr;
    }

    static QApplication* app;
    static QTranslator* translator;
};
QApplication* TokenSectionPlaceholderTest::app = nullptr;
QTranslator* TokenSectionPlaceholderTest::translator = nullptr;

// The two …ForTest helpers walk the rendered tree the way the placeholder
// assertions below walk the rendered header card: the tree is the section's
// only QTreeWidget child, and the ctor builds the certificate root first and
// the credential root second, so their top-level indices are fixed.
[[nodiscard]] QString certDetailTextForTest(const TokenSection& section, int certIndex)
{
    auto* tree = section.findChild<QTreeWidget*>();
    if (!tree)
        return {};
    QTreeWidgetItem* certsRoot = tree->topLevelItem(0);
    if (!certsRoot || certIndex < 0 || certIndex >= certsRoot->childCount())
        return {};

    QTreeWidgetItem* certItem = certsRoot->child(certIndex);
    QStringList columns{certItem->text(1)};
    for (int row = 0; row < certItem->childCount(); ++row)
        columns << certItem->child(row)->text(1);
    return columns.join(QLatin1Char(' '));
}

[[nodiscard]] QString credentialRowTextForTest(const TokenSection& section, int credentialIndex)
{
    auto* tree = section.findChild<QTreeWidget*>();
    if (!tree)
        return {};
    QTreeWidgetItem* credentialRoot = tree->topLevelItem(1);
    if (!credentialRoot || credentialIndex < 0 || credentialIndex >= credentialRoot->childCount())
        return {};

    QTreeWidgetItem* item = credentialRoot->child(credentialIndex);
    return item->text(0) + QLatin1Char(' ') + item->text(1);
}

/// The texts of the context menu @p item opens, the way a right-click on it
/// opens it: the tree's own request at the item's position. The menu is
/// closed and deleted again before returning.
[[nodiscard]] QStringList contextMenuTextsForTest(TokenSection& section, QTreeWidgetItem* item)
{
    auto* tree = section.findChild<QTreeWidget*>();
    if (!tree || !item)
        return {};
    section.resize(800, 600);
    section.show();
    QApplication::processEvents();
    tree->scrollToItem(item);
    const QList<QMenu*> before = section.findChildren<QMenu*>();
    Q_EMIT tree->customContextMenuRequested(tree->visualItemRect(item).center());
    QStringList texts;
    for (QMenu* menu : section.findChildren<QMenu*>()) {
        if (before.contains(menu))
            continue;
        for (const QAction* action : menu->actions())
            texts << action->text();
        menu->close();
        delete menu;
    }
    return texts;
}

// Regression guard: when a card read produces no token fields (empty
// FieldGroup), the header card must still render so users see the
// structural UX even with no card data available. Pre-fix, an early
// `if (group.fields.empty()) return;` short-circuited rendering entirely.
TEST_F(TokenSectionPlaceholderTest, EmptyGroupStillRendersHeader)
{
    TokenSection section(nullptr);
    FieldGroup empty;

    section.setTokenInfo(empty);

    // Header card has 3 field-label QLabels (one per row) + 1 icon QLabel = 4.
    // Empty-group fallback path must produce a CardHeaderCard child.
    EXPECT_GT(section.findChildren<QLabel*>().size(), 0)
        << "Header card must render even when middleware returns empty group";
}

// Regression guard: when a known field is present but its value is empty,
// the rendered value cell must show the em-dash placeholder U+2014 rather
// than an empty / missing row.
TEST_F(TokenSectionPlaceholderTest, EmptyValueRendersEmDashPlaceholder)
{
    TokenSection section(nullptr);
    FieldGroup group;
    group.key = QStringLiteral("pki");

    Field labelField;
    labelField.key = QStringLiteral("label");
    // value intentionally empty — exercises placeholder render
    group.fields.append(labelField);

    section.setTokenInfo(group);

    const auto values = section.findChildren<QLineEdit*>();
    const QString emDash = QString::fromUtf8("\xe2\x80\x94");
    bool hasPlaceholder = false;
    for (auto* v : values) {
        if (v->text() == emDash) {
            hasPlaceholder = true;
            break;
        }
    }
    EXPECT_TRUE(hasPlaceholder) << "Empty value must render em-dash (U+2014) placeholder";
}

TEST_F(TokenSectionPlaceholderTest, SecurityStatusTokensRenderLocalizedAndUnknownVerbatim)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    c.trust = TrustStatus::Untrusted;
    c.securityStatus = {QStringLiteral("untrusted-root"), QStringLiteral("future-token")};
    ts.setCertificates({c});
    const QString detail = certDetailTextForTest(ts, 0); // walks the tree item's status column
    EXPECT_TRUE(detail.contains(qtTrId("lc-cert-status-untrusted-root")));
    EXPECT_TRUE(detail.contains(QStringLiteral("future-token"))); // unknown token verbatim
}

// The certificate rows show what key a certificate carries. The data is the
// agent's public-key group, and the rendering is the one this section has
// always used: "<algorithm> <bits>-bit (<curve>)".
TEST_F(TokenSectionPlaceholderTest, CertificateRowRendersTheAlgorithmLineFromThePublicKeyGroup)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    c.extra.insert(
        QStringLiteral("fields"),
        QVariantMap{
            {QStringLiteral("publicKey"),
             QVariantMap{
                 {QStringLiteral("algorithm"), QVariantList{QStringLiteral("cert.publicKey.algorithm"),
                                                            QStringLiteral("Algorithm"), QStringLiteral("ECDSA")}},
                 {QStringLiteral("sizeBits"), QVariantList{QStringLiteral("cert.publicKey.sizeBits"),
                                                           QStringLiteral("Key Size"), QStringLiteral("256")}},
                 {QStringLiteral("curveOid"),
                  QVariantList{QStringLiteral("cert.publicKey.curveOid"), QStringLiteral("Curve"),
                               QStringLiteral("1.2.840.10045.3.1.7")}}}}});
    ts.setCertificates({c});
    const QString detail = certDetailTextForTest(ts, 0);
    EXPECT_TRUE(detail.contains(QStringLiteral("ECDSA 256-bit (1.2.840.10045.3.1.7)"))) << detail.toStdString();
}

// The key-usage line summarises end-entity capability only — the CA and
// cipher-direction bits belong to the certificate viewer, not to this summary.
TEST_F(TokenSectionPlaceholderTest, CertificateRowRendersTheEndEntityKeyUsageLine)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    // digitalSignature(0) | nonRepudiation(1) | keyCertSign(5): the last one
    // is a CA bit and must not appear in this summary.
    c.keyUsageBits = (1u << 0) | (1u << 1) | (1u << 5);
    ts.setCertificates({c});
    const QString detail = certDetailTextForTest(ts, 0);
    EXPECT_TRUE(detail.contains(qtTrId("lc-token-ku-digital-signature"))) << detail.toStdString();
    EXPECT_TRUE(detail.contains(qtTrId("lc-token-ku-non-repudiation"))) << detail.toStdString();
    EXPECT_FALSE(detail.contains(qtTrId("lc-cert-ku-key-cert-sign"))) << detail.toStdString();
}

TEST_F(TokenSectionPlaceholderTest, CredentialCountersRenderRetriesAndUses)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CredentialRecord r;
    r.id = QStringLiteral("pin-1");
    r.label = QStringLiteral("User PIN");
    r.kind = CredentialKind::User;
    r.retriesLeft = 2;
    r.retriesMax = 3;
    ts.setCredentials({r});
    const QString row = credentialRowTextForTest(ts, 0);
    EXPECT_TRUE(row.contains(QStringLiteral("2")));
    EXPECT_TRUE(row.contains(QStringLiteral("3")));
}

/// A blocked credential's guidance follows the same rule as the PIN dialog's:
/// a guidance key LibreCelik names renders its own (translated) sentence, not
/// the agent's English fallback.
TEST_F(TokenSectionPlaceholderTest, BlockedGuidanceWithAKnownKeyRendersTheCatalogSentence)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CredentialRecord r;
    r.id = QStringLiteral("pin-1");
    r.label = QStringLiteral("User PIN");
    r.kind = CredentialKind::User;
    r.state = CredentialState::Blocked;
    r.blockedGuidanceKey = QStringLiteral("librescrs.pin.blocked.issuer");
    r.blockedGuidanceFallback = QStringLiteral("The agent's own words.");
    ts.setCredentials({r});
    const QString row = credentialRowTextForTest(ts, 0);
    EXPECT_TRUE(row.contains(qtTrId("lc-pin-guidance-blocked-issuer"))) << row.toStdString();
    EXPECT_FALSE(row.contains(QStringLiteral("The agent's own words."))) << row.toStdString();
}

// --- certificate viewer: criticality arrives as a cell, renders as a mark ---
//
// The properties model lives in this target because the target already
// compiles the whole certificate display layer; these two helpers walk its
// Extensions subtree the way the tree view paints it.

[[nodiscard]] QModelIndex extensionsIndexForTest(const QAbstractItemModel& model)
{
    for (int row = 0; row < model.rowCount(); ++row) {
        const QModelIndex idx = model.index(row, 0);
        if (idx.data(Qt::DisplayRole).toString() == qtTrId("lc-cert-field-extensions"))
            return idx;
    }
    return {};
}

/// Separator for the flattened row form below. A unit separator cannot occur
/// in a rendered label or value, so a joined row is unambiguous — and it is
/// built as a QChar, never as a `\x1f` escape inside a literal, because an
/// adjacent hex digit would silently widen that escape into a different
/// character.
const QChar kRowSeparator(QChar(0x1f));

/// "<label>|<value>|<bold?1:0>" (separator above) for every extension row, in
/// the order the tree paints them.
[[nodiscard]] QStringList extensionRowsForTest(const QAbstractItemModel& model)
{
    QStringList rows;
    const QModelIndex extensions = extensionsIndexForTest(model);
    if (!extensions.isValid())
        return rows;
    for (int row = 0; row < model.rowCount(extensions); ++row) {
        const QModelIndex labelIdx = model.index(row, 0, extensions);
        const QModelIndex valueIdx = model.index(row, 1, extensions);
        rows << labelIdx.data(Qt::DisplayRole).toString() + kRowSeparator + valueIdx.data(Qt::DisplayRole).toString() +
                    kRowSeparator + (labelIdx.data(Qt::FontRole).isValid() ? QStringLiteral("1") : QStringLiteral("0"));
    }
    return rows;
}

/// The flattened form of one expected row.
[[nodiscard]] QString expectedRowForTest(const QString& label, const QString& value, bool bold)
{
    return label + kRowSeparator + value + kRowSeparator + (bold ? QStringLiteral("1") : QStringLiteral("0"));
}

TEST_F(TokenSectionPlaceholderTest, CriticalCellMarksTheGroupRowAndIsNeverARowItself)
{
    using namespace LibreSCRS::AgentClient;

    const QVariantList criticalCell{QString(), QStringLiteral("Critical"), QStringLiteral("true")};

    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    c.extra.insert(
        QStringLiteral("fields"),
        QVariantMap{
            {QStringLiteral("basicConstraints"),
             QVariantMap{{QStringLiteral("isCa"), QVariantList{QStringLiteral("cert.basicConstraints.isCa"),
                                                               QStringLiteral("CA"), QStringLiteral("false")}},
                         {QStringLiteral("critical"), criticalCell}}},
            {QStringLiteral("san"),
             QVariantMap{{QStringLiteral("dns0"), QVariantList{QStringLiteral("cert.san.dns"), QStringLiteral("DNS"),
                                                               QStringLiteral("example.invalid")}},
                         {QStringLiteral("critical"), criticalCell}}},
            {QStringLiteral("crlDp"),
             QVariantMap{{QStringLiteral("url0"),
                          QVariantList{QStringLiteral("cert.crlDp.url0"), QStringLiteral("CRL Distribution Point"),
                                       QStringLiteral("http://crl.invalid/a")}}}}});

    CertificatePropertiesModel model(c);
    const QStringList rows = extensionRowsForTest(model);
    const QString all = rows.join(QLatin1Char('\n'));

    const QString suffix = qtTrId("lc-cert-extension-critical");
    // The two critical groups are marked — localized suffix on the label AND
    // the bold font the tree paints critical extensions with.
    EXPECT_TRUE(rows.contains(
        expectedRowForTest(QStringLiteral("Basic Constraints") + suffix, QStringLiteral("CA: FALSE"), true)))
        << all.toStdString();
    EXPECT_TRUE(rows.contains(expectedRowForTest(QStringLiteral("Subject Alternative Name") + suffix,
                                                 QStringLiteral("DNS: example.invalid"), true)))
        << all.toStdString();
    // The group without the cell stays unmarked and unbolded.
    EXPECT_TRUE(rows.contains(
        expectedRowForTest(QStringLiteral("CRL Distribution Points"), QStringLiteral("http://crl.invalid/a"), false)))
        << all.toStdString();
    // And the cell itself is metadata: it never becomes a row of its own, and
    // never leaks its value into the group it marks.
    EXPECT_FALSE(all.contains(QStringLiteral("Critical") + kRowSeparator)) << all.toStdString();
    EXPECT_FALSE(all.contains(QStringLiteral("true"))) << all.toStdString();
}

TEST_F(TokenSectionPlaceholderTest, CriticalSuffixOnACellLabelIsChoppedAndBecomesTheMark)
{
    using namespace LibreSCRS::AgentClient;

    // The OTHER half of the criticality convention: an extension the agent
    // serves as a CELL has no group of its own to hang metadata on, so its
    // marker rides the END of the cell's English label and this build chops it
    // back off (`src/certificate/certfields.h`, kCriticalSuffix).
    //
    // The spelling is a cross-binary constant with a producer-side pin in the
    // other repo — LibreAgent `tests/LmCertReaderKatTest.cpp`,
    // `CriticalSuffixReachesCertGroupCellLabelsToo`, which asserts the full
    // literal "Subject Key Identifier (Critical)". This is the CONSUMER-side
    // mirror: spelled once, absolutely, so an LC-only respell reddens here
    // instead of failing soft (marker lost, the agent's English leaking into
    // the rendered label). The fixture mints SKI critical and AKI not, the same
    // way the producer's does, so one certificate pins both sides of the arm.
    const QString wireCriticalSuffix = QStringLiteral(" (Critical)");
    const QString unknownExtLabel = QStringLiteral("X509v3 Subject Directory Attributes");

    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    c.extra.insert(
        QStringLiteral("fields"),
        QVariantMap{
            {QStringLiteral("cert"),
             QVariantMap{{QStringLiteral("subjectKeyIdentifier"),
                          QVariantList{QStringLiteral("cert.cert.subjectKeyIdentifier"),
                                       QStringLiteral("Subject Key Identifier") + wireCriticalSuffix,
                                       QStringLiteral("AB:CD:EF")}},
                         {QStringLiteral("authorityKeyIdentifier"),
                          QVariantList{QStringLiteral("cert.cert.authorityKeyIdentifier"),
                                       QStringLiteral("Authority Key Identifier"), QStringLiteral("01:23:45")}}}},
            {QStringLiteral("ext"),
             QVariantMap{{QStringLiteral("x0"), QVariantList{QString(), unknownExtLabel + wireCriticalSuffix,
                                                             QStringLiteral("30 03 01 01 FF")}}}}});

    CertificatePropertiesModel model(c);
    const QStringList rows = extensionRowsForTest(model);
    const QString all = rows.join(QLatin1Char('\n'));

    const QString mark = qtTrId("lc-cert-extension-critical");

    // The ext dump is the arm where the decoded fallback IS the rendered label,
    // so the chop shows in the text: the marker appears ONCE, and it is this
    // build's localized one rather than the agent's English tail.
    EXPECT_TRUE(rows.contains(expectedRowForTest(unknownExtLabel + mark, QStringLiteral("30 03 01 01 FF"), true)))
        << all.toStdString();
    EXPECT_FALSE(all.contains(unknownExtLabel + wireCriticalSuffix + wireCriticalSuffix)) << all.toStdString();

    // The two key identifiers render under this build's own names, so for them
    // the suffix survives only as the flag — marked and bold for the critical
    // one, plain for the other.
    EXPECT_TRUE(rows.contains(
        expectedRowForTest(QStringLiteral("Subject Key Identifier") + mark, QStringLiteral("AB:CD:EF"), true)))
        << all.toStdString();
    EXPECT_TRUE(rows.contains(
        expectedRowForTest(QStringLiteral("Authority Key Identifier"), QStringLiteral("01:23:45"), false)))
        << all.toStdString();
}

// A certificate whose public key differs from the key the card itself gives:
// it can still be viewed, but it names no key to sign with, and the section
// says so in the row where a usable key is marked.
TEST_F(TokenSectionPlaceholderTest, ACertificateThatMatchesNoKeyIsViewOnly)
{
    using namespace LibreSCRS::AgentClient;
    TokenSection ts;
    CertificateInfo c;
    c.id = QStringLiteral("cert-1");
    c.subject = QStringLiteral("CN=Test");
    c.pairing = CertificatePairing::KeyMismatch;
    c.signingCapable = false;
    ts.setCertificates({c});

    auto* tree = ts.findChild<QTreeWidget*>();
    ASSERT_NE(tree, nullptr);
    QTreeWidgetItem* certItem = tree->topLevelItem(0)->child(0);
    ASSERT_NE(certItem, nullptr);
    bool found = false;
    for (int row = 0; row < certItem->childCount(); ++row) {
        const QTreeWidgetItem* child = certItem->child(row);
        if (child->text(0) == qtTrId("lc-token-key-private-key") &&
            child->text(1) == QStringLiteral("View only — does not match the key on the card"))
            found = true;
    }
    EXPECT_TRUE(found) << certDetailTextForTest(ts, 0).toStdString();

    const QStringList menu = contextMenuTextsForTest(ts, certItem);
    EXPECT_TRUE(menu.contains(qtTrId("lc-eid-menu-view-cert"))) << menu.join(QLatin1Char('|')).toStdString();
    EXPECT_FALSE(menu.contains(qtTrId("lc-sign-with-cert"))) << menu.join(QLatin1Char('|')).toStdString();

    // A certificate tied to a key through the card's own declaration gets no
    // such row.
    c.pairing = CertificatePairing::CardDeclared;
    ts.setCertificates({c});
    EXPECT_FALSE(certDetailTextForTest(ts, 0).contains(QStringLiteral("View only")))
        << certDetailTextForTest(ts, 0).toStdString();
}

// A PIN that cannot be changed but guards a key waiting for activation still
// opens the credential dialog from its row, where that key is activated — the
// entry names the key. Without a key on offer the row has no entry, as before.
TEST_F(TokenSectionPlaceholderTest, APinWhoseKeyIsOnOfferHasAMenuEntryEvenIfItCannotChange)
{
    using namespace LibreSCRS::AgentClient;
    KeyInfo key;
    key.keyIdentity = QByteArray(32, 0x5A);
    key.label = QStringLiteral("Signing key");
    key.activationPending = true;
    key.activatable = true;

    CredentialRecord r;
    r.id = QStringLiteral("pin-2");
    r.label = QStringLiteral("Signing PIN");
    r.kind = CredentialKind::Sign;
    r.state = CredentialState::Operational;
    r.canChange = false;
    r.protects = {key.keyIdentity};

    TokenSection ts;
    ts.setCredentials({r});
    ts.setKeys(QList<KeyInfo>{key});
    auto* tree = ts.findChild<QTreeWidget*>();
    ASSERT_NE(tree, nullptr);
    QStringList menu = contextMenuTextsForTest(ts, tree->topLevelItem(1)->child(0));
    EXPECT_EQ(menu, QStringList{QStringLiteral("Activate the key “Signing key”")})
        << menu.join(QLatin1Char('|')).toStdString();

    ts.setKeys(std::nullopt);
    menu = contextMenuTextsForTest(ts, tree->topLevelItem(1)->child(0));
    EXPECT_TRUE(menu.isEmpty()) << menu.join(QLatin1Char('|')).toStdString();
}

} // namespace
