#include "device_controller.h"

DeviceController::DeviceController(QObject* parent)
    : QObject(parent)
{
}

QString DeviceController::stateName() const
{
    return QString::fromLatin1(core::stateName(m_machine.state()));
}

void DeviceController::handleEvent(core::DeviceEvent event, const QString& eventName)
{
    const core::DeviceState before = m_machine.state();
    const core::TransitionResult result = m_machine.handle(event);

    if (result == core::TransitionResult::Rejected) {
        emit transitionRejected(eventName);
        return;
    }

    if (m_machine.state() != before) {
        emit stateChanged();
    }
}

void DeviceController::prepare()
{
    handleEvent(core::DeviceEvent::Prepare, QStringLiteral("Prepare"));
}

void DeviceController::back()
{
    handleEvent(core::DeviceEvent::Back, QStringLiteral("Back"));    
}
void DeviceController::start()
{
    handleEvent(core::DeviceEvent::Start, QStringLiteral("Start"));   
}
void DeviceController::stop()
{
    handleEvent(core::DeviceEvent::Stop, QStringLiteral("Stop"));    
}
void DeviceController::fault()
{
    handleEvent(core::DeviceEvent::Fault, QStringLiteral("Fault"));    
}
void DeviceController::acknowledge()
{
    handleEvent(core::DeviceEvent::Acknowledge, QStringLiteral("Acknowledge"));    
}
// back(), start(), stop(), fault(), acknowledge(): gleiches Muster