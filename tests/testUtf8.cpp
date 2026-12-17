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
    const std::string utf8 = s25util::utf32to8(U"Gro\u00DFe See \u20AC");
    BOOST_TEST(s25util::ansiToUTF8(ansi) == utf8);
    BOOST_TEST(s25util::utf8ToAnsi(utf8) == ansi);
    BOOST_TEST(s25util::utf8ToAnsi("").empty());
}

BOOST_AUTO_TEST_CASE(RoundTripAllAnsiCharacters)
{
    for(int i = 0; i < 256; i++)
    {
        const std::string ansi(1, static_cast<char>(i));
        BOOST_TEST_CONTEXT("Character " << i)
        BOOST_TEST(s25util::utf8ToAnsi(s25util::ansiToUTF8(ansi)) == ansi);
    }
}

BOOST_AUTO_TEST_CASE(ReplaceCharactersMissingInAnsi)
{
    // A control character, Cyrillic, Chinese and a character that would be '€' if cut to 16 bits
    BOOST_TEST(s25util::utf8ToAnsi(s25util::utf32to8(U"a\u0080b\u0416c\u4E2Dd\U000120ACe")) == "a?b?c?d?e");
}

BOOST_AUTO_TEST_CASE(ReplaceInvalidUtf8)
{
    BOOST_TEST(s25util::utf8ToAnsi("a\xFF"
                                   "b\xC3")
               == "a?b?");
}

BOOST_AUTO_TEST_SUITE_END()
