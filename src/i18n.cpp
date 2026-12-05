#include "i18n.hpp"

#include <Windows.h>

#include <string_view>

namespace i18n {
namespace {

struct Message {
    const char* english;
    const char* chinese;
    const char* portuguese;
    const wchar_t* english_wide;
    const wchar_t* chinese_wide;
    const wchar_t* portuguese_wide;
};

constexpr Message messages[] = {
#define MESSAGE(key, en, zh, pt) {en, zh, pt, L##en, L##zh, L##pt},
#include "translations.inc"
#undef MESSAGE
};

constexpr wchar_t settings_key[] = L"Software\\gta6master";
constexpr wchar_t language_value[] = L"Language";

} // namespace

const char* utf8(Language language, Text key) noexcept {
    const auto& message = messages[static_cast<unsigned>(key)];
    return language == Language::SimplifiedChinese ? message.chinese :
        language == Language::PortugueseBrazil ? message.portuguese : message.english;
}

const wchar_t* wide(Language language, Text key) noexcept {
    const auto& message = messages[static_cast<unsigned>(key)];
    return language == Language::SimplifiedChinese ? message.chinese_wide :
        language == Language::PortugueseBrazil ? message.portuguese_wide : message.english_wide;
}

Preference load_preference() noexcept {
    wchar_t value[16]{};
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, settings_key, language_value, RRF_RT_REG_SZ,
            nullptr, value, &size) == ERROR_SUCCESS) {
        const std::wstring_view tag(value);
        if (tag == L"en") return Preference::English;
        if (tag == L"zh-CN") return Preference::SimplifiedChinese;
        if (tag == L"pt-BR") return Preference::PortugueseBrazil;
    }
    return Preference::System;
}

bool save_preference(Preference preference) noexcept {
    std::wstring_view tag = L"system";
    if (preference == Preference::English) tag = L"en";
    if (preference == Preference::SimplifiedChinese) tag = L"zh-CN";
    if (preference == Preference::PortugueseBrazil) tag = L"pt-BR";
    const auto size = static_cast<DWORD>((tag.size() + 1) * sizeof(wchar_t));
    return RegSetKeyValueW(HKEY_CURRENT_USER, settings_key, language_value, REG_SZ,
        tag.data(), size) == ERROR_SUCCESS;
}

Language resolve(Preference preference) noexcept {
    if (preference == Preference::English) return Language::English;
    if (preference == Preference::SimplifiedChinese) return Language::SimplifiedChinese;
    if (preference == Preference::PortugueseBrazil) return Language::PortugueseBrazil;

    const LANGID system = GetUserDefaultUILanguage();
    if (PRIMARYLANGID(system) == LANG_PORTUGUESE) return Language::PortugueseBrazil;
    if (PRIMARYLANGID(system) == LANG_CHINESE &&
        (SUBLANGID(system) == SUBLANG_CHINESE_SIMPLIFIED ||
         SUBLANGID(system) == SUBLANG_CHINESE_SINGAPORE)) {
        return Language::SimplifiedChinese;
    }
    return Language::English;
}

} // namespace i18n
