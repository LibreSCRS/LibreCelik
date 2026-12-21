// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

/// @file
/// @brief Offscreen coverage for the main window itself.
///
/// The window used to sit outside every test binary: naming it in a target
/// meant restating the whole application's source list, so its parts were
/// covered and their composition was not. The application object library
/// removes that obstacle — this binary links the same objects the executable
/// ships — and the window takes its gateway from its caller, so a scripted
/// one can drive it with no agent, no D-Bus and no card.

#include "librecelik.h"

#include "agent/agentgateway.h"
#include "agent/agentstatewidget.h"
#include "agent/cardretrypage.h"
#include "agent/cardstatuspage.h"
#include "certificate/certificateviewerdlg.h"
#include "document/tokensection.h"
#include "fake_gateway/fakeagentgateway.h"
#include "fake_gateway/fakecardcontroller.h"

#include <QApplication>
#include <QComboBox>
#include <QCoreApplication>
#include <QEvent>
#include <QMenu>
#include <QPointer>
#include <QTimer>
#include <QTranslator>
#include <QTreeWidget>
#include <QLabel>
#include <QPushButton>
#include <QStatusBar>
#include <QString>

#include <gtest/gtest.h>

#include <memory>

using librecelik::agent::AgentStateWidget;
using librecelik::agent::PresenceState;
using librecelik::test::agent::FakeAgentGateway;
using librecelik::test::agent::FakeCardController;

namespace {

/// The shared offscreen application host. Every case here constructs real
/// widgets, and a widget built without a QApplication aborts the process under
/// the offscreen platform — so the fixture owns one. The instance guard keeps
/// it to exactly one per binary.
class OffscreenGuiTest : public ::testing::Test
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
    }
    static QApplication* app;
};
QApplication* OffscreenGuiTest::app = nullptr;

} // namespace

class MainWindowTest : public OffscreenGuiTest
{};

/// The retry affordance the guided panel offers has to reach the gateway this
/// window actually holds, and has to ask it to START the agent: an installed
/// agent nobody started stays stopped however often the window only looks. A
/// window that built its own gateway would ask that one instead and leave the
/// scripted log unchanged, which is the whole point of the assertion: it fails
/// on the composition, not on the panel.
TEST_F(MainWindowTest, RetryFromTheGuidedPanelStartsTheAgentThroughTheInjectedGateway)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::AgentUnavailable;
    scripted->scriptedStartResult = LibreSCRS::AgentClient::AgentStartResult::Failed;

    LibreCelik window(std::move(gateway));
    // Opening the window already asked once, on its own.
    EXPECT_EQ(scripted->callLog.count(QStringLiteral("requestAgentStart")), 1);

    auto* panel = window.findChild<AgentStateWidget*>();
    ASSERT_NE(panel, nullptr);
    auto* retry = panel->findChild<QPushButton*>();
    ASSERT_NE(retry, nullptr);

    scripted->scriptedStartResult = LibreSCRS::AgentClient::AgentStartResult::Running;
    retry->click();

    EXPECT_EQ(scripted->callLog.count(QStringLiteral("requestAgentStart")), 2);
    EXPECT_EQ(scripted->presence(), PresenceState::Ready);
    EXPECT_TRUE(panel->isHidden());
}

/// The panel's "Try again" is held while the client is still answering a start
/// (on Linux it waits for the bus and keeps the window live meanwhile), and
/// comes back once the start has its answer.
TEST_F(MainWindowTest, TryAgainIsHeldWhileTheAgentIsBeingStarted)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::AgentUnavailable;
    scripted->scriptedStartResult = LibreSCRS::AgentClient::AgentStartResult::Failed;

    LibreCelik window(std::move(gateway));
    ASSERT_EQ(scripted->callLog.count(QStringLiteral("requestAgentStart")), 1);
    auto* panel = window.findChild<AgentStateWidget*>();
    ASSERT_NE(panel, nullptr);
    auto* retry = panel->findChild<QPushButton*>();
    ASSERT_NE(retry, nullptr);
    ASSERT_TRUE(retry->isEnabled());

    bool enabledDuringTheStart = true;
    scripted->duringAgentStart = [&] {
        enabledDuringTheStart = retry->isEnabled();
        scripted->duringAgentStart = nullptr;
        retry->click();
    };
    retry->click();

    EXPECT_FALSE(enabledDuringTheStart);
    EXPECT_EQ(scripted->callLog.count(QStringLiteral("requestAgentStart")), 2);
    EXPECT_TRUE(retry->isEnabled());
}

