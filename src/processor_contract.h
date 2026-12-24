#pragma once

#include <array>
#include <cstdint>

namespace ac8throttle {

struct InputProcessorBuild {
    std::uint32_t timestamp;
    std::uint32_t imageSize;
    std::uintptr_t processorRva;
};

inline constexpr InputProcessorBuild kVerifiedBuilds[]{
    {0x6ad2d0a7, 0x215a2000, 0x4d2c040},
    {0x6af3d2ba, 0x215f4000, 0x4d2e420}, // Steam build 26581806
    {0x6b0fa083, 0x217a4000, 0x4d29700}, // Steam build 27079173
    {0x6b25f8f8, 0x2047f000, 0x4d29700}, // Steam build 27524536
};

constexpr std::uintptr_t input_processor_rva(std::uint32_t timestamp, std::uint32_t imageSize) {
    for (const auto& build : kVerifiedBuilds) {
        if (build.timestamp == timestamp && build.imageSize == imageSize) return build.processorRva;
    }
    return 0;
}

inline constexpr std::uintptr_t kPostHookOffset = 0x10;
inline constexpr std::uintptr_t kRawPacketOffset = 0x2268;
inline constexpr std::uintptr_t kInputStateOffset = 0x22a0;
inline constexpr std::uintptr_t kSettingsOffset = 0x2c28;
inline constexpr std::array<unsigned char, 16> kInputProcessorPrefix{{
    0x48, 0x8b, 0xc4, 0x53, 0x57, 0x48, 0x81, 0xec,
    0xf8, 0x00, 0x00, 0x00, 0x0f, 0x29, 0x70, 0xd8,
}};
// All known native and KoreanAIR-AC8-ModPack trampolines converge here after the
// original 16-byte prologue. These four complete instructions do not use
// relative addressing and are replayed by processor_bridge.asm.
inline constexpr std::array<unsigned char, 15> kPostHookPrefix{{
    0x48, 0x8b, 0xfa,
    0x0f, 0x29, 0x78, 0xc8,
    0x48, 0x8b, 0xd9,
    0x44, 0x0f, 0x29, 0x40, 0xb8,
}};

inline constexpr bool player_contract(std::uintptr_t player,
                                      std::uintptr_t state,
                                      std::uintptr_t owner,
                                      std::uintptr_t settings) {
    return player >= 0x10000 &&
           state == player + kInputStateOffset &&
           owner == player + kRawPacketOffset &&
           settings == player + kSettingsOffset;
}

} // namespace ac8throttle
