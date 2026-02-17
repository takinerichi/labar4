#pragma once

#include <string>

using namespace System;
using namespace System::Text;

namespace AirportSystemWinForms {
    inline String^ Utf8ToManagedString(const std::string& utf8) {
        if (utf8.empty()) return String::Empty;
        int len = static_cast<int>(utf8.size());
        array<unsigned char>^ bytes = gcnew array<unsigned char>(len);
        for (int i = 0; i < len; i++) bytes[i] = (unsigned char)utf8[i];
        return Encoding::UTF8->GetString(bytes);
    }
}
