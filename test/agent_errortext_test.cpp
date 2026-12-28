// SPDX-License-Identifier: GPL-3.0-or-later
// SPDX-FileCopyrightText: 2026 hirashix0

#include "agent/errortext.h"

#include "qstring_printto.h"

#include <LibreSCRS/AgentClient/FailureCopy.h>

#include <QCoreApplication>
#include <QString>
#include <QTranslator>

#include <gtest/gtest.h>

#include <algorithm>

using namespace LibreSCRS::AgentClient;

TEST(ErrorText, CallErrorWinsWhenEngaged)
{
    const QString t = librecelik::agent::errorText(ErrorCode::None, CallError::AgentUnavailable, {}, {});
    EXPECT_FALSE(t.isEmpty());
    EXPECT_NE(t, librecelik::agent::errorText(ErrorCode::CardRemoved, CallError::None, {}, {}));
}

// An unknown key no longer buys the agent's prose a free pass: the code axis is
// consulted first, and a code this build names answers in the user's language.
TEST(ErrorText, NamedCodeBeatsTheAgentsProseEvenWithAKeyPresent)
{
    const QString prose = QStringLiteral("Future thing");
    const QString text =
        librecelik::agent::errorText(ErrorCode::ParseError, CallError::None, QStringLiteral("future.key"), prose);
    EXPECT_NE(text, prose);
    EXPECT_FALSE(text.isEmpty());
    // It is the copy for THIS code, not a generic that happens not to be prose.
    EXPECT_NE(text, librecelik::agent::errorText(ErrorCode::None, CallError::None, {}, {}));
}

// The other half of the same rule: when nothing names the failure, the agent's
// authored message is all that carries meaning and must still reach the user
// untouched. A code past this build's tail is still a code the agent NAMED, so
// it is treated like a known one, as every client of the agent treats it: the
// generic headline, with the agent's message as the detail below it.
TEST(ErrorText, UnnamedCodeStillPassesTheAgentsFallbackText)
{
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::None, QStringLiteral("future.key"),
                                           QStringLiteral("Future thing")),
              QStringLiteral("Future thing"));
    EXPECT_EQ(librecelik::agent::errorText(static_cast<ErrorCode>(9999), CallError::None, QStringLiteral("future.key"),
                                           QStringLiteral("Future thing")),
              librecelik::agent::errorText(ErrorCode::None, CallError::None, {}, {}) +
                  QStringLiteral("\nFuture thing"));
}
TEST(ErrorText, AnsweredRefusalPassesTheAgentsProseThroughWithoutAKey)
{
    // The entry-refusal shape (AgentOperation::failEntry): the agent ANSWERED
    // with a classified refusal — errorCode None, callError InvalidArguments /
    // AccessDenied / ProtocolError — and its authored message arrives as the
    // FALLBACK with an EMPTY key. That prose is the only precise record of
    // why (caught on the hardware bench: "tsaUrl is only meaningful for the
    // timestamped/long-term family" rendered as the generic no-reason line).
    const QString prose = QStringLiteral("tsaUrl is only meaningful for the timestamped/long-term family");
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::InvalidArguments, {}, prose), prose);
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::AccessDenied, {}, prose), prose);
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::ProtocolError, {}, prose), prose);
}

TEST(ErrorText, TransportClassFailuresKeepTheCoarseCopyOverRawBusText)
{
    // The transport axis never reached (or never heard back from) the agent:
    // its message is raw bus text written for a developer, and the coarse
    // localized line must win.
    const QString busText = QStringLiteral("org.freedesktop.DBus.Error.NoReply: did not receive a reply");
    EXPECT_NE(librecelik::agent::errorText(ErrorCode::None, CallError::Timeout, {}, busText), busText);
    EXPECT_NE(librecelik::agent::errorText(ErrorCode::None, CallError::AgentUnavailable, {}, busText), busText);
    EXPECT_NE(librecelik::agent::errorText(ErrorCode::None, CallError::TransportFailure, {}, busText), busText);
}

TEST(ErrorText, UnknownFutureCodeYieldsGenericNotEmpty)
{
    EXPECT_FALSE(librecelik::agent::errorText(static_cast<ErrorCode>(9999), CallError::None, {}, {}).isEmpty());
}
// A key the card will not use until a step this software does not offer has
// been taken: the client library words that one sentence for every client, and
// LC's own copy is its translation — in the source language, the very same
// sentence, not the generic line and not a more specific claim of its own.
TEST(ErrorText, KeyNotActiveHasItsOwnSentence)
{
    ASSERT_NE(QCoreApplication::instance(), nullptr);
    QTranslator english;
    const QString qmDir = QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT);
    ASSERT_TRUE(english.load(QStringLiteral("LibreCelik_en"), qmDir))
        << "failed to load LibreCelik_en.qm from " << qmDir.toStdString();
    ASSERT_TRUE(QCoreApplication::installTranslator(&english));
    const QString text = librecelik::agent::errorText(ErrorCode::KeyNotActive, CallError::None, {}, {});
    const QString generic = librecelik::agent::errorText(ErrorCode::None, CallError::None, {}, {});
    QCoreApplication::removeTranslator(&english);

    ASSERT_FALSE(errorCodeSentence(ErrorCode::KeyNotActive).isEmpty());
    EXPECT_EQ(text, errorCodeSentence(ErrorCode::KeyNotActive));
    EXPECT_NE(text, generic);
}

