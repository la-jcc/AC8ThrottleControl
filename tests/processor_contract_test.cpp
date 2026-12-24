#include "processor_contract.h"

#include <cassert>
#include <iostream>

int main() {
    using namespace ac8throttle;
    static_assert(input_processor_rva(0x6ad2d0a7, 0x215a2000) + kPostHookOffset == 0x4d2c050);
    static_assert(input_processor_rva(0x6af3d2ba, 0x215f4000) + kPostHookOffset == 0x4d2e430);
    static_assert(input_processor_rva(0x6b0fa083, 0x217a4000) + kPostHookOffset == 0x4d29710);
    static_assert(input_processor_rva(0x6b25f8f8, 0x2047f000) + kPostHookOffset == 0x4d29710);
    static_assert(input_processor_rva(0x6b25f8f8, 0x217a4000) == 0);
    static_assert(input_processor_rva(0x6b0fa083, 0x215f4000) == 0);
    static_assert(input_processor_rva(0x6ad2d0a7, 0x215f4000) == 0);
    static_assert(input_processor_rva(0x6af3d2ba, 0x215a2000) == 0);
    static_assert(input_processor_rva(0, 0) == 0);
    constexpr std::uintptr_t player = 0x10000000;
    assert(player_contract(player, player + kInputStateOffset,
                           player + kRawPacketOffset, player + kSettingsOffset));
    assert(!player_contract(0, kInputStateOffset, kRawPacketOffset, kSettingsOffset));
    assert(!player_contract(player, player + kInputStateOffset + 8,
                            player + kRawPacketOffset, player + kSettingsOffset));
    assert(!player_contract(player, player + kInputStateOffset,
                            player + kRawPacketOffset + 8, player + kSettingsOffset));
    assert(kInputProcessorPrefix.size() == 16);
    static_assert(kPostHookOffset == kInputProcessorPrefix.size());
    static_assert(kPostHookPrefix.size() == 15);
    assert(kPostHookPrefix.front() == 0x48 && kPostHookPrefix.back() == 0xb8);
    std::cout << "PASS AC8ThrottleControl player input contract\n";
    return 0;
}
