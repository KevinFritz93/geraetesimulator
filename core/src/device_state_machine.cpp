#include "core/device_state_machine.h"

namespace core {

std::optional<DeviceState> nextState(DeviceState state, DeviceEvent event)
{
    switch (state) {
    case DeviceState::Standby:
        switch (event) {
        case DeviceEvent::Prepare:     return DeviceState::Ready;
        case DeviceEvent::Back:        return std::nullopt;
        case DeviceEvent::Start:       return std::nullopt;
        case DeviceEvent::Stop:        return std::nullopt;
        case DeviceEvent::Fault:       return DeviceState::Error;
        case DeviceEvent::Acknowledge: return std::nullopt;
        }
        break;

    case DeviceState::Ready:
        switch (event) {
        case DeviceEvent::Prepare:     return std::nullopt;
        case DeviceEvent::Back:        return DeviceState::Standby;
        case DeviceEvent::Start:       return DeviceState::Active;
        case DeviceEvent::Stop:        return std::nullopt;
        case DeviceEvent::Fault:       return DeviceState::Error;
        case DeviceEvent::Acknowledge: return std::nullopt;
        }
        break;

    case DeviceState::Active:
        switch (event) {
        case DeviceEvent::Prepare:     return std::nullopt;
        case DeviceEvent::Back:        return std::nullopt;
        case DeviceEvent::Start:       return std::nullopt;
        case DeviceEvent::Stop:        return DeviceState::Ready;
        case DeviceEvent::Fault:       return DeviceState::Error;
        case DeviceEvent::Acknowledge: return std::nullopt;
        }
        break;

    case DeviceState::Error:
        switch (event) {
        case DeviceEvent::Prepare:     return std::nullopt;
        case DeviceEvent::Back:        return std::nullopt;
        case DeviceEvent::Start:       return std::nullopt;
        case DeviceEvent::Stop:        return std::nullopt;
        case DeviceEvent::Fault:       return DeviceState::Error;   // Fehler hat Vorrang, bleibt Error
        case DeviceEvent::Acknowledge: return DeviceState::Standby; // nach Fehler kompletter Hochlauf
        }
        break;
    }

    // Nur erreichbar, wenn per Cast ein ungültiger Wert ankommt
    return std::nullopt;
}

const char* stateName(DeviceState state)
{
    switch (state) {
    case DeviceState::Standby: return "Standby";
    case DeviceState::Ready:   return "Ready";
    case DeviceState::Active:  return "Active";
    case DeviceState::Error:   return "Error";
    }
    return "?";
}
TransitionResult DeviceStateMachine::handle(DeviceEvent event)
{
    const std::optional<DeviceState> next = nextState(state_, event);

    if (!next) {
        return TransitionResult::Rejected;   // verboten: state_ bleibt unverändert
    }

    state_ = *next;                          // erlaubt: neuen Zustand übernehmen
    return TransitionResult::Accepted;
}
} // namespace core