// A refused long-term signature: in the source language the sentences are the
// client library's own, so LC and the other clients say the same.
TEST(ErrorText, LongTermRefusalsUseTheSharedSentences)
{
    ASSERT_NE(QCoreApplication::instance(), nullptr);
    QTranslator english;
    const QString qmDir = QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT);
    ASSERT_TRUE(english.load(QStringLiteral("LibreCelik_en"), qmDir))
        << "failed to load LibreCelik_en.qm from " << qmDir.toStdString();
    ASSERT_TRUE(QCoreApplication::installTranslator(&english));
    for (const ErrorCode code :
         {ErrorCode::ChainIncomplete, ErrorCode::RevocationUnavailable, ErrorCode::TsaRevocationUnavailable}) {
        const QString shared = errorCodeSentence(code);
        EXPECT_FALSE(shared.isEmpty()) << static_cast<int>(code);
        EXPECT_EQ(librecelik::agent::errorText(code, CallError::None, {}, {}), shared);
    }
    QCoreApplication::removeTranslator(&english);
}

TEST(PhaseText, EveryEnumeratorIncludingCreatedHasText)
{
    // Created (=0) is a REAL pre-first-report value, not a sentinel; a
    // future unknown value falls to the same created/preparing text.
    for (auto p : {OperationPhase::Created, OperationPhase::Connecting, OperationPhase::AwaitingConsent,
                   OperationPhase::Authenticating, OperationPhase::Reading, OperationPhase::Signing,
                   OperationPhase::Timestamping, OperationPhase::Done, OperationPhase::Queued})
        EXPECT_FALSE(librecelik::agent::phaseText(p).isEmpty());
    EXPECT_FALSE(librecelik::agent::phaseText(static_cast<OperationPhase>(99)).isEmpty());
}
TEST(PhaseText, AQueuedOperationIsNotShownAsPreparing)
{
    // Waiting behind another operation on the same card is its own state; the
    // "preparing" line of a phase this build cannot name would hide it.
    EXPECT_NE(librecelik::agent::phaseText(OperationPhase::Queued),
              librecelik::agent::phaseText(OperationPhase::Created));
}
TEST(OutcomeText, UnspecifiedRendersItsOwnText)
{
    EXPECT_FALSE(librecelik::agent::outcomeText(CredentialOutcome::Unspecified).isEmpty());
}

namespace {

/// Installs the Serbian catalog for the duration of one test, because the
/// defect this suite pins is invisible in English: the leaked string and the
/// correct one are the same words when the session language is the one the
/// agent authors its fallbacks in. The translator is removed again in TearDown
/// so it cannot colour any other suite in this binary.
///
/// The .qm directory is baked in at compile time (see this target's
/// LIBRECELIK_TRANSLATIONS_DIR_DEFAULT in test/CMakeLists.txt) — the same
/// pattern SlotLabelFormatterTests uses, and it avoids depending on a CTest
/// ENVIRONMENT property.
class ErrorTextSerbian : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ASSERT_NE(QCoreApplication::instance(), nullptr);
        translator = new QTranslator();
        const QString qmDir = QStringLiteral(LIBRECELIK_TRANSLATIONS_DIR_DEFAULT);
        ASSERT_TRUE(translator->load(QStringLiteral("LibreCelik_sr_RS"), qmDir))
            << "failed to load LibreCelik_sr_RS.qm from " << qmDir.toStdString();
        ASSERT_TRUE(QCoreApplication::installTranslator(translator));
    }

    void TearDown() override
    {
        QCoreApplication::removeTranslator(translator);
        delete translator;
        translator = nullptr;
    }

    /// Serbian ships in Cyrillic, so script is a stable proof that the catalog
    /// answered — stronger than comparing against a sentence copied out of the
    /// .ts file, which would only re-assert the copy against itself.
    [[nodiscard]] static bool hasCyrillic(const QString& text)
    {
        return std::ranges::any_of(text, [](QChar c) { return c.script() == QChar::Script_Cyrillic; });
    }

    QTranslator* translator = nullptr;
};

} // namespace

// THE regression: a failure the agent answered with a code AND an English
// sentence must render in the session language. Before the resolution order was
// inverted, the presence of any message key handed the English sentence
// straight to a Serbian-speaking user.
TEST_F(ErrorTextSerbian, NamedCodeRendersSerbianRatherThanTheAgentsEnglishProse)
{
    const QString prose = QStringLiteral("The data read from the card could not be interpreted.");
    const QString text =
        librecelik::agent::errorText(ErrorCode::ParseError, CallError::None, QStringLiteral("future.key"), prose);

    EXPECT_NE(text, prose) << "the agent's English prose reached a Serbian session";
    EXPECT_TRUE(hasCyrillic(text)) << "rendered \"" << text.toStdString() << "\", which is not the Serbian copy";
}

