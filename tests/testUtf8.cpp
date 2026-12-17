// Copyright (C) 2005 - 2026 Settlers Freaks (sf-team at siedler25.org)
//
// SPDX-License-Identifier: GPL-2.0-or-later

#include "s25util/utf8.h"
#include <boost/test/unit_test.hpp>

BOOST_AUTO_TEST_SUITE(Utf8)

BOOST_AUTO_TEST_CASE(ConvertAnsi)
{
    const std::string ansi = "Gro\xDF"
                             "e See \x80";
    const std::string utf8 = u8"Gro\u00DFe See \u20AC";
    BOOST_TEST(s25util::ansiToUTF8(ansi) == utf8);
    BOOST_TEST(s25util::utf8ToAnsi(utf8) == ansi);
    BOOST_TEST(s25util::utf8ToAnsi("").empty());
}

BOOST_AUTO_TEST_CASE(ConvertAllAnsiCharacters)
{
    for(int i = 1; i < 256; i++)
    {
        const std::string ansi(1, static_cast<char>(i));
        BOOST_TEST_CONTEXT("Character " << i)
        BOOST_TEST(s25util::utf8ToAnsi(s25util::ansiToUTF8(ansi)) == ansi);
    }
}

BOOST_AUTO_TEST_CASE(ReplaceCharactersMissingInAnsi)
{
    // Cyrillic, Chinese and a character outside of the basic plane
    BOOST_TEST(s25util::utf8ToAnsi(u8"a\u0416b\u4E2Dc\U0001F600d") == "a?b?c?d");
}

BOOST_AUTO_TEST_SUITE_END()
