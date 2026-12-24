#pragma once
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace openmfc::detail {

// A number as dialogs show it: like "%.*g", but a half is always rounded up in size.
// _gcvt_s rounds that way too, but its result depends on the runtime library: "1.e-004"
// for 0.0001 on Windows.
inline std::string RealText(double value, int digits) {
    char text[64]{};
    if (!std::isfinite(value)) {
        std::snprintf(text, sizeof(text), "%g", value);
        return text;
    }
    if (digits < 1) digits = 1;
    if (digits > 17) digits = 17;
    int point = 1, negative = 0;            // the position of the decimal point in the digits
    if (value != 0) ::_ecvt_s(text, value, digits, &point, &negative);
    std::string number(text);
    number.erase(number.find_last_not_of('0') + 1);
    if (number.empty()) number = "0";

    const int exponent = point - 1;
    if (exponent < -4 || exponent >= digits) {
        if (number.size() > 1) number.insert(1, ".");
        char suffix[16];
        std::snprintf(suffix, sizeof(suffix), "e%+03d", exponent);
        number += suffix;
    } else if (point <= 0) {
        number.insert(0, "0." + std::string(-point, '0'));
    } else if (number.size() > static_cast<size_t>(point)) {
        number.insert(point, ".");
    } else {
        number.append(point - number.size(), '0');
    }
    return std::signbit(value) ? "-" + number : number;
}

}