/// While the agent is out of reach the window must not claim that no card was
/// detected: it cannot see the readers to know. The guided panel is the only
/// honest copy in that state, so the empty-state text is suppressed.
TEST_F(MainWindowTest, SuppressesTheNoCardCopyWhileTheAgentIsOutOfReach)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    gateway->scriptedPresence = PresenceState::AgentMissing;

    LibreCelik window(std::move(gateway));

    auto* emptyStateCopy = window.findChild<QLabel*>(QStringLiteral("label_3"));
    ASSERT_NE(emptyStateCopy, nullptr);
    EXPECT_TRUE(emptyStateCopy->isHidden());
}

/// The mirror of the case above: once the agent answers, the window is again
/// entitled to say that no card is present, so the copy comes back.
TEST_F(MainWindowTest, RestoresTheNoCardCopyOnceTheAgentAnswers)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    gateway->scriptedPresence = PresenceState::Ready;

    LibreCelik window(std::move(gateway));

    auto* emptyStateCopy = window.findChild<QLabel*>(QStringLiteral("label_3"));
    ASSERT_NE(emptyStateCopy, nullptr);
    EXPECT_FALSE(emptyStateCopy->isHidden());
}

/// A card that wants an unlock the window cannot name (a method added to the
/// wire after this build) is announced as waiting for that unlock — not as an
/// ordinary read, which would tell the holder nothing is asked of them while
/// the agent's prompt is about to appear.
TEST_F(MainWindowTest, ACardWantingAnUnlockIsAnnouncedAsWaitingForIt)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    gateway->scriptedPresence = PresenceState::Ready;
    gateway->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader"), true, QStringLiteral("c1")}};
    auto* controller = new FakeCardController(gateway.get());
    controller->scriptedCardId = QStringLiteral("c1");
    controller->scriptedCaps = LibreSCRS::AgentClient::Cap::IdentityData;
    controller->scriptedUnlockRequired = true;
    controller->holdRead = true;
    gateway->registerCardController(QStringLiteral("c1"), controller);

    LibreCelik window(std::move(gateway));

    bool announced = false;
    for (const QLabel* label : window.findChildren<QLabel*>()) {
        announced = announced || label->text() == QStringLiteral("lc-agent-awaiting-preauth");
    }
    EXPECT_TRUE(announced);
    EXPECT_TRUE(controller->callLog.contains(QStringLiteral("startRead")));
}

namespace {

/// A window holding one PKI-only card ("c1") with one certificate, so its page
/// is the token page and carries the certificate section.
struct PkiCardWindow
{
    FakeAgentGateway* gateway = nullptr;
    std::unique_ptr<LibreCelik> window;

    PkiCardWindow()
    {
        auto owned = std::make_unique<FakeAgentGateway>();
        gateway = owned.get();
        gateway->scriptedPresence = PresenceState::Ready;
        gateway->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader"), true, QStringLiteral("c1")}};
        auto* controller = new FakeCardController(gateway);
        controller->scriptedCardId = QStringLiteral("c1");
        controller->scriptedReaderId = QStringLiteral("r1");
        controller->scriptedCaps = LibreSCRS::AgentClient::Cap::Pki;
        LibreSCRS::AgentClient::CertificateInfo cert;
        cert.id = QStringLiteral("cert-1");
        cert.subject = QStringLiteral("CN=Holder");
        controller->scriptedCerts = {cert};
        gateway->registerCardController(QStringLiteral("c1"), controller);
        window = std::make_unique<LibreCelik>(std::move(owned));
    }

