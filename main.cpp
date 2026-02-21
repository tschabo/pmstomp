
#include "commands.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

#include <termios.h>
#include <unistd.h>

int getch()
{
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main()
{
    auto firstApi = libremidi::available_apis().front();
    std::cout << libremidi::get_api_display_name(firstApi) << '\n';

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    libremidi::observer midi{
        {.track_hardware = true, .track_virtual = true}, libremidi::observer_configuration_for(firstApi)};

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    auto outPort = [&]
    {
        // Check outputs.
        auto ports = midi.get_output_ports();
        for (auto &port : ports)
        {
            if (port.device_name == "Pocket Master")
            {
                std::cout << "Found Pocket Master output port\n";
                return port;
            }
        }
        // print error
        std::cerr << "Error: Pocket Master not found\n";
        return libremidi::output_port{};
    }();

    libremidi::midi_out midiOut;
    midiOut.open_port(outPort);

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    std::unordered_map<CC_MODULE, CC_MODULE_VALUE> active_effects;
    for(const auto& module : ALL_MODULES)
    {
        active_effects[module] = CC_MODULE_VALUE::OFF;
        pmstomp::send_cc(midiOut, module, CC_MODULE_VALUE::OFF);
    }

    // reading the keystrokes from the user and sending them as MIDI messages
    std::cout << "Press keys to send MIDI messages (q to quit):\n";

    while (true)
    {
        const auto c = getch();
        std::cout << "You pressed: " << c << '\n';
        if (c == 'q')
            break;
        CC_MODULE control = static_cast<CC_MODULE>(0x00);

        if (c >= '1' && c <= '9')
        {
            control = static_cast<CC_MODULE>(c - '1' + 43);
            const auto current_value = active_effects[control];
            active_effects[control] = current_value == CC_MODULE_VALUE::OFF ? CC_MODULE_VALUE::ON : CC_MODULE_VALUE::OFF;
            pmstomp::send_cc(midiOut, control, active_effects[control]);
        }
    }
    return 0;
}
