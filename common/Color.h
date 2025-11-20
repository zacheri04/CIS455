// ReSharper disable CppClangTidyCppcoreguidelinesAvoidConstOrRefDataMembers
// ReSharper disable CppParameterMayBeConst
#pragma once

#include <cstdint>

// Found the list of 48 named colors at:
//   https://simple.wikipedia.org/wiki/Template:Web_colors

class Color final
{
public:
    static Color pink;
    static Color crimson;
    static Color red;
    static Color maroon;
    static Color brown;
    static Color misty_rose;
    static Color salmon;
    static Color coral;
    static Color orange_red;
    static Color chocolate;
    static Color orange;
    static Color gold;
    static Color ivory;
    static Color yellow;
    static Color olive;
    static Color yellow_green;
    static Color lawn_green;
    static Color chartreuse;
    static Color lime;
    static Color green;
    static Color spring_green;
    static Color aquamarine;
    static Color turquoise;
    static Color azure;
    static Color cyan;
    static Color teal;
    static Color lavender;
    static Color blue;
    static Color navy;
    static Color blue_violet;
    static Color indigo;
    static Color dark_violet;
    static Color plum;
    static Color magenta;
    static Color purple;
    static Color red_violet;
    static Color tan;
    static Color beige;
    static Color slate_gray;
    static Color dark_slate_gray;
    static Color white;
    static Color white_smoke;
    static Color light_gray;
    static Color silver;
    static Color dark_gray;
    static Color gray;
    static Color dim_gray;
    static Color black;

    const uint8_t r;
    const uint8_t g;
    const uint8_t b;

    static Color custom(int r, int g, int b)
    {
        uint8_t r_uint8 = r < 0 ? 0 : r > 255 ? 255
                                              : static_cast<uint8_t>(r);
        uint8_t g_uint8 = g < 0 ? 0 : g > 255 ? 255
                                              : static_cast<uint8_t>(g);
        uint8_t b_uint8 = b < 0 ? 0 : b > 255 ? 255
                                              : static_cast<uint8_t>(b);
        return {r_uint8, g_uint8, b_uint8};
    }

    friend Color operator*(const Color &color, float intensity)
    {
        const auto rr = sci(scf(color.r) * intensity);
        const auto gg = sci(scf(color.g) * intensity);
        const auto bb = sci(scf(color.b) * intensity);

        return custom(rr, gg, bb);
    }

    friend Color operator+(const Color &color1, const Color &color2)
    {
        return custom(color1.r + color2.r, color1.g + color2.g, color1.b + color2.b);
    }

private:
    Color(uint8_t r, uint8_t g, uint8_t b)
        : r(r), g(g), b(b)
    {
    }
};

Color Color::pink = Color(255, 192, 203);
Color Color::crimson = Color(220, 20, 60);
Color Color::red = Color(255, 0, 0);
Color Color::maroon = Color(128, 0, 0);
Color Color::brown = Color(165, 42, 42);
Color Color::misty_rose = Color(255, 228, 225);
Color Color::salmon = Color(250, 128, 114);
Color Color::coral = Color(255, 127, 80);
Color Color::orange_red = Color(255, 69, 0);
Color Color::chocolate = Color(210, 105, 30);
Color Color::orange = Color(255, 165, 0);
Color Color::gold = Color(255, 215, 0);
Color Color::ivory = Color(255, 255, 240);
Color Color::yellow = Color(255, 255, 0);
Color Color::olive = Color(128, 128, 0);
Color Color::yellow_green = Color(154, 205, 50);
Color Color::lawn_green = Color(124, 252, 0);
Color Color::chartreuse = Color(127, 255, 0);
Color Color::lime = Color(0, 255, 0);
Color Color::green = Color(0, 128, 0);
Color Color::spring_green = Color(0, 255, 127);
Color Color::aquamarine = Color(127, 255, 212);
Color Color::turquoise = Color(64, 224, 208);
Color Color::azure = Color(240, 255, 255);
Color Color::cyan = Color(0, 255, 255);
Color Color::teal = Color(0, 128, 128);
Color Color::lavender = Color(230, 230, 250);
Color Color::blue = Color(0, 0, 255);
Color Color::navy = Color(0, 0, 128);
Color Color::blue_violet = Color(138, 43, 226);
Color Color::indigo = Color(75, 0, 130);
Color Color::dark_violet = Color(148, 0, 211);
Color Color::plum = Color(221, 160, 221);
Color Color::magenta = Color(255, 0, 255);
Color Color::purple = Color(128, 0, 128);
Color Color::red_violet = Color(199, 21, 133);
Color Color::tan = Color(210, 180, 140);
Color Color::beige = Color(245, 245, 220);
Color Color::slate_gray = Color(112, 128, 144);
Color Color::dark_slate_gray = Color(47, 79, 79);
Color Color::white = Color(255, 255, 255);
Color Color::white_smoke = Color(245, 245, 245);
Color Color::light_gray = Color(211, 211, 211);
Color Color::silver = Color(192, 192, 192);
Color Color::dark_gray = Color(169, 169, 169);
Color Color::gray = Color(128, 128, 128);
Color Color::dim_gray = Color(105, 105, 105);
Color Color::black = Color(0, 0, 0);