    [[nodiscard]] TokenSection* section() const
    {
        return window->findChild<TokenSection*>();
    }
};

/// Runs what a return to the top-level event loop would run: queued calls and
/// the deferred deletions posted while handling them.
void settle()
{
    for (int round = 0; round < 3; ++round) {
        QCoreApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    }
}

/// A safety net for the defect these cases guard: a dialog or menu that
/// blocks in its own loop would otherwise hang the suite instead of failing it.
void closeAnyModalSoon()
{
    QTimer::singleShot(3000, [] {
        if (QWidget* modal = QApplication::activeModalWidget())
            modal->close();
        if (QWidget* popup = QApplication::activePopupWidget())
            popup->close();
    });
}

} // namespace

/// Pulling the card while its certificate viewer is open destroys the card's
/// page. The viewer must survive that as an ordinary heap window that closes
/// itself — not as an object on a stack frame or among the page's children,
/// which the page teardown would delete under the dialog's own loop.
TEST_F(MainWindowTest, PullingTheCardClosesItsCertificateViewer)
{
    PkiCardWindow fixture;
    TokenSection* section = fixture.section();
    ASSERT_NE(section, nullptr);

    LibreSCRS::AgentClient::CertificateInfo cert;
    cert.id = QStringLiteral("cert-1");
    closeAnyModalSoon();
    emit section->certificateDetailsRequested(cert);
    settle();

    QPointer<CertificateViewerDlg> viewer = fixture.window->findChild<CertificateViewerDlg*>();
    ASSERT_FALSE(viewer.isNull());
    EXPECT_TRUE(viewer->isVisible());

    fixture.gateway->removeCard(QStringLiteral("c1"));
    settle();

    EXPECT_TRUE(viewer.isNull());
    EXPECT_EQ(fixture.window->findChild<TokenSection*>(), nullptr);
}

/// The same teardown with the certificate's context menu open: the menu is a
/// child of the section the page teardown deletes, so it has to be a heap
/// object that goes with it, not one on the stack of the handler that showed it.
TEST_F(MainWindowTest, PullingTheCardWithTheCertificateMenuOpenTearsDownCleanly)
{
    PkiCardWindow fixture;
    TokenSection* section = fixture.section();
    ASSERT_NE(section, nullptr);
    auto* tree = section->findChild<QTreeWidget*>();
    ASSERT_NE(tree, nullptr);
    QTreeWidgetItem* certItem = nullptr;
    for (QTreeWidgetItemIterator it(tree); *it != nullptr; ++it) {
        if ((*it)->text(0).contains(QStringLiteral("Holder")) || (*it)->text(1).contains(QStringLiteral("Holder"))) {
            certItem = *it;
            break;
        }
    }
    ASSERT_NE(certItem, nullptr);
    certItem->parent()->setExpanded(true);
    section->setExpanded(true);
    fixture.window->show();
    settle();

    closeAnyModalSoon();
    emit tree->customContextMenuRequested(tree->visualItemRect(certItem).center());
    settle();
    QPointer<QMenu> menu = section->findChild<QMenu*>();
    ASSERT_FALSE(menu.isNull());

    fixture.gateway->removeCard(QStringLiteral("c1"));
    settle();

    EXPECT_TRUE(menu.isNull());
    EXPECT_EQ(fixture.window->findChild<TokenSection*>(), nullptr);
}

namespace {

/// A reader holding a card the window reads: identity first, then the generic
/// token page (the scripted gateway advertises no card type, so the PKI bit
/// alone picks the page).
FakeCardController* addReadableCard(FakeAgentGateway& gateway, const QString& readerId, const QString& readerName,
                                    const QString& cardId)
{
    gateway.scriptedReaders.append({readerId, readerName, true, cardId});
    auto* controller = new FakeCardController(&gateway);
    controller->scriptedCardId = cardId;
    controller->scriptedReaderId = readerId;
    controller->scriptedCaps = LibreSCRS::AgentClient::Cap::IdentityData | LibreSCRS::AgentClient::Cap::Pki;
    gateway.registerCardController(cardId, controller);
    return controller;
}

} // namespace

