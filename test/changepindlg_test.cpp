// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief Offscreen coverage for the secretless credential dialog.
///
/// The dialog collects NOTHING. Every secret this flow needs — the code in
/// force, the new one, a PUK — is asked for by the agent's own prompter, in
/// the agent's own process. So what there is to assert is what the dialog
/// OFFERS (which verbs, from which record), what it SAYS about an attempt the
/// agent answered, what it SENDS when a verb is chosen, and when it takes
/// itself off the screen. Every case reads that back off the widgets a holder
/// looks at.

#include "document/rs-eid/changepindlg.h"

#include "agent/errortext.h"
#include "fake_gateway/fakeagentgateway.h"
#include "fake_gateway/fakecardcontroller.h"

#include <LibreSCRS/AgentClient/CredentialTypes.h>
#include <LibreSCRS/AgentClient/SignOptions.h>
#include <LibreSCRS/AgentClient/Types.h>

#include <QApplication>
#include <QByteArray>
#include <QCheckBox>
#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QSignalSpy>
#include <QString>
#include <QTranslator>

#include <gtest/gtest.h>

#include <optional>

using namespace LibreSCRS::AgentClient;
using librecelik::test::agent::FakeAgentGateway;
using librecelik::test::agent::FakeCardController;

namespace {

CredentialRecord userPin()
{
    CredentialRecord r;
    r.id = QStringLiteral("pin-1");
    r.label = QStringLiteral("User PIN");
    r.kind = CredentialKind::User;
    r.canChange = true;
    return r;
}

/// A 32-byte identity, distinct per @p seed.
QByteArray identityOf(char seed)
{
    return QByteArray(32, seed);
}

/// A key the agent can activate and that waits for activation.
KeyInfo keyOnOffer(const QString& label, char seed)
{
    KeyInfo key;
    key.keyIdentity = identityOf(seed);
    key.label = label;
    key.canSign = true;
    key.protection = KeyProtection::Pin;
    key.pinId = QStringLiteral("pin-1");
    key.activationPending = true;
    key.activatable = true;
    return key;
}

/// A PIN in its transport state that the agent can activate, guarding @p protects.
CredentialRecord transportPin(const QList<QByteArray>& protects)
{
    CredentialRecord r = userPin();
    r.canChange = false;
    r.state = CredentialState::Transport;
    r.activatable = true;
    r.protects = protects;
    return r;
}

} // namespace

/// The LC widget-test idiom: one QApplication per binary, owned statically by
/// the fixture, because a widget built without one aborts the process under
/// the offscreen platform. The instance guard keeps it to exactly one even
/// though another suite in this binary installs its own.
class ChangePinDlgTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        if (!QApplication::instance()) {
            // Static: QApplication keeps a reference to argc for its lifetime,
            // so it must outlive this scope.
            static int argc = 0;
            app = new QApplication(argc, nullptr);
        }
        installTranslatorOnce();
    }

    /// English catalog strings, once per binary. The retries line this suite
    /// reads substitutes the count into a TRANSLATED template — untranslated
    /// it renders the bare catalog id and the count disappears entirely, so
    /// the case would assert nothing about the number it is named after.
    static void installTranslatorOnce()
    {
        if (translator != nullptr)
            return;
        translator = new QTranslator();
        const QString qmDir = QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT);
        ASSERT_TRUE(translator->load(QStringLiteral("LibreCelik_en"), qmDir))
            << "failed to load LibreCelik_en.qm from " << qmDir.toStdString();
        QCoreApplication::installTranslator(translator);
    }

    /// Removed again once every case in this suite has run, so it cannot
    /// colour another suite sharing this binary.
    static void TearDownTestSuite()
    {
        QCoreApplication::removeTranslator(translator);
        delete translator;
        translator = nullptr;
    }

    static QApplication* app;
    static QTranslator* translator;
};

QApplication* ChangePinDlgTest::app = nullptr;
QTranslator* ChangePinDlgTest::translator = nullptr;

