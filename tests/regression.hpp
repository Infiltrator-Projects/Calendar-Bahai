// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
namespace observations {
struct Date { I j; bool ok; I year; int month, day, aux; bool special; };
struct Move { I j; int action, amount; bool ok; I target; };
struct Label { const char *language; I j; int part; const char *expected; };
}
void regression(const API *p) {
    using namespace observations;
    static constexpr Date dates[] = {
        {2408761, true, 39, 13, 8, 0, false},
        {2408762, true, 39, 13, 9, 0, false},
        {2440588, true, 126, 16, 2, 0, false},
        {2451545, true, 156, 16, 2, 0, false},
        {2460311, true, 180, 16, 2, 0, false},
        {2518000, true, 338, 15, 2, 0, false},
        {2518001, true, 338, 15, 3, 0, false},
        {2457103, true, 172, 1, 1, 0, false},
        {2457350, true, 172, 14, 1, 0, false},
        {2457563, true, 173, 6, 1, 0, false},
        {2457810, true, 173, 0, 1, 0, true},
        {2458023, true, 174, 11, 1, 0, false},
        {2458237, true, 175, 3, 1, 0, false},
        {2458484, true, 175, 16, 1, 0, false},
        {2458697, true, 176, 8, 1, 0, false},
        {2458910, true, 176, 19, 1, 0, false},
        {2459157, true, 177, 13, 1, 0, false},
        {2459388, true, 178, 5, 19, 0, false},
        {2459635, true, 178, 18, 19, 0, false},
        {2459831, true, 179, 10, 1, 0, false},
        {2460044, true, 180, 2, 1, 0, false},
        {2460291, true, 180, 15, 1, 0, false},
        {2460522, true, 181, 7, 19, 0, false},
        {2460735, true, 181, 0, 4, 0, true},
        {2460982, true, 182, 12, 19, 0, false},
        {2461178, true, 183, 4, 1, 0, false},
        {2461425, true, 183, 17, 1, 0, false},
        {2461656, true, 184, 9, 19, 0, false},
        {2461869, true, 185, 1, 19, 0, false},
        {2462116, true, 185, 14, 19, 0, false},
        {2462329, true, 186, 6, 19, 0, false},
        {2462559, true, 186, 0, 2, 0, true},
        {2462790, true, 187, 12, 1, 0, false},
        {2463003, true, 188, 3, 19, 0, false},
        {2463250, true, 188, 16, 19, 0, false},
        {2463463, true, 189, 8, 19, 0, false},
        {2463676, true, 189, 19, 19, 0, false},
        {2463924, true, 190, 14, 1, 0, false},
        {2464137, true, 191, 6, 1, 0, false},
        {2464384, true, 191, 0, 1, 0, true},
        {2464597, true, 192, 10, 19, 0, false},
        {2464810, true, 193, 2, 19, 0, false},
        {2465058, true, 193, 16, 1, 0, false},
        {2465271, true, 194, 8, 1, 0, false},
        {2465484, true, 194, 19, 1, 0, false},
        {2465731, true, 195, 13, 1, 0, false},
        {2465944, true, 196, 4, 19, 0, false},
        {2466192, true, 196, 18, 1, 0, false},
        {2466405, true, 197, 10, 1, 0, false},
        {2466618, true, 198, 2, 1, 0, false},
        {2466865, true, 198, 15, 1, 0, false},
        {2467078, true, 199, 7, 1, 0, false},
        {2467309, true, 199, 0, 4, 0, true},
        {2467539, true, 200, 12, 1, 0, false},
        {2467752, true, 201, 4, 1, 0, false},
        {2467999, true, 201, 17, 1, 0, false},
        {2468212, true, 202, 9, 1, 0, false},
        {2468443, true, 203, 1, 19, 0, false},
        {2468690, true, 203, 14, 19, 0, false},
        {2468886, true, 204, 6, 1, 0, false},
        {2469133, true, 204, 0, 1, 0, true},
        {2469346, true, 205, 11, 1, 0, false},
        {2469577, true, 206, 3, 19, 0, false},
        {2469824, true, 206, 16, 19, 0, false},
        {2470037, true, 207, 8, 19, 0, false},
        {2470233, true, 207, 19, 1, 0, false},
        {2470480, true, 208, 13, 1, 0, false},
        {2470711, true, 209, 5, 19, 0, false},
        {2470958, true, 209, 18, 19, 0, false},
        {2471171, true, 210, 10, 19, 0, false},
        {2471384, true, 211, 2, 19, 0, false},
        {2471631, true, 211, 15, 19, 0, false},
        {2471845, true, 212, 7, 19, 0, false},
        {2472058, true, 212, 0, 4, 0, true},
        {2472305, true, 213, 12, 19, 0, false},
        {2472518, true, 214, 4, 19, 0, false},
        {2472765, true, 214, 17, 19, 0, false},
        {2472979, true, 215, 10, 1, 0, false},
        {2473192, true, 216, 2, 1, 0, false},
        {2473439, true, 216, 15, 1, 0, false},
        {2473652, true, 217, 6, 19, 0, false},
        {2473882, true, 217, 0, 2, 0, true},
        {2474113, true, 218, 12, 1, 0, false},
        {2474326, true, 219, 4, 1, 0, false},
        {2474573, true, 219, 17, 1, 0, false},
        {2474786, true, 220, 9, 1, 0, false},
        {2475000, true, 221, 1, 1, 0, false},
        {0, true, -6556, 14, 2, 0, false},
        {2415080, true, 56, 0, 4, 0, true},
        {2451604, true, 156, 0, 4, 0, true},
        {2460676, true, 181, 16, 2, 0, false},
        {2457102, true, 171, 19, 19, 0, false},
        {2460369, true, 180, 0, 3, 0, true},
        {2460390, true, 181, 1, 1, 0, false},
        {2816867, true, 1157, 1, 1, 0, false},
    };
    static constexpr Move moves[] = {
        {2408761, 0, 0, true, 2408754},
        {2408761, 1, -25, true, 2408301},
        {2408761, 1, -1, true, 2408742},
        {2408761, 1, 0, true, 2408761},
        {2408761, 1, 1, true, 2408780},
        {2408761, 1, 25, true, 2409221},
        {2408761, 2, -25, true, 2399630},
        {2408761, 2, -1, true, 2408396},
        {2408761, 2, 0, true, 2408761},
        {2408761, 2, 1, true, 2409126},
        {2408761, 2, 25, true, 2417891},
        {2408762, 0, 0, true, 2408754},
        {2408762, 1, -25, true, 2408302},
        {2408762, 1, -1, true, 2408743},
        {2408762, 1, 0, true, 2408762},
        {2408762, 1, 1, true, 2408781},
        {2408762, 1, 25, true, 2409222},
        {2408762, 2, -25, true, 2399631},
        {2408762, 2, -1, true, 2408397},
        {2408762, 2, 0, true, 2408762},
        {2408762, 2, 1, true, 2409127},
        {2408762, 2, 25, true, 2417892},
        {2440588, 0, 0, true, 2440587},
        {2440588, 1, -25, true, 2440128},
        {2440588, 1, -1, true, 2440569},
        {2440588, 1, 0, true, 2440588},
        {2440588, 1, 1, true, 2440607},
        {2440588, 1, 25, true, 2441033},
        {2440588, 2, -25, true, 2431457},
        {2440588, 2, -1, true, 2440223},
        {2440588, 2, 0, true, 2440588},
        {2440588, 2, 1, true, 2440953},
        {2440588, 2, 25, true, 2449719},
        {2451545, 0, 0, true, 2451544},
        {2451545, 1, -25, true, 2451085},
        {2451545, 1, -1, true, 2451526},
        {2451545, 1, 0, true, 2451545},
        {2451545, 1, 1, true, 2451564},
        {2451545, 1, 25, true, 2451991},
        {2451545, 2, -25, true, 2442414},
        {2451545, 2, -1, true, 2451180},
        {2451545, 2, 0, true, 2451545},
        {2451545, 2, 1, true, 2451911},
        {2451545, 2, 25, true, 2460676},
        {2460311, 0, 0, true, 2460310},
        {2460311, 1, -25, true, 2459851},
        {2460311, 1, -1, true, 2460292},
        {2460311, 1, 0, true, 2460311},
        {2460311, 1, 1, true, 2460330},
        {2460311, 1, 25, true, 2460756},
        {2460311, 2, -25, true, 2451180},
        {2460311, 2, -1, true, 2459946},
        {2460311, 2, 0, true, 2460311},
        {2460311, 2, 1, true, 2460676},
        {2460311, 2, 25, true, 2469442},
        {2518000, 0, 0, true, 2517999},
        {2518000, 1, -25, true, 2517540},
        {2518000, 1, -1, true, 2517981},
        {2518000, 1, 0, true, 2518000},
        {2518000, 1, 1, true, 2518019},
        {2518000, 1, 25, true, 2518446},
        {2518000, 2, -25, true, 2508869},
        {2518000, 2, -1, true, 2517635},
        {2518000, 2, 0, true, 2518000},
        {2518000, 2, 1, true, 2518365},
        {2518000, 2, 25, true, 2527131},
        {2518001, 0, 0, true, 2517999},
        {2518001, 1, -25, true, 2517541},
        {2518001, 1, -1, true, 2517982},
        {2518001, 1, 0, true, 2518001},
        {2518001, 1, 1, true, 2518020},
        {2518001, 1, 25, true, 2518447},
        {2518001, 2, -25, true, 2508870},
        {2518001, 2, -1, true, 2517636},
        {2518001, 2, 0, true, 2518001},
        {2518001, 2, 1, true, 2518366},
        {2518001, 2, 25, true, 2527132},
        {2460311, 1, -1, true, 2460292},
        {2460345, 0, 0, true, 2460329},
        {2460379, 2, 1, true, 2460744},
        {2460430, 1, 1, true, 2460449},
        {2460464, 2, 1, true, 2460829},
        {2460515, 1, 1, true, 2460534},
        {2460549, 2, -1, true, 2460184},
        {2460600, 1, -1, true, 2460581},
        {2460634, 2, -1, true, 2460269},
        {2460685, 1, -1, true, 2460666},
        {2460719, 0, 0, true, 2460713},
        {2460753, 2, 1, true, 2461119},
        {2460804, 0, 0, true, 2460793},
        {2460838, 2, 1, true, 2461204},
        {2460889, 1, 1, true, 2460908},
        {2460923, 2, -1, true, 2460558},
        {2460974, 1, 1, true, 2460993},
        {2461008, 2, -1, true, 2460643},
        {2461059, 1, -1, true, 2461040},
        {2461093, 0, 0, true, 2461078},
        {2461144, 1, -1, true, 2461125},
        {2461178, 0, 0, true, 2461178},
        {2461212, 2, 1, true, 2461577},
        {2461263, 1, 1, true, 2461282},
        {2461297, 2, 1, true, 2461662},
        {2461348, 1, 1, true, 2461367},
        {2461382, 2, -1, true, 2461016},
        {2461433, 1, -1, true, 2461414},
        {2461467, 2, -1, true, 2461102},
        {2461518, 1, -1, true, 2461499},
        {2461552, 0, 0, true, 2461543},
        {2461586, 2, 1, true, 2461951},
        {2461637, 0, 0, true, 2461619},
        {2461671, 2, 1, true, 2462036},
        {2461722, 1, 1, true, 2461741},
        {2461756, 2, 1, true, 2462121},
    };
    for (const auto &r : dates) {
        context=r.j;
        F f{12345,12,23,4,true};
        REQUIRE(p->fields_from_jdn(p,r.j,&f)==r.ok);
        REQUIRE(f.year==r.year && f.month==r.month && f.day==r.day);
        REQUIRE(f.auxiliary==r.aux && f.special==r.special);
    }
    for (const auto &r : moves) {
        context=r.j;
        I target=1234567890;
        bool ok = r.action==0 ? p->period_start(p,r.j,&target)
            : (r.action==1 ? p->add_periods : p->add_years)(p,r.j,r.amount,&target);
        REQUIRE(ok==r.ok && target==r.target);
    }
    static constexpr Label texts[] = {
        {"en_AU", 0, 5, "2 Qawl -6556 B.E."},
        {"en_AU", 2415080, 5, "4 Ayyám-i-Há 56 B.E."},
        {"en_AU", 2451604, 5, "4 Ayyám-i-Há 156 B.E."},
        {"en_AU", 2460676, 5, "2 Sharaf 181 B.E."},
        {"en_AU", 2457102, 5, "19 ‘Alá’ 171 B.E."},
        {"en_AU", 2460369, 5, "3 Ayyám-i-Há 180 B.E."},
        {"en_AU", 2460390, 5, "1 Bahá 181 B.E."},
        {"en_AU", 2816867, 5, "1 Bahá 1157 B.E."},
    };
    for (const auto &r : texts) {
        REQUIRE(setenv("LANGUAGE",r.language,1)==0);
        REQUIRE(label(p,r.j,r.part)==r.expected);
    }
    REQUIRE(setenv("LANGUAGE","en",1)==0);
    for (auto move : {p->add_periods,p->add_years}) {
        I answer=882;
        REQUIRE(!move(p,low,INT32_MIN,&answer) && answer==882);
        REQUIRE(!move(p,high,INT32_MAX,&answer) && answer==882);
        REQUIRE(!move(p,2451545,1,nullptr));
    }
    char mark='?';
    size_t bytes=97;
    REQUIRE(!p->format(p,2451545,Part(0),&mark,1,&bytes));
    REQUIRE(!p->format(p,2451545,Part(2),&mark,0,&bytes));
    REQUIRE(!p->format(p,2451545,Part(1),nullptr,512,&bytes));
    REQUIRE(!p->format(p,2451545,Part(6),&mark,1,&bytes));
    REQUIRE(bytes==97 && mark=='?');
    // Walk the post-epoch years even where the independent almanac ends earlier.
    I first=0;
    REQUIRE(p->period_start(p,2440588,&first));
    while (first<2473826) {
        context=first;
        I after=0,back=0;
        REQUIRE(p->add_periods(p,first,1,&after) && after>first && after-first<=31);
        REQUIRE(p->add_periods(p,after,-1,&back) && back==first);
        for (I j=first; j<after; ++j) {
            context=j;
            F f{};
            REQUIRE(p->fields_from_jdn(p,j,&f) && f.day==j-first+base);
            REQUIRE(p->period_start(p,j,&back) && back==first);
            REQUIRE(p->add_years(p,j,0,&back) && back==j);
        }
        for(int part=1;part<=5;++part) label(p,after-1,part);
        first=after;
    }
    std::puts("Matched 200 fixed cases and calendar boundary checks");
}