/// Choosing another reader while the first card is still being read lets that
/// read finish: the agent serves each reader on its own worker, so nothing
/// waits on the card the holder looked away from, and cancelling it left the
/// page without its last group (the photo) and the status bar saying the
/// operation was cancelled.
TEST_F(MainWindowTest, ChoosingAnotherReaderLetsTheReadLeftBehindFinish)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    FakeCardController* first =
        addReadableCard(*scripted, QStringLiteral("r1"), QStringLiteral("Reader One"), QStringLiteral("c1"));
    FakeCardController* second =
        addReadableCard(*scripted, QStringLiteral("r2"), QStringLiteral("Reader Two"), QStringLiteral("c2"));
    first->holdRead = true;
    second->holdRead = true;

    LibreCelik window(std::move(gateway));
    auto* selector = window.findChild<QComboBox*>(QStringLiteral("readerComboBox"));
    ASSERT_NE(selector, nullptr);
    ASSERT_EQ(selector->count(), 2);
    ASSERT_EQ(selector->currentIndex(), 0);

    selector->setCurrentIndex(1);
    emit first->identityReady({});

    EXPECT_FALSE(first->callLog.contains(QStringLiteral("cancel"))) << "leaving a reader cancelled its read";
    EXPECT_TRUE(first->callLog.contains(QStringLiteral("requestCertificates")))
        << "the read left behind did not reach its page";
    EXPECT_EQ(selector->currentIndex(), 1) << "the finished read pulled the view back";
}

/// A read that failed (here: the access-number window was dismissed) leaves its
/// reason on the status bar; when the retry of the SAME card then succeeds,
/// that reason is stale and must go.
TEST_F(MainWindowTest, ASuccessfulRetryClearsTheReasonTheFailedAttemptLeft)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    FakeCardController* card =
        addReadableCard(*scripted, QStringLiteral("r1"), QStringLiteral("Reader One"), QStringLiteral("c1"));
    card->failNextRead = true;
    card->scriptedError = QStringLiteral("operation cancelled");
    card->scriptedErrorCode = LibreSCRS::AgentClient::ErrorCode::PrompterError;

    LibreCelik window(std::move(gateway));
    ASSERT_EQ(window.statusBar()->currentMessage(), QStringLiteral("operation cancelled"));
    auto* retryPage = window.findChild<librecelik::agent::CardRetryPage*>();
    ASSERT_NE(retryPage, nullptr);
    auto* retry = retryPage->findChild<QPushButton*>();
    ASSERT_NE(retry, nullptr);

    retry->click();

    EXPECT_TRUE(card->callLog.contains(QStringLiteral("requestCertificates"))) << "the retried read did not succeed";
    EXPECT_TRUE(window.statusBar()->currentMessage().isEmpty())
        << "a successful read left the failed attempt's reason on screen";
}

/// The same rule without the button: a read of that card can also succeed
/// because the window started it on its own (a late card-type resolution
/// does), and its success makes the failed attempt's reason just as stale.
TEST_F(MainWindowTest, ASuccessWithoutTheRetryButtonClearsTheCardsOwnReason)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    FakeCardController* card =
        addReadableCard(*scripted, QStringLiteral("r1"), QStringLiteral("Reader One"), QStringLiteral("c1"));
    card->failNextRead = true;
    card->scriptedError = QStringLiteral("operation cancelled");
    card->scriptedErrorCode = LibreSCRS::AgentClient::ErrorCode::PrompterError;

    LibreCelik window(std::move(gateway));
    ASSERT_EQ(window.statusBar()->currentMessage(), QStringLiteral("operation cancelled"));

    emit card->identityReady({});

    ASSERT_TRUE(card->callLog.contains(QStringLiteral("requestCertificates")));
    EXPECT_TRUE(window.statusBar()->currentMessage().isEmpty())
        << "a successful read left the failed attempt's reason on screen";
}

