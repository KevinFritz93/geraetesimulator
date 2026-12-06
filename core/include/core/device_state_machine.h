#pragma once

#include <optional>

namespace core {

// Die 4 Zustände des Geräts (Zeilen der Tabelle)
enum class DeviceState {
    Standby,
    Ready,
    Active,
    Error
};

// Die 6 Ereignisse (Spalten der Tabelle)
enum class DeviceEvent {
    Prepare,
    Back,
    Start,
    Stop,
    Fault,
    Acknowledge
};

// Rückmeldung von handle()
enum class TransitionResult {
    Accepted,
    Rejected
};

// Die Übergangstabelle: Zielzustand oder leer (= verboten). Ändert nichts.
std::optional<DeviceState> nextState(DeviceState state, DeviceEvent event);

// Zustand als Text, z.B. für die Ausgabe in core_demo
const char* stateName(DeviceState state);

// Das Gerät mit Gedächtnis: merkt sich den Zustand und schaltet nur erlaubte Übergänge
class DeviceStateMachine {
public:
    DeviceState state() const { return state_; }

    TransitionResult handle(DeviceEvent event);

private:
    DeviceState state_ = DeviceState::Standby;
};

} // namespace core