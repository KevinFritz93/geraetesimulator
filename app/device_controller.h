#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

#include "core/device_state_machine.h"

class DeviceController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString stateName READ stateName NOTIFY stateChanged)

public:
    explicit DeviceController(QObject* parent = nullptr);

    QString stateName() const;

    Q_INVOKABLE void prepare();
    Q_INVOKABLE void back();
    Q_INVOKABLE void start();
    Q_INVOKABLE void stop();
    Q_INVOKABLE void fault();
    Q_INVOKABLE void acknowledge();

signals:
    void stateChanged();
    void transitionRejected(const QString& eventName);

private:
    void handleEvent(core::DeviceEvent event, const QString& eventName);

    core::DeviceStateMachine m_machine;
};