/// The status bar is one line for the whole window: another card's success
/// says nothing about the card that failed, so its reason stays.
TEST_F(MainWindowTest, AnotherCardsSuccessLeavesTheFailedCardsReason)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    FakeCardController* reading =
        addReadableCard(*scripted, QStringLiteral("r1"), QStringLiteral("Reader One"), QStringLiteral("c1"));
    FakeCardController* failing =
        addReadableCard(*scripted, QStringLiteral("r2"), QStringLiteral("Reader Two"), QStringLiteral("c2"));
    reading->holdRead = true;
    failing->failNextRead = true;
    failing->scriptedError = QStringLiteral("operation cancelled");
    failing->scriptedErrorCode = LibreSCRS::AgentClient::ErrorCode::PrompterError;

    LibreCelik window(std::move(gateway));
    ASSERT_EQ(window.statusBar()->currentMessage(), QStringLiteral("operation cancelled"));

    emit reading->identityReady({});

    ASSERT_TRUE(reading->callLog.contains(QStringLiteral("requestCertificates")));
    EXPECT_EQ(window.statusBar()->currentMessage(), QStringLiteral("operation cancelled"))
        << "one card's success cleared another card's reason";
}

/// The card can be announced before any reader names it as its own (after a
/// replug or a wake the readers are rebuilt). The selector must then show a
/// plain "card reader", never the card's object id, and take the reader's name
/// once the reader catches up.
TEST_F(MainWindowTest, TheReaderLabelNeverShowsTheObjectIdAndCatchesUpWithTheReader)
{
    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    FakeCardController* first =
        addReadableCard(*scripted, QStringLiteral("r1"), QStringLiteral("Reader One"), QStringLiteral("c1"));
    first->holdRead = true;
    auto* early = new FakeCardController(scripted);
    early->scriptedCardId = QStringLiteral("obj/9");
    early->scriptedReaderId = QStringLiteral("r2");
    early->scriptedCaps = LibreSCRS::AgentClient::Cap::IdentityData | LibreSCRS::AgentClient::Cap::Pki;
    early->holdRead = true;
    scripted->registerCardController(QStringLiteral("obj/9"), early);
    // The reader exists but does not hold the card yet.
    scripted->scriptedReaders.append({QStringLiteral("r2"), QStringLiteral("Reader Two"), false, QString()});

    LibreCelik window(std::move(gateway));
    auto* selector = window.findChild<QComboBox*>(QStringLiteral("readerComboBox"));
    ASSERT_NE(selector, nullptr);

    emit scripted->cardChanged(QStringLiteral("obj/9"));
    ASSERT_EQ(selector->count(), 2);
    EXPECT_EQ(selector->itemText(1), QStringLiteral("lc-reader-unnamed")) << "the selector showed the object id";

    scripted->scriptedReaders[1] = {QStringLiteral("r2"), QStringLiteral("Reader Two"), true, QStringLiteral("obj/9")};
    emit scripted->readersChanged();

    EXPECT_EQ(selector->itemText(1), QStringLiteral("Reader Two")) << "the label did not follow the reader";
    EXPECT_EQ(selector->itemText(0), QStringLiteral("Reader One"));
}

namespace {

/// The English catalog, installed for one case: the reader line substitutes
/// the name into a translated template, and the bare id has no place for it.
struct EnglishCatalog
{
    QTranslator translator;
    bool loaded = false;

    EnglishCatalog()
    {
        loaded = translator.load(QStringLiteral("LibreCelik_en"), QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT));
        if (loaded)
            QCoreApplication::installTranslator(&translator);
    }
    ~EnglishCatalog()
    {
        QCoreApplication::removeTranslator(&translator);
    }
    EnglishCatalog(const EnglishCatalog&) = delete;
    EnglishCatalog& operator=(const EnglishCatalog&) = delete;
};

} // namespace