// The agent's line for a refused long-term signature is the shared sentence in
// English. A Serbian user reads the translation alone, not both. The advice
// names the level and the server as the signing page does.
TEST_F(ErrorTextSerbian, LongTermRefusalsAreReadInSerbianAlone)
{
    for (const ErrorCode code :
         {ErrorCode::ChainIncomplete, ErrorCode::RevocationUnavailable, ErrorCode::TsaRevocationUnavailable}) {
        const QString text = librecelik::agent::errorText(code, CallError::None, QStringLiteral("op.sign_failed"),
                                                          errorCodeSentence(code));
        EXPECT_TRUE(hasCyrillic(text)) << text.toStdString();
        EXPECT_FALSE(text.contains(QLatin1Char('\n'))) << text.toStdString();
        EXPECT_NE(text, librecelik::agent::errorText(ErrorCode::SigningEngineError, CallError::None, {}, {}));
    }
    const QString service = librecelik::agent::errorText(ErrorCode::TsaRevocationUnavailable, CallError::None, {}, {});
    EXPECT_TRUE(service.contains(QStringLiteral("B-T"))) << service.toStdString();
    EXPECT_TRUE(service.contains(QStringLiteral("TSA сервер"))) << service.toStdString();
    // A list that could not be fetched is a reason too, and a retry helps then.
    const QString issuer = librecelik::agent::errorText(ErrorCode::ChainIncomplete, CallError::None, {}, {});
    EXPECT_TRUE(issuer.contains(QStringLiteral("интернет"))) << issuer.toStdString();
}

// One code covers many distinct failures on the signing and reader classes,
// and the distinction travels only in the agent's prose: the localized line
// must LEAD, but the specific reason must still reach the user below it —
// discarding it would swap the only precise record for a general sentence.
TEST_F(ErrorTextSerbian, NamedCodeKeepsTheAgentsSpecificsAsADetailLine)
{
    const QString prose = QStringLiteral("invalid signature parameters: appearance box outside the page");
    const QString text = librecelik::agent::errorText(ErrorCode::SigningEngineError, CallError::None, QString(), prose);

    const QStringList lines = text.split(QLatin1Char('\n'));
    ASSERT_GE(lines.size(), 2) << "rendered \"" << text.toStdString() << "\" — the engine detail was discarded";
    EXPECT_TRUE(hasCyrillic(lines.first())) << "the headline must be the localized copy";
    EXPECT_EQ(lines.last(), prose) << "the engine's own complaint must survive verbatim";

    // The detail rides only when it says something the headline does not: a
    // prose equal to the headline would be the same sentence twice.
    const QString headlineOnly =
        librecelik::agent::errorText(ErrorCode::SigningEngineError, CallError::None, QString(), lines.first());
    EXPECT_EQ(headlineOnly, lines.first());
}

// A cancelled operation reports NO error code, so the code axis declines and
// nothing but the key can answer for it. Until the key was named, that left the
// agent's own bare "Operation cancelled" — the one failure where an English line
// reached the user with nothing lost by translating it.
TEST_F(ErrorTextSerbian, CancellationRendersSerbianRatherThanTheAgentsBareEnglish)
{
    const QString prose = QStringLiteral("Operation cancelled");
    const QString text =
        librecelik::agent::errorText(ErrorCode::None, CallError::None, QStringLiteral("op.cancelled"), prose);

    EXPECT_NE(text, prose);
    EXPECT_TRUE(hasCyrillic(text)) << "rendered \"" << text.toStdString() << "\", which is not the Serbian copy";
    // Not the generic either: a cancellation is a specific thing to say.
    EXPECT_NE(text, librecelik::agent::errorText(ErrorCode::None, CallError::None, QString(), QString()));
}

// The same for the transport axis, which had the ordering right already — pinned
// here so both axes are proven under a loaded catalog rather than one of them
// being taken on trust.
TEST_F(ErrorTextSerbian, TransportClassRendersSerbianRatherThanRawBusText)
{
    const QString busText = QStringLiteral("org.freedesktop.DBus.Error.NoReply: did not receive a reply");
    const QString text = librecelik::agent::errorText(ErrorCode::None, CallError::Timeout, {}, busText);

    EXPECT_NE(text, busText);
    EXPECT_TRUE(hasCyrillic(text)) << "rendered \"" << text.toStdString() << "\", which is not the Serbian copy";
}

// And the deliberate exception, under the same catalog: when LC cannot name the
// failure, an English sentence about what actually went wrong is still better
// than a localized sentence about nothing. This is the trade the ordering makes,
// asserted so a later "translate everything" change cannot make it silently.
TEST_F(ErrorTextSerbian, UnnamedFailureStillShowsTheAgentsProseInASerbianSession)
{
    const QString prose = QStringLiteral("tsaUrl is only meaningful for the timestamped/long-term family");
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::InvalidArguments, {}, prose), prose);
    EXPECT_EQ(librecelik::agent::errorText(ErrorCode::None, CallError::None, QStringLiteral("future.key"), prose),
              prose);
}
