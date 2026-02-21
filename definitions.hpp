#pragma once

#include <stdint.h>

constexpr uint8_t CC = 0xB0; // Control Change status byte for channel 1

enum class CC_MODULE : uint8_t
{
    NR = 43,
    FX1,
    DRV,
    AMP,
    IR,
    EQ,
    FX2,
    DLY,
    RVB,
};

constexpr std::initializer_list<CC_MODULE> ALL_MODULES = {
    CC_MODULE::NR,
    CC_MODULE::FX1,
    CC_MODULE::DRV,
    CC_MODULE::AMP,
    CC_MODULE::IR,
    CC_MODULE::EQ,
    CC_MODULE::FX2,
    CC_MODULE::DLY,
    CC_MODULE::RVB
};

enum class CC_MODULE_VALUE : uint8_t
{
    ON = 127,
    OFF = 0,
};