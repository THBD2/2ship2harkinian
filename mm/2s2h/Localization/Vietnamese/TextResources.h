#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <unordered_map>

#include <ship/Context.h>
#include <ship/resource/ResourceManager.h>
#include <ship/resource/archive/Archive.h>
#include "2s2h/resource/type/TextMM.h"

namespace ThbVi {
using Messages = std::unordered_map<std::uint16_t, std::string>;

namespace Detail {
constexpr int GlyphCount = 108;
constexpr std::size_t MessageCapacity = 1280;
constexpr std::size_t DialogueHeaderBytes = 11;

struct TextBank {
    const char* key;
    std::size_t maxBytes;
    unsigned char terminator;
};

// One invalid entry rejects the entire bank. The caller can still use vanilla text.
// Embedded NUL bytes are valid, for example in the escape sequence BC 00.
inline Messages ReadBank(const TextBank& bank) {
    auto manager = Ship::Context::GetRawInstance()->GetResourceManager();
    if (!manager->GetArchiveManager()->HasFile(bank.key)) {
        return {};
    }
    auto text = std::static_pointer_cast<SOH::TextMM>(manager->LoadResource(bank.key));
    if (!text) {
        return {};
    }

    Messages rows;
    for (const auto& entry : text->messages) {
        const auto& msg = entry.msg;
        if (msg.empty() || entry.id >= 0xFFFC || msg.size() > bank.maxBytes ||
            static_cast<unsigned char>(msg.back()) != bank.terminator ||
            !rows.emplace(entry.id, msg).second) {
            std::fprintf(stderr, "[THB] Rejected %s at %04X\n", bank.key, static_cast<unsigned>(entry.id));
            return {};
        }
    }
    return rows;
}

inline bool HasFont() {
    auto archive = Ship::Context::GetRawInstance()->GetResourceManager()->GetArchiveManager();
    char key[32];
    for (int i = 0; i < GlyphCount; ++i) {
        std::snprintf(key, sizeof(key), "thb/vi/v1/font/%03d", i);
        if (!archive->HasFile(key)) {
            return false;
        }
    }
    return true;
}
} // namespace Detail

inline Messages LoadDialogue() {
    if (!Detail::HasFont()) {
        return {};
    }
    return Detail::ReadBank({"thb/vi/v1/nes", Detail::MessageCapacity - Detail::DialogueHeaderBytes, 0xBF});
}

inline Messages LoadCredits() {
    return Detail::ReadBank({"thb/vi/v1/staff", Detail::MessageCapacity, 0x02});
}
} // namespace ThbVi