TEST_F(ChangePinDlgTest, VerbButtonsFollowTheCredentialRecord)
{
    ChangePinDlg dlg(userPin(), nullptr, {});
    auto* change = dlg.findChild<QPushButton*>(QStringLiteral("changeButton"));
    auto* unblock = dlg.findChild<QPushButton*>(QStringLiteral("unblockButton"));
    auto* activate = dlg.findChild<QPushButton*>(QStringLiteral("activateButton"));
    ASSERT_NE(change, nullptr);
    EXPECT_TRUE(change->isEnabled());
    EXPECT_TRUE(unblock == nullptr || !unblock->isVisibleTo(&dlg));
    EXPECT_TRUE(activate == nullptr || !activate->isVisibleTo(&dlg));
}

TEST_F(ChangePinDlgTest, InvalidPinOutcomeShowsRetriesLeft)
{
    ChangePinDlg dlg(userPin(), nullptr, {});
    PinResult res;
    res.outcome = CredentialOutcome::InvalidPin;
    res.retriesLeft = 2;
    dlg.onPinResult(res);
    auto* status = dlg.findChild<QLabel*>(QStringLiteral("statusLabel"));
    ASSERT_NE(status, nullptr);
    EXPECT_TRUE(status->text().contains(librecelik::agent::outcomeText(CredentialOutcome::InvalidPin)));
    EXPECT_TRUE(status->text().contains(QStringLiteral("2")));
}

TEST_F(ChangePinDlgTest, TheCombinedStepNamesTheOneKeyThePinProtects)
{
    // A PIN still in its transport state, guarding one key that waits for
    // activation: its own activation can bring that key along, and the offer
    // names the key it will activate.
    const KeyInfo key = keyOnOffer(QStringLiteral("Signing key"), 0x5A);
    FakeAgentGateway gw;
    FakeCardController controller;
    controller.scriptedKeys = QList<KeyInfo>{key};
    gw.registerCardController(QStringLiteral("card-1"), &controller);

    {
        ChangePinDlg dlg(transportPin({key.keyIdentity}), &gw, QStringLiteral("card-1"));
        qRegisterMetaType<ManagePinOptions>();
        QSignalSpy spy(&dlg, &ChangePinDlg::verbRequested);
        auto* check = dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"));
        ASSERT_NE(check, nullptr);
        EXPECT_TRUE(check->isVisibleTo(&dlg));
        EXPECT_TRUE(check->text().contains(QStringLiteral("Signing key"))) << check->text().toStdString();
        check->setChecked(true);
        dlg.findChild<QPushButton*>(QStringLiteral("activateButton"))->click();
        ASSERT_EQ(spy.count(), 1);
        const auto args = spy.takeFirst();
        EXPECT_EQ(args.at(0).toString(), QStringLiteral("pin-1"));
        EXPECT_EQ(args.at(1).value<PinVerb>(), PinVerb::ActivatePin);
        EXPECT_EQ(args.at(2).value<ManagePinOptions>().activateKey, key.keyIdentity);
        EXPECT_EQ(args.at(2).value<ManagePinOptions>().activateKey.size(), 32);
    }

    // The same PIN while the keys are unknown — not read yet, or the read
    // failed or was cancelled: the PIN's own activation is still offered,
    // without naming a key, so the holder is never left with nothing to do.
    controller.scriptedKeys = std::nullopt;
    {
        ChangePinDlg dlg(transportPin({key.keyIdentity}), &gw, QStringLiteral("card-1"));
        QSignalSpy spy(&dlg, &ChangePinDlg::verbRequested);
        auto* activate = dlg.findChild<QPushButton*>(QStringLiteral("activateButton"));
        ASSERT_NE(activate, nullptr);
        EXPECT_TRUE(activate->isVisibleTo(&dlg));
        EXPECT_TRUE(activate->isEnabled());
        EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isVisibleTo(&dlg));
        activate->click();
        ASSERT_EQ(spy.count(), 1);
        EXPECT_TRUE(spy.takeFirst().at(2).value<ManagePinOptions>().activateKey.isEmpty());
    }

    // No controller for the card: the keys are unknown, the same way.
    {
        ChangePinDlg dlg(transportPin({key.keyIdentity}), &gw, QStringLiteral("card-2"));
        EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isVisibleTo(&dlg));
    }
}

