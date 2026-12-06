#include <QtTest>
#include "core/device_state_machine.h"

namespace core {
// Nur für Qt Test: ADL findet diese Funktion bei QCOMPARE mit DeviceState.
// qstrdup legt eine Kopie mit new[] an, Qt Test gibt sie mit delete[] frei.
char* toString(DeviceState state)
{
    return qstrdup(stateName(state));
}
}

class TestDeviceStateMachine : public QObject
{
    Q_OBJECT

private slots:
    void startsInStandby();

    void nextState_data();
    void nextState();

    void handleAcceptedChangesState();
    void handleRejectedKeepsState();
};

void TestDeviceStateMachine::startsInStandby()
{
    core::DeviceStateMachine stateMachine;
    QCOMPARE(stateMachine.state(), core::DeviceState::Standby);
}

void TestDeviceStateMachine::nextState_data()
{
    // Kurze Namen, damit die Tabelle lesbar bleibt
    using S = core::DeviceState;
    using E = core::DeviceEvent;

    QTest::addColumn<S>("state");
    QTest::addColumn<E>("event");
    QTest::addColumn<bool>("allowed");
    QTest::addColumn<S>("expected");   // bei verbotenen Zeilen = Ausgangszustand, wird nicht geprüft

    // Zeile Standby
    QTest::newRow("Standby+Prepare")     << S::Standby << E::Prepare     << true  << S::Ready;
    QTest::newRow("Standby+Back")        << S::Standby << E::Back        << false << S::Standby;
    QTest::newRow("Standby+Start")       << S::Standby << E::Start       << false << S::Standby;
    QTest::newRow("Standby+Stop")        << S::Standby << E::Stop        << false << S::Standby;
    QTest::newRow("Standby+Fault")       << S::Standby << E::Fault       << true  << S::Error;
    QTest::newRow("Standby+Acknowledge") << S::Standby << E::Acknowledge << false << S::Standby;

    // Zeile Ready
    QTest::newRow("Ready+Prepare")       << S::Ready   << E::Prepare     << false << S::Ready;
    QTest::newRow("Ready+Back")          << S::Ready   << E::Back        << true  << S::Standby;
    QTest::newRow("Ready+Start")         << S::Ready   << E::Start       << true  << S::Active;
    QTest::newRow("Ready+Stop")          << S::Ready   << E::Stop        << false << S::Ready;
    QTest::newRow("Ready+Fault")         << S::Ready   << E::Fault       << true  << S::Error;
    QTest::newRow("Ready+Acknowledge")   << S::Ready   << E::Acknowledge << false << S::Ready;

    // Zeile Active
    QTest::newRow("Active+Prepare")      << S::Active  << E::Prepare     << false << S::Active;
    QTest::newRow("Active+Back")         << S::Active  << E::Back        << false << S::Active;
    QTest::newRow("Active+Start")        << S::Active  << E::Start       << false << S::Active;
    QTest::newRow("Active+Stop")         << S::Active  << E::Stop        << true  << S::Ready;
    QTest::newRow("Active+Fault")        << S::Active  << E::Fault       << true  << S::Error;
    QTest::newRow("Active+Acknowledge")  << S::Active  << E::Acknowledge << false << S::Active;

    // Zeile Error
    QTest::newRow("Error+Prepare")       << S::Error   << E::Prepare     << false << S::Error;
    QTest::newRow("Error+Back")          << S::Error   << E::Back        << false << S::Error;
    QTest::newRow("Error+Start")         << S::Error   << E::Start       << false << S::Error;
    QTest::newRow("Error+Stop")          << S::Error   << E::Stop        << false << S::Error;
    QTest::newRow("Error+Fault")         << S::Error   << E::Fault       << true  << S::Error;   // Entscheidung 29.11.: bleibt Error
    QTest::newRow("Error+Acknowledge")   << S::Error   << E::Acknowledge << true  << S::Standby;
}

void TestDeviceStateMachine::nextState()
{
    QFETCH(core::DeviceState, state);
    QFETCH(core::DeviceEvent, event);
    QFETCH(bool, allowed);
    QFETCH(core::DeviceState, expected);

    const std::optional<core::DeviceState> result = core::nextState(state, event);

    QCOMPARE(result.has_value(), allowed);
    if (allowed) {
        QCOMPARE(*result, expected);
    }
}

void TestDeviceStateMachine::handleAcceptedChangesState()
{
    core::DeviceStateMachine stateMachine;

    const core::TransitionResult result = stateMachine.handle(core::DeviceEvent::Prepare);

    QCOMPARE(result, core::TransitionResult::Accepted);
    QCOMPARE(stateMachine.state(), core::DeviceState::Ready);
}

void TestDeviceStateMachine::handleRejectedKeepsState()
{
    core::DeviceStateMachine stateMachine;

    const core::TransitionResult result = stateMachine.handle(core::DeviceEvent::Start);

    QCOMPARE(result, core::TransitionResult::Rejected);
    QCOMPARE(stateMachine.state(), core::DeviceState::Standby);
}

QTEST_APPLESS_MAIN(TestDeviceStateMachine)
#include "test_device_state_machine.moc"