#include <QtTest>
#include <QSignalSpy>

#include "device_controller.h"

class TestDeviceController : public QObject
{
    Q_OBJECT

private slots:
    void startsInStandby();
    void allowedEventEmitsStateChanged();
    void rejectedEventEmitsTransitionRejected();
    void faultInErrorEmitsNothing();
};

void TestDeviceController::startsInStandby()
{
    DeviceController controller;
    QCOMPARE(controller.stateName(), QStringLiteral("Standby"));
}

void TestDeviceController::allowedEventEmitsStateChanged()
{
    DeviceController controller;
    QSignalSpy changedSpy(&controller, &DeviceController::stateChanged);
    QSignalSpy rejectedSpy(&controller, &DeviceController::transitionRejected);

    controller.prepare();

    QCOMPARE(controller.stateName(), QStringLiteral("Ready"));
    QCOMPARE(changedSpy.count(), 1);
    QCOMPARE(rejectedSpy.count(), 0);
}

void TestDeviceController::rejectedEventEmitsTransitionRejected()
{
    DeviceController controller;
    QSignalSpy changedSpy(&controller, &DeviceController::stateChanged);
    QSignalSpy rejectedSpy(&controller, &DeviceController::transitionRejected);

    controller.start();

    QCOMPARE(controller.stateName(), QStringLiteral("Standby"));
    QCOMPARE(changedSpy.count(), 0);
    QCOMPARE(rejectedSpy.count(), 1);
    QCOMPARE(rejectedSpy.first().at(0).toString(), QStringLiteral("Start"));
}

void TestDeviceController::faultInErrorEmitsNothing()
{
    DeviceController controller;
    QSignalSpy changedSpy(&controller, &DeviceController::stateChanged);
    QSignalSpy rejectedSpy(&controller, &DeviceController::transitionRejected);

    controller.prepare();
    controller.start();
    controller.fault();

    QCOMPARE(controller.stateName(), QStringLiteral("Error"));
    QCOMPARE(changedSpy.count(), 3);
    QCOMPARE(rejectedSpy.count(), 0);

    controller.fault();

    QCOMPARE(controller.stateName(), QStringLiteral("Error"));
    QCOMPARE(changedSpy.count(), 3);
    QCOMPARE(rejectedSpy.count(), 0);
}

QTEST_GUILESS_MAIN(TestDeviceController)
#include "test_device_controller.moc"