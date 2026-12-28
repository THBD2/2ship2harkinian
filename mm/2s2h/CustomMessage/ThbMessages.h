#pragma once
#include <string>
#include <string_view>

extern "C" int ThbVi_Enabled(void);

namespace ThbMessages {
using namespace std::literals::string_view_literals;

// Only for THB 0x0C01. Accept the known quick-text page layout, otherwise
// leave the table untouched. Glyph indices can have the value BOX_BREAK.
inline bool trimOwl(std::string& msg) {
    size_t breaks[4]{};
    unsigned pages = 0;
    bool choice = false;
    if (msg.empty() || msg.back() != '\277') return false;
    for (size_t i = 0; i + 1 < msg.size(); ++i) {
        unsigned char c = msg[i];
        if (c == 0xBC) {
            if (++i >= msg.size() - 1 || (unsigned char)msg[i] >= 108) return false;
        } else if (c == 0x10) {
            if (pages == 4 || !i || msg[i - 1] != '\030') return false;
            breaks[pages++] = i;
        } else if (c == 0xC2) {
            if (pages != 4 || choice) return false;
            choice = true;
        } else if (c > 0xAF || (c > 8 && c < 32 && c != 0x11 && c != 0x17 && c != 0x18)) {
            return false;
        }
    }
    if (!choice || msg.compare(breaks[1] + 1, 2, "\001\027") != 0) return false;
    msg.erase(breaks[1] + 1, breaks[3] - breaks[1]);
    return true;
}

inline bool koume(std::string& msg, unsigned hits) {
    const auto pos = msg.find("\021\00110 ");
    if (pos == std::string::npos) return false;
    msg.replace(pos + 2, 2, std::to_string(hits));
    return true;
}

// Special days have no valid vanilla 48/60-hour countdown.
inline std::string dayTitle(unsigned day, bool night) {
    return std::string(night ? (day == 0 ? "\004\027\274k\236m ng\227y 0\030\277"sv : "\004\027\274k\236m ng\227y th\274, t\274*\030\277"sv) : (day == 0 ? "\004\027B\240nh minh ng\227y 0\030\277"sv : "\004\027B\240nh minh ng\227y th\274, t\274*\030\277"sv));
}

// Binary-safe exact matches. All translated strings are pre-wrapped and
// encoded with the THB charmap. Octal escapes are always three digits.
inline bool localize(std::string& msg) {
    struct Phrase { std::string_view source, vi; };
    static constexpr Phrase phrases[] = {
    { "Please, deliver this to Anju..."sv, "Nh\274\042 c\274\015u \2745\274*a c\230i n\227y cho Anju..."sv },
    { "You got a Blue Rupee!"sv, "B\274\002n nh\274\015n \2745\274*\274&c Rupee xanh lam!"sv },
    { "You got a Piece of Heart!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\000nh tim!"sv },
    { "You got Adult's Wallet!"sv, "B\274\002n nh\274\015n \2745\274*\274&c V\241 ng\274*\274\042i l\274#n!"sv },
    { "You got Giant's Wallet!"sv, "B\274\002n nh\274\015n \2745\274*\274&c V\241 kh\274\036ng l\274\034!"sv },
    { "You learned the Elegy of Emptiness!"sv, "B\274\002n \2745\274\001 h\274\033c\021Kh\252c bi ca H\274* V\247!"sv },
    { "You learned the Lullaby Intro!"sv, "B\274\002n \2745\274\001 h\274\033c \2745o\274\002n m\274$ \2745\274\011u\021c\274'a kh\252c ru!"sv },
    { "You learned the New Wave Bossa Nova!"sv, "B\274\002n \2745\274\001 h\274\033c\021Bossa Nova S\246ng M\274#i!"sv },
    { "You learned the Oath to Order!"sv, "B\274\002n \2745\274\001 h\274\033c L\274\042i th\274\021 Tr\274\015t T\274/!"sv },
    { "You learned the Sonata of Awakening!"sv, "B\274\002n \2745\274\001 h\274\033c\021Kh\252c Sonata Th\274,c T\274\026nh!"sv },
    { "You learned the Song of Soaring!"sv, "B\274\002n \2745\274\001 h\274\033c B\227i ca tung c\230nh!"sv },
    { "You learned the Song of Storms!"sv, "B\274\002n \2745\274\001 h\274\033c B\227i ca b\274\001o t\274\035!"sv },
    { "You learned the complete Goron Lullaby!"sv, "B\274\002n \2745\274\001 h\274\033c tr\274\033n v\274\020n\021Kh\252c ru Goron!"sv },
    { "You received Double Defense!"sv, "S\274,c ph\245ng th\274' c\274'a b\274\002n\021\2745\274\001 t\274\003ng g\274\012p \2745\247i!"sv },
    { "You received Double Magic!"sv, "Thanh ma l\274/c c\274'a b\274\002n\021\2745\274\001 d\227i g\274\012p \2745\247i!"sv },
    { "You received Epona's Song!"sv, "B\274\002n \2745\274\001 h\274\033c B\227i ca Epona!"sv },
    { "You received a Piece of Heart!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\000nh tim!"sv },
    { "You received the Deku Mask!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\010t n\274\002 Deku!"sv },
    { "You received the Gibdo Mask!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\010t n\274\002 Gibdo!"sv },
    { "You received the Goron Mask!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\010t n\274\002 Goron!"sv },
    { "You received the Great Fairy Sword!"sv, "B\274\002n nh\274\015n \2745\274*\274&c Ki\274\022m \274k\274\002i Ti\236n!"sv },
    { "You received the Great Fairy's Mask!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\010t n\274\002 \274k\274\002i Ti\236n!"sv },
    { "You received the Great Spin Attack!"sv, "B\274\002n \2745\274\001 h\274\033c tuy\274\025t chi\236u\021Ch\235m xo\230y!"sv },
    { "You received the Pendant of Memories!"sv, "B\274\002n nh\274\015n \2745\274*\274&c\021M\274\010t d\231y chuy\274\021n K\2742 ni\274\025m!"sv },
    { "You received the Power of Magic!"sv, "B\274\002n \2745\274\001 c\246 s\274,c m\274\002nh ph\235p thu\274\015t!"sv },
    { "You received the Song of Healing!"sv, "B\274\002n \2745\274\001 h\274\033c B\227i ca ch\274.a l\227nh!"sv },
    { "You received the Song of Time!"sv, "B\274\002n \2745\274\001 h\274\033c Kh\252c Ca Th\274\042i Gian!"sv },
    { "You received the Zora Mask!"sv, "B\274\002n nh\274\015n \2745\274*\274&c M\274\010t n\274\002 Zora!"sv },
    { "My older brother will show you\021the way, so follow him and\021don't get separated!"sv, "Anh t\274# s\274\017 d\274\014n \2745\274*\274\042ng.\021C\274, b\274!i theo anh \274\012y,\021\2745\274+ng \2745\274\023 b\274\030 b\274\031 l\274\002i nh\235!"sv },
    { "The time limit is %r1:50%w, let's race."sv, "Gi\274#i h\274\002n l\227 \0011 ph\252t 50 gi\231y\000.\021\274kua th\247i!"sv },
    { "Take one on the house, don't tell your parents."sv, "Cho ch\230u m\274 t th\251ng mi\274\024n ph\241.\021\274k\274+ng k\274\023 v\274#i b\274\035 m\274\020 \2745\274\012y!"sv },
    { "\036:\273%rPowder Kegs%w are extremely\012dangerous. You are limited to carrying\012%rthree%w at any given time.\012\022If an %rarrow%w hits one, it will %rexplode%w\012on the spot, so use caution."sv, "\036:\273\001Th\251ng thu\274\035c s\252ng\000 r\274\012t nguy hi\274\023m.\021Ch\274\026 \2745\274*\274&c mang t\274\035i \2745a \001ba th\251ng\000\021m\274\037i l\274\011n.\021\022Tr\252ng \001m\274(i t\236n\000 l\227 th\251ng s\274\017 \001n\274\036\000\021ngay, n\236n c\274\013n th\274\015n \2745\274\012y!"sv },
    { "You are only allowed to take %rthree\012Powder Kegs%w with you. After they've\012been used, come back and get more."sv, "C\274\015u ch\274\026 \2745\274*\274&c mang theo\021\001ba Th\251ng thu\274\035c s\252ng\000.\021D\251ng h\274\022t th\240 quay l\274\002i l\274\012y th\236m."sv },
    { "\0368\374Hold on, you already got %rthree%w!\012\022%rPowder Kegs%w are hazardous\012explosives, so you may carry only\012%rthree%w at a time!"sv, "\0368\374Khoan, c\274\015u \2745\274\001 c\246 \001ba th\251ng\000 r\274\034i!\021\022\001Th\251ng thu\274\035c s\252ng\000 r\274\012t d\274\024 n\274\036.\021M\274\037i l\274\011n ch\274\026 \2745\274*\274&c mang t\274\035i \2745a\021\001ba th\251ng\000 th\247i!"sv },
    { "Keep this %rpicture of the Swamp%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p \2745\274\011m l\274\011y\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of a Monkey%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p con kh\274\026\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of a Big Octo%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p Big Octo\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of Lulu%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p Lulu\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of a Scarecrow%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p b\251 nh\240n\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of Tingle%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p Tingle\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of a Pirate%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p h\274\000i t\274\010c\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "Keep this %rpicture of the Deku King%w?%g\012\302Yes\012No"sv, "Gi\274. \001\274\000nh ch\274)p Vua Deku\000 n\227y?\002\021\302C\246\021Kh\247ng"sv },
    { "%rSeahorse: 100 Rupees\012%wA rare refill!\032"sv, "\001C\230 ng\274/a: 100 Rupee\021\000H\227ng hi\274\022m \2745\274\012y!\032"sv },
    { "%rSeahorse: 100 Rupees\012%g\302I'll buy it\012No thanks"sv, "\001C\230 ng\274/a: 100 Rupee\021\002\302Mua\021Th\247i"sv },
    { "%rGold Dust: 200 Rupees\012%wA rare refill!\032"sv, "\001B\274)i v\227ng: 200 Rupee\021\000H\227ng hi\274\022m \2745\274\012y!\032"sv },
    { "%rGold Dust: 200 Rupees\012%g\302I'll buy it\012No thanks"sv, "\001B\274)i v\227ng: 200 Rupee\021\002\302Mua\021Th\247i"sv },
    { "%rChateau Romani: 200 Rupees\012%wA rare refill!\032"sv, "\001Chateau Romani: 200 Rupee\021\000H\227ng hi\274\022m \2745\274\012y!\032"sv },
    { "%rChateau Romani: 200 Rupees\012%g\302I'll buy it\012No thanks"sv, "\001Chateau Romani: 200 Rupee\021\002\302Mua\021Th\247i"sv },
    { "\027How many %rArrows%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001m\274(i t\236n\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rBombs%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001qu\274\000 bom\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rBombchus%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001Bombchu\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rDeku Sticks%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001g\274\015y Deku\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rDeku Nuts%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001h\274\002t Deku\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rMagic Beans%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001h\274\002t \2745\274\015u th\274\011n\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rPowder Kegs%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001th\251ng thu\274\035c s\252ng\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %rSeahorse%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001con c\230 ng\274/a\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    { "\027How many %ritems%w? \021\314\021Set the amount with \273 and\021press \260 to decide.\277"sv, "\027B\230n bao nhi\236u \001m\246n\000?\021\314\021D\251ng \273 \2745\274\023 ch\274\033n s\274\035 l\274*\274&ng.\021Nh\274\012n \260 \2745\274\023 x\230c nh\274\015n."sv },
    };
    constexpr auto fade = "\034\002\020"sv;
    std::string_view body(msg);
    const bool timed = body.size() >= fade.size() && body.substr(body.size() - fade.size()) == fade;
    if (timed) body.remove_suffix(fade.size());
    for (const auto& phrase : phrases) {
        if (body == phrase.source) {
            msg.assign(phrase.vi);
            if (timed) msg.append(fade);
            msg.push_back('\277');
            return true;
        }
    }
    // The Couple's Mask cutscene reuses the encoded text, including END,
    // then optionally appends FADE. Never reformat already encoded accents.
    if (!body.empty() && body.front() == '\027' && body.back() == '\277' &&
        body.find('\274') != std::string_view::npos && body.find('\277') == body.size() - 1) {
        if (timed) {
            msg.resize(body.size() - 1);
            msg.append(fade);
            msg.push_back('\277');
        }
        return true;
    }
    return false;
}
} // namespace ThbMessages
