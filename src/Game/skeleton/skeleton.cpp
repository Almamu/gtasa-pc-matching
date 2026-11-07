#include "skeleton.h"

// PC's tables are bytes (the code indexes them a byte at a time), each key code cut to its low byte
static RwUInt8 KeysNormal[256] = {
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, 13,     rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    ' ',    '!',     '"',    '#',    '$',    '%',    '&',
    '\'',   '(',      ')',    '*',    '+',     ',',       '-',    '.',     '/',    '0',    '1',    '2',    '3',
    '4',    '5',      '6',    '7',    '8',     '9',       ':',    ';',     '<',    '=',    '>',    '?',    '@',
    'A',    'B',      'C',    'D',    'E',     'F',       'G',    'H',     'I',    'J',    'K',    'L',    'M',
    'N',    'O',      'P',    'Q',    'R',     'S',       'T',    'U',     'V',    'W',    'X',    'Y',    'Z',
    '[',    '\\',     ']',    '^',    '_',     '`',       'a',    'b',     'c',    'd',    'e',    'f',    'g',
    'h',    'i',      'j',    'k',    'l',     'm',       'n',    'o',     'p',    'q',    'r',    's',    't',
    'u',    'v',      'w',    'x',    'y',     'z',       '{',    '|',     '}',    '~',    127,    27,     rsF1,
    rsF2,   rsF3,     rsF4,   rsF5,   rsF6,    rsF7,      rsF8,   rsF9,    rsF10,  rsF11,  rsF12,  rsINS,  127,
    rsHOME, rsEND,    rsPGUP, rsPGDN, rsUP,    rsDOWN,    rsLEFT, rsRIGHT, rsINS,  127,    rsHOME, rsEND,  rsPGUP,
    rsPGDN, rsUP,     rsDOWN, rsLEFT, rsRIGHT, rsNUMLOCK, '/',    '*',     '-',    '+',    13,     ' ',    8,
    9,      rsCAPSLK, 13,     rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL,
};

static RwUInt8 KeysShifted[256] = {
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, 13,     rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    ' ',    '!',     '"',    '#',    '$',    '%',    '&',
    '"',    '(',      ')',    '*',    '+',     '<',       '_',    '>',     '?',    ')',    '!',    '@',    '#',
    '$',    '%',      '^',    '&',    '*',     '(',       ':',    ':',     '<',    '+',    '>',    '?',    '@',
    'A',    'B',      'C',    'D',    'E',     'F',       'G',    'H',     'I',    'J',    'K',    'L',    'M',
    'N',    'O',      'P',    'Q',    'R',     'S',       'T',    'U',     'V',    'W',    'X',    'Y',    'Z',
    '{',    '|',      '}',    '^',    '_',     '~',       'A',    'B',     'C',    'D',    'E',    'F',    'G',
    'H',    'I',      'J',    'K',    'L',     'M',       'N',    'O',     'P',    'Q',    'R',    'S',    'T',
    'U',    'V',      'W',    'X',    'Y',     'Z',       '{',    '|',     '}',    '~',    127,    27,     rsF1,
    rsF2,   rsF3,     rsF4,   rsF5,   rsF6,    rsF7,      rsF8,   rsF9,    rsF10,  rsF11,  rsF12,  rsINS,  127,
    rsHOME, rsEND,    rsPGUP, rsPGDN, rsUP,    rsDOWN,    rsLEFT, rsRIGHT, rsINS,  127,    rsHOME, rsEND,  rsPGUP,
    rsPGDN, rsUP,     rsDOWN, rsLEFT, rsRIGHT, rsNUMLOCK, '/',    '*',     '-',    '+',    13,     ' ',    8,
    9,      rsCAPSLK, 13,     rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL, rsNULL, rsNULL, rsNULL, rsNULL,
    rsNULL, rsNULL,   rsNULL, rsNULL, rsNULL,  rsNULL,    rsNULL, rsNULL,  rsNULL,
};

RwUInt8 RsKeyFromScanCode(RwUInt8 scan, RwBool shiftKeyDown)
{
    return shiftKeyDown ? KeysShifted[scan] : KeysNormal[scan];
}