TEST_F(ChangePinDlgTest, TwoKeysOnOfferForOnePinNameNoKeyInTheCombinedStep)
{
    // Two keys wait behind one transport PIN: the combined step names neither
    // and offers no choice between them; each is activated on its own later.
    const KeyInfo first = keyOnOffer(QStringLiteral("First"), 0x11);
    const KeyInfo second = keyOnOffer(QStringLiteral("Second"), 0x22);
    FakeAgentGateway gw;
    FakeCardController controller;
    controller.scriptedKeys = QList<KeyInfo>{first, second};
    gw.registerCardController(QStringLiteral("card-1"), &controller);
    {
        ChangePinDlg dlg(transportPin({first.keyIdentity, second.keyIdentity}), &gw, QStringLiteral("card-1"));
        qRegisterMetaType<ManagePinOptions>();
        QSignalSpy spy(&dlg, &ChangePinDlg::verbRequested);
        EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isVisibleTo(&dlg));
        dlg.findChild<QPushButton*>(QStringLiteral("activateButton"))->click();
        ASSERT_EQ(spy.count(), 1);
        EXPECT_TRUE(spy.takeFirst().at(2).value<ManagePinOptions>().activateKey.isEmpty());
    }

    // An operational PIN the agent cannot activate, with one key on offer:
    // there is no PIN activation for the option to ride on.
    controller.scriptedKeys = QList<KeyInfo>{first};
    CredentialRecord operational = transportPin({first.keyIdentity});
    operational.state = CredentialState::Operational;
    operational.activatable = false;
    ChangePinDlg dlg(operational, &gw, QStringLiteral("card-1"));
    EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isVisibleTo(&dlg));
}

TEST_F(ChangePinDlgTest, AKeyOnOfferBehindAnOperationalPinIsActivatedByItsIdentity)
{
    const KeyInfo key = keyOnOffer(QStringLiteral("Signing key"), 0x5A);
    const QString buttonName = QStringLiteral("activateKey:%1").arg(QString::fromLatin1(key.keyIdentity.toHex()));
    FakeAgentGateway gw;
    FakeCardController controller;
    controller.scriptedKeys = QList<KeyInfo>{key};
    gw.registerCardController(QStringLiteral("card-1"), &controller);

    CredentialRecord operational = userPin();
    operational.protects = {key.keyIdentity};
    {
        ChangePinDlg dlg(operational, &gw, QStringLiteral("card-1"));
        QSignalSpy spy(&dlg, &ChangePinDlg::keyActivationRequested);
        auto* button = dlg.findChild<QPushButton*>(buttonName);
        ASSERT_NE(button, nullptr);
        ASSERT_TRUE(button->isVisibleTo(&dlg));
        EXPECT_EQ(button->text(), QStringLiteral("Activate the key “Signing key”"));
        button->click();
        ASSERT_EQ(spy.count(), 1);
        EXPECT_EQ(spy.takeFirst().at(0).toByteArray(), key.keyIdentity);

        // While that attempt is in flight nothing else can be launched.
        EXPECT_FALSE(button->isEnabled());
        EXPECT_FALSE(dlg.findChild<QPushButton*>(QStringLiteral("changeButton"))->isEnabled());
        EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isEnabled());
        button->click();
        EXPECT_EQ(spy.count(), 0);

        // The activation made the keys unknown again: the offer goes.
        PinResult result;
        result.outcome = CredentialOutcome::Ok;
        dlg.onPinResult(result);
        controller.setKeys(std::nullopt);
        auto* gone = dlg.findChild<QPushButton*>(buttonName);
        EXPECT_TRUE(gone == nullptr || !gone->isVisibleTo(&dlg));
    }

    // Keys that arrive while the dialog is open give the button without
    // reopening it.
    controller.scriptedKeys = std::nullopt;
    {
        ChangePinDlg dlg(operational, &gw, QStringLiteral("card-1"));
        auto* before = dlg.findChild<QPushButton*>(buttonName);
        EXPECT_TRUE(before == nullptr || !before->isVisibleTo(&dlg));
        controller.setKeys(QList<KeyInfo>{key});
        auto* after = dlg.findChild<QPushButton*>(buttonName);
        ASSERT_NE(after, nullptr);
        EXPECT_TRUE(after->isVisibleTo(&dlg));
    }

    // A transport PIN offers no key on its own; once its activation went
    // through without naming the key, the re-listing moves the record out of
    // the transport state, and the keys that then arrive are offered in the
    // same dialog.
    controller.scriptedKeys = std::nullopt;
    {
        ChangePinDlg dlg(transportPin({key.keyIdentity}), &gw, QStringLiteral("card-1"));
        controller.setKeys(QList<KeyInfo>{key});
        auto* none = dlg.findChild<QPushButton*>(buttonName);
        EXPECT_TRUE(none == nullptr || !none->isVisibleTo(&dlg));

        controller.setKeys(std::nullopt);
        CredentialRecord activated = transportPin({key.keyIdentity});
        activated.state = CredentialState::Operational;
        controller.announceCredentials({activated});
        controller.setKeys(QList<KeyInfo>{key});
        auto* offered = dlg.findChild<QPushButton*>(buttonName);
        ASSERT_NE(offered, nullptr);
        EXPECT_TRUE(offered->isVisibleTo(&dlg));
    }

    // A key without a label is offered under the plain wording.
    KeyInfo unnamed = key;
    unnamed.label.clear();
    controller.scriptedKeys = QList<KeyInfo>{unnamed};
    {
        ChangePinDlg dlg(operational, &gw, QStringLiteral("card-1"));
        auto* button = dlg.findChild<QPushButton*>(buttonName);
        ASSERT_NE(button, nullptr);
        EXPECT_EQ(button->text(), QStringLiteral("Activate the signing key"));
    }
}