/// The retry page names its reader too (the selector is hidden while there is
/// only one page); that line follows the reader just as the selector does.
TEST_F(MainWindowTest, TheRetryPageNamesTheReaderOnceTheReaderCatchesUp)
{
    EnglishCatalog english;
    ASSERT_TRUE(english.loaded);

    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    auto* early = new FakeCardController(scripted);
    early->scriptedCardId = QStringLiteral("obj/9");
    early->scriptedReaderId = QStringLiteral("r1");
    early->scriptedCaps = LibreSCRS::AgentClient::Cap::IdentityData | LibreSCRS::AgentClient::Cap::Pki;
    early->failNextRead = true;
    early->scriptedError = QStringLiteral("operation cancelled");
    early->scriptedErrorCode = LibreSCRS::AgentClient::ErrorCode::PrompterError;
    scripted->registerCardController(QStringLiteral("obj/9"), early);
    scripted->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader One"), false, QString()}};

    LibreCelik window(std::move(gateway));
    emit scripted->cardChanged(QStringLiteral("obj/9"));
    auto* readerLine = window.findChild<QLabel*>(QStringLiteral("cardRetryReader"));
    ASSERT_NE(readerLine, nullptr);
    EXPECT_TRUE(readerLine->text().contains(QStringLiteral("Card reader"))) << readerLine->text().toStdString();
    EXPECT_FALSE(readerLine->text().contains(QStringLiteral("obj/9"))) << "the retry page showed the object id";

    scripted->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader One"), true, QStringLiteral("obj/9")}};
    emit scripted->readersChanged();

    EXPECT_TRUE(readerLine->text().contains(QStringLiteral("Reader One"))) << readerLine->text().toStdString();
}

/// Keys the controller already knows when the token section is built reach
/// that section: a PIN that cannot be changed but guards a key waiting for
/// activation offers it from its row. The section must not depend on a later
/// announcement, which a failed read would never send.
TEST_F(MainWindowTest, KeysKnownBeforeTheSectionIsBuiltReachIt)
{
    EnglishCatalog english;
    ASSERT_TRUE(english.loaded);

    LibreSCRS::AgentClient::KeyInfo key;
    key.keyIdentity = QByteArray(32, 0x5A);
    key.label = QStringLiteral("Signing key");
    key.activationPending = true;
    key.activatable = true;
    LibreSCRS::AgentClient::CredentialRecord pin;
    pin.id = QStringLiteral("pin-2");
    pin.label = QStringLiteral("Signing PIN");
    pin.state = LibreSCRS::AgentClient::CredentialState::Operational;
    pin.canChange = false;
    pin.protects = {key.keyIdentity};

    auto gateway = std::make_unique<FakeAgentGateway>();
    gateway->scriptedPresence = PresenceState::Ready;
    gateway->scriptedFeatures = {QStringLiteral("credentials")};
    gateway->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader"), true, QStringLiteral("c1")}};
    auto* controller = new FakeCardController(gateway.get());
    controller->scriptedCardId = QStringLiteral("c1");
    controller->scriptedReaderId = QStringLiteral("r1");
    controller->scriptedCaps = LibreSCRS::AgentClient::Cap::Pki | LibreSCRS::AgentClient::Cap::PinManagement;
    controller->scriptedCredentials = {pin};
    controller->scriptedKeys = QList<LibreSCRS::AgentClient::KeyInfo>{key}; // known, and never announced again
    gateway->registerCardController(QStringLiteral("c1"), controller);
    LibreCelik window(std::move(gateway));

    auto* section = window.findChild<TokenSection*>();
    ASSERT_NE(section, nullptr);
    auto* tree = section->findChild<QTreeWidget*>();
    ASSERT_NE(tree, nullptr);
    QTreeWidgetItem* pinItem = tree->topLevelItem(1)->childCount() > 0 ? tree->topLevelItem(1)->child(0) : nullptr;
    ASSERT_NE(pinItem, nullptr);
    section->setExpanded(true);
    window.show();
    settle();

    closeAnyModalSoon();
    emit tree->customContextMenuRequested(tree->visualItemRect(pinItem).center());
    settle();
    QStringList texts;
    for (QMenu* menu : section->findChildren<QMenu*>()) {
        for (const QAction* action : menu->actions())
            texts << action->text();
        menu->close();
    }
    settle();
    EXPECT_TRUE(texts.contains(QStringLiteral("Activate the key “Signing key”"))) << texts.join(u'|').toStdString();
}

