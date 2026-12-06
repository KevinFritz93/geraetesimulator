#include <iostream>

#include "core/device_state_machine.h"
#include "core/version.h"

// Schickt ein Ereignis an den Automaten und gibt Ergebnis und neuen Zustand aus.
// machine per Referenz (&), sonst würde nur eine Kopie geschaltet.
void send(core::DeviceStateMachine& machine, core::DeviceEvent event, const char* name)
{
    const core::TransitionResult result = machine.handle(event);

    std::cout << name << " -> "
              << (result == core::TransitionResult::Accepted ? "Accepted" : "Rejected")
              << ", Zustand: " << core::stateName(machine.state()) << '\n';
}

int main()
{
    std::cout << "Geraetesimulator core v" << core::version() << '\n';

    core::DeviceStateMachine machine;
    std::cout << "Startzustand: " << core::stateName(machine.state()) << "\n\n";

    send(machine, core::DeviceEvent::Start,       "Start");
    send(machine, core::DeviceEvent::Prepare,     "Prepare");
    send(machine, core::DeviceEvent::Start,       "Start");
    send(machine, core::DeviceEvent::Prepare,     "Prepare");
    send(machine, core::DeviceEvent::Stop,        "Stop");
    send(machine, core::DeviceEvent::Fault,       "Fault");
    send(machine, core::DeviceEvent::Start,       "Start");
    send(machine, core::DeviceEvent::Acknowledge, "Acknowledge");

    return 0;
}