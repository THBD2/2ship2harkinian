#include "BenPort.h"
#include <ship/resource/ResourceManager.h>
#include "2s2h/resource/type/Scene.h"
#include <ship/utils/StringHelper.h>
#include "2s2h/resource/type/TextMM.h"
#include <message_data_static.h>

#include "Localization/Vietnamese/TextResources.h"
#include <cstdio>
#include <cstring>

namespace {
bool thbActive = false;
} // namespace

extern "C" int ThbVi_Enabled(void) {
    return thbActive ? 1 : 0;
}

extern "C" MessageTableEntry* sMessageTableNES;
extern "C" MessageTableEntry* sMessageTableCredits;

MessageTableEntry* OTRMessage_LoadTable(const char* filePath, bool isNES) {
    auto file = std::static_pointer_cast<SOH::TextMM>(
        Ship::Context::GetRawInstance()->GetResourceManager()->LoadResource(filePath));

    if (file == nullptr)
        return nullptr;

    const auto vi = isNES ? ThbVi::LoadDialogue() : ThbVi::Messages{};
    thbActive = !vi.empty();
    size_t translated = 0;

    // Allocate room for an additional message
    // OTRTODO: Should not be malloc'ing here. It's fine for now since we check elsewhere that the message table is
    // already null.
    MessageTableEntry* table = (MessageTableEntry*)malloc(sizeof(MessageTableEntry) * (file->messages.size() + 1));

    for (size_t i = 0; i < file->messages.size(); i++) {
        table[i].textId = file->messages[i].id;
        table[i].typePos = (file->messages[i].textboxType << 4) | file->messages[i].textboxYPos;
        const auto it = vi.find(table[i].textId);
        const std::string& body = it == vi.end() ? file->messages[i].msg : it->second;
        translated += it != vi.end();
        table[i].segment = (const char*)malloc(body.size() + 11);

        auto segment = (char*)table[i].segment;

        segment[0] = file->messages[i].textboxType;
        segment[1] = file->messages[i].textboxYPos;
        segment[2] = file->messages[i].icon;
        segment[3] = (file->messages[i].nextMessageID & 0xFF00) >> 8;
        segment[4] = (file->messages[i].nextMessageID & 0x00FF);
        segment[5] = (file->messages[i].firstItemCost & 0xFF00) >> 8;
        segment[6] = (file->messages[i].firstItemCost & 0x00FF);
        segment[7] = (file->messages[i].secondItemCost & 0xFF00) >> 8;
        segment[8] = (file->messages[i].secondItemCost & 0x00FF);
        segment[9] = 0xFF;
        segment[10] = 0xFF;

        memcpy((void*)(&table[i].segment[11]), body.data(), body.size());

        table[i].msgSize = body.size() + 11;

        // if (isNES && file->messages[i].id == 0xFFFC)
        //_message_0xFFFC_nes = (char*)file->messages[i].msg.c_str();
    }

    table[file->messages.size()] = {};
    table[file->messages.size()].textId = 0xFFFF;
    if (thbActive) {
        std::fprintf(stderr, "[THB] Dialogue %zu/%zu\n", translated, vi.size());
    }
    return table;
}

extern "C" void OTRMessage_Init() {
    sMessageTableNES = OTRMessage_LoadTable("text/message_data_static/message_data_static", true);

    auto file2 =
        std::static_pointer_cast<SOH::TextMM>(Ship::Context::GetRawInstance()->GetResourceManager()->LoadResource(
            "text/staff_message_data_static/staff_message_data_static"));
    // The credits table borrows pointers, so retain the strings for its lifetime.
    static ThbVi::Messages staff;
    staff = thbActive ? ThbVi::LoadCredits() : ThbVi::Messages{};
    size_t translated = 0;
    sMessageTableCredits = (MessageTableEntry*)malloc(sizeof(MessageTableEntry) * (file2->messages.size() + 1));

    for (size_t i = 0; i < file2->messages.size(); i++) {
        sMessageTableCredits[i].textId = file2->messages[i].id;
        sMessageTableCredits[i].typePos = (file2->messages[i].textboxType << 4) | file2->messages[i].textboxYPos;
        const auto it = staff.find(sMessageTableCredits[i].textId);
        const std::string& body = it == staff.end() ? file2->messages[i].msg : it->second;
        translated += it != staff.end();
        sMessageTableCredits[i].segment = body.c_str();
        sMessageTableCredits[i].msgSize = body.size();
    }
    sMessageTableCredits[file2->messages.size()] = {};
    sMessageTableCredits[file2->messages.size()].textId = 0xFFFF;
    if (thbActive) {
        std::fprintf(stderr, "[THB] Credits %zu/%zu\n", translated, staff.size());
    }
}