/// The same for a card no driver matched: its page is the only thing the window
/// shows for it, and it names the reader.
TEST_F(MainWindowTest, TheUnreadableCardPageNamesTheReaderOnceTheReaderCatchesUp)
{
    EnglishCatalog english;
    ASSERT_TRUE(english.loaded);

    auto gateway = std::make_unique<FakeAgentGateway>();
    FakeAgentGateway* scripted = gateway.get();
    scripted->scriptedPresence = PresenceState::Ready;
    auto* early = new FakeCardController(scripted);
    early->scriptedCardId = QStringLiteral("obj/9");
    early->scriptedReaderId = QStringLiteral("r1");
    early->scriptedAtr = QStringLiteral("3B818001808012");
    scripted->registerCardController(QStringLiteral("obj/9"), early);
    scripted->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader One"), false, QString()}};

    LibreCelik window(std::move(gateway));
    emit scripted->cardChanged(QStringLiteral("obj/9"));
    auto* readerLine = window.findChild<QLabel*>(QStringLiteral("cardStatusReader"));
    ASSERT_NE(readerLine, nullptr);
    EXPECT_TRUE(readerLine->text().contains(QStringLiteral("Card reader"))) << readerLine->text().toStdString();
    EXPECT_FALSE(readerLine->text().contains(QStringLiteral("obj/9"))) << "the page showed the object id";

    scripted->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader One"), true, QStringLiteral("obj/9")}};
    emit scripted->readersChanged();

    EXPECT_TRUE(readerLine->text().contains(QStringLiteral("Reader One"))) << readerLine->text().toStdString();
}

// --- a card the agent is still recognising --------------------------------
//
// The agent publishes a card as soon as it is inserted, before it knows which
// driver serves it: until then the card has no capabilities, no unlock
// question and no type, so judging it would call a perfectly readable card
// unrecognised. The page waits instead, and judges once, when the controller
// says the card is resolved.

class CardPage : public OffscreenGuiTest
{};

namespace {

/// A window whose one reader ("r1") holds card "c1", still being resolved.
struct ResolvingCardWindow
{
    FakeAgentGateway* gateway = nullptr;
    FakeCardController* controller = nullptr;
    std::unique_ptr<LibreCelik> window;

    ResolvingCardWindow()
    {
        auto owned = std::make_unique<FakeAgentGateway>();
        gateway = owned.get();
        gateway->scriptedPresence = PresenceState::Ready;
        gateway->scriptedReaders = {{QStringLiteral("r1"), QStringLiteral("Reader"), true, QStringLiteral("c1")}};
        controller = new FakeCardController(gateway);
        controller->scriptedCardId = QStringLiteral("c1");
        controller->scriptedReaderId = QStringLiteral("r1");
        controller->scriptedAtr = QStringLiteral("3B818001808012");
        controller->scriptedResolving = true; // and no capabilities yet
        gateway->registerCardController(QStringLiteral("c1"), controller);
        window = std::make_unique<LibreCelik>(std::move(owned));
    }

    /// The card turns out to be a PKI card with one certificate.
    void scriptAPkiCard() const
    {
        controller->scriptedCaps = LibreSCRS::AgentClient::Cap::Pki;
        LibreSCRS::AgentClient::CertificateInfo cert;
        cert.id = QStringLiteral("cert-1");
        cert.subject = QStringLiteral("CN=Holder");
        controller->scriptedCerts = {cert};
    }

    [[nodiscard]] int selectorRows() const
    {
        auto* selector = window->findChild<QComboBox*>(QStringLiteral("readerComboBox"));
        return selector != nullptr ? selector->count() : -1;
    }