TEST_F(ChangePinDlgTest, AKeyTheAgentCannotActivateShowsItsGuidance)
{
    KeyInfo key = keyOnOffer(QStringLiteral("Signing key"), 0x5A);
    key.activatable = false;
    key.activationGuidanceKey = QStringLiteral("librescrs.pin.keyActivation.issuer");
    key.activationGuidanceFallback = QStringLiteral("The agent's own words.");
    FakeAgentGateway gw;
    FakeCardController controller;
    controller.scriptedKeys = QList<KeyInfo>{key};
    gw.registerCardController(QStringLiteral("card-1"), &controller);

    CredentialRecord operational = userPin();
    operational.protects = {key.keyIdentity};
    ChangePinDlg dlg(operational, &gw, QStringLiteral("card-1"));
    auto* guidance = dlg.findChild<QLabel*>(QStringLiteral("guidanceLabel"));
    ASSERT_NE(guidance, nullptr);
    EXPECT_TRUE(guidance->isVisibleTo(&dlg));
    EXPECT_TRUE(guidance->text().contains(qtTrId("lc-pin-guidance-key-activation-issuer")))
        << guidance->text().toStdString();
    EXPECT_FALSE(guidance->text().contains(QStringLiteral("The agent's own words.")));
    EXPECT_FALSE(dlg.findChild<QCheckBox*>(QStringLiteral("activateKeyCheck"))->isVisibleTo(&dlg));
    auto* button =
        dlg.findChild<QPushButton*>(QStringLiteral("activateKey:%1").arg(QString::fromLatin1(key.keyIdentity.toHex())));
    EXPECT_TRUE(button == nullptr || !button->isVisibleTo(&dlg));
}

TEST_F(ChangePinDlgTest, CardRemovalClosesTheDialog)
{
    // Modal hygiene owned by the dialog: removal (and agent loss, which
    // fans out cardRemoved) rejects it — no window glue in the loop.
    FakeAgentGateway gw;
    ChangePinDlg dlg(userPin(), &gw, QStringLiteral("card-1"));
    dlg.show();
    gw.removeCard(QStringLiteral("card-1"));
    EXPECT_EQ(dlg.result(), QDialog::Rejected);
    EXPECT_FALSE(dlg.isVisible());
}
