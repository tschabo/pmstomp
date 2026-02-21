#pragma once

#include <utility>
#include <thread>
#include <libremidi/libremidi.hpp>
#include "definitions.hpp"
namespace 
{
    void send_midi(libremidi::midi_out &midiOut, uint8_t command, uint8_t id, uint8_t value)
    {
        midiOut.send_message({command, id, value});
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}
namespace pmstomp
{
    void send_cc(libremidi::midi_out &midiOut, CC_MODULE module, CC_MODULE_VALUE value)
    {
        send_midi(midiOut, CC, std::to_underlying(module), std::to_underlying(value));
    }
}