    /// Whether the card's page still says it is being read. The page a
    /// verdict replaces is deleted later, so the pending deletions run first.
    [[nodiscard]] bool showsReading() const
    {
        settle();
        for (const QLabel* label : window->findChildren<QLabel*>()) {
            if (label->text() == QStringLiteral("lc-reading-card"))
                return true;
        }
        return false;
    }

    /// How many times the card was judged readable: every judgment of a PKI
    /// card asks for its certificates exactly once.
    [[nodiscard]] qsizetype certificateRequests() const
    {
        return controller->callLog.count(QStringLiteral("requestCertificates"));
    }
};

} // namespace

TEST_F(CardPage, ResolvingCardShowsReadingAndCallsNothing)
{
    ResolvingCardWindow fixture;

    EXPECT_EQ(fixture.selectorRows(), 1);
    EXPECT_TRUE(fixture.showsReading());
    EXPECT_EQ(fixture.window->findChild<librecelik::agent::CardStatusPage*>(), nullptr)
        << "a card still being resolved was judged unrecognised";
    EXPECT_TRUE(fixture.controller->callLog.isEmpty()) << fixture.controller->callLog.join(u',').toStdString();
}

TEST_F(CardPage, JudgesOnceAtResolved)
{
    ResolvingCardWindow fixture;
    fixture.scriptAPkiCard();
    fixture.controller->endResolution();

    // Judged as what it is, on the page it already had.
    EXPECT_EQ(fixture.selectorRows(), 1);
    EXPECT_EQ(fixture.window->findChild<librecelik::agent::CardStatusPage*>(), nullptr);
    EXPECT_EQ(fixture.certificateRequests(), 1) << fixture.controller->callLog.join(u',').toStdString();
    // The card's read state survived the move: the certificates the read
    // delivered reached the section.
    auto* section = fixture.window->findChild<TokenSection*>();
    ASSERT_NE(section, nullptr);
    auto* tree = section->findChild<QTreeWidget*>();
    ASSERT_NE(tree, nullptr);
    EXPECT_EQ(tree->topLevelItem(0)->childCount(), 1);

    // Later roster events for the same card do not judge it again.
    emit fixture.gateway->cardChanged(QStringLiteral("c1"));
    emit fixture.gateway->readersChanged();
    EXPECT_EQ(fixture.selectorRows(), 1);
    EXPECT_EQ(fixture.certificateRequests(), 1) << fixture.controller->callLog.join(u',').toStdString();
}

TEST_F(CardPage, UnmatchedCardAfterResolutionShowsNoDriverAsToday)
{
    ResolvingCardWindow fixture;
    fixture.controller->endResolution(); // resolved, and still no capabilities

    EXPECT_EQ(fixture.selectorRows(), 1);
    EXPECT_NE(fixture.window->findChild<librecelik::agent::CardStatusPage*>(), nullptr);
    EXPECT_FALSE(fixture.showsReading());
    EXPECT_TRUE(fixture.controller->callLog.isEmpty()) << fixture.controller->callLog.join(u',').toStdString();
}

TEST_F(CardPage, RefreshAfterALostTransitionLeavesTheSpinner)
{
    ResolvingCardWindow fixture;
    fixture.scriptAPkiCard();
    // The end of resolution happened before the client listened for it.
    fixture.controller->endResolutionUnannounced();
    EXPECT_TRUE(fixture.showsReading());
    EXPECT_EQ(fixture.certificateRequests(), 0);

    // The holder's refresh: the re-discovery delivers what was lost.
    fixture.gateway->refreshReconciles = true;
    fixture.gateway->refresh();

    EXPECT_FALSE(fixture.showsReading());
    EXPECT_EQ(fixture.selectorRows(), 1);
    EXPECT_EQ(fixture.certificateRequests(), 1) << fixture.controller->callLog.join(u',').toStdString();
    EXPECT_NE(fixture.window->findChild<TokenSection*>(), nullptr);
}
