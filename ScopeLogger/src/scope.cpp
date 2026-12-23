#include "src/scope.h"

#include <windows.h>

#include <stdexcept>
#include <vector>

#include "hantek/HTMarch.h"

Scope::Scope() {
    if (dsoOpenDevice(0) != 1) {
        throw std::runtime_error("Hantek 6022BE not found");
    }
    dsoGetCalLevel(0, cal_levels_, 32);
}

Capture Scope::ReadSamples(const ScopeSettings& settings) {
    constexpr short kAutoTrigger = 0;
    constexpr short kTriggerOnCh1 = 0;
    constexpr short kTriggerLevel = 128;
    constexpr short kRisingEdge = 0;
    constexpr short kTriggerPosition = 50;
    constexpr short kNoInterpolation = 0;

    const ULONG count = static_cast<ULONG>(settings.sample_count);

    Capture capture;
    capture.settings = settings;
    capture.samples.resize(count);

    std::vector<short> unused_ch2(count);
    ULONG trigger_point = 0;

    dsoSetVoltDIV(0, 0, settings.volt_div);
    dsoSetVoltDIV(0, 1, settings.volt_div);
    dsoSetTimeDIV(0, settings.time_div);

    const short result = dsoReadHardData(
        0, capture.samples.data(), unused_ch2.data(), count, cal_levels_,
        settings.volt_div, settings.volt_div, kAutoTrigger, kTriggerOnCh1,
        kTriggerLevel, kRisingEdge, settings.time_div, kTriggerPosition, count,
        &trigger_point, kNoInterpolation);

    if (result == -1) {
        throw std::runtime_error("Could not read from the scope");
    }
    return capture;
}