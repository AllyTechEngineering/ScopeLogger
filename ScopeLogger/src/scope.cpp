#include "src/scope.h"

#include <windows.h>

#include <vector>

#include "hantek/HTMarch.h"
#include "src/scope_error.h"

namespace {

    constexpr WORD kDeviceIndex = 0;       // the first scope
    constexpr ULONG kSampleCount = 10240;  // about 10 ms at 1 MSa/s

    // Auto trigger, because a steady DC signal never triggers.
    constexpr short kAutoTrigger = 0;
    constexpr short kTriggerOnChannel1 = 0;
    constexpr short kTriggerLevel = 128;
    constexpr short kRisingEdge = 0;
    constexpr short kTriggerPosition = 50;
    constexpr short kNoInterpolation = 0;

}  // namespace

Scope::Scope(const Channel& channel_1, const Channel& channel_2)
    : channel_1_(channel_1), channel_2_(channel_2) {
    if (dsoOpenDevice(kDeviceIndex) != 1) {
        throw ScopeError("Hantek 6022BE not found");
    }
    dsoGetCalLevel(kDeviceIndex, cal_levels_.data(),
        static_cast<short>(cal_levels_.size()));
}

const Channel& Scope::channel_1() const { return channel_1_; }

const Channel& Scope::channel_2() const { return channel_2_; }

Capture Scope::TakeSamples() {
    Capture capture{ std::vector<short>(kSampleCount),
                    std::vector<short>(kSampleCount) };
    ULONG trigger_point = 0;

    dsoSetVoltDIV(kDeviceIndex, 0, channel_1_.volt_div());
    dsoSetVoltDIV(kDeviceIndex, 1, channel_2_.volt_div());
    dsoSetTimeDIV(kDeviceIndex, time_div_);

    const short result = dsoReadHardData(
        kDeviceIndex, capture.channel_1.data(), capture.channel_2.data(),
        kSampleCount, cal_levels_.data(), channel_1_.volt_div(),
        channel_2_.volt_div(), kAutoTrigger, kTriggerOnChannel1, kTriggerLevel,
        kRisingEdge, time_div_, kTriggerPosition, kSampleCount, &trigger_point,
        kNoInterpolation);

    if (result == -1) {
        throw ScopeError("Could not read from the scope");
    }
    return capture;
}