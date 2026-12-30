// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "civil.hpp"
#include "angles.hpp"

namespace calendar {
inline constexpr Day low = civil(INT32_MIN,3,21), high = civil(INT32_MAX,3,21)-1;
constexpr bool valid(Day j) { return j>=low && j<=high; }
// March equinox in Universal Time. The periodic terms are from Meeus,
// Astronomical Algorithms, ch. 27. The Espenak/Meeus rotation correction
// is needed only in the modern interval used by this provider.
inline double equinox(Day year) {
    using sky::cosine;
    struct Term { double amplitude,phase,rate; };
    static constexpr Term terms[]={
        {485.0, 324.96, 1934.136}, {203.0, 337.23, 32964.467},
        {199.0, 342.08, 20.186}, {182.0, 27.85, 445267.112},
        {156.0, 73.14, 45036.886}, {136.0, 171.52, 22518.443},
        {77.0, 222.54, 65928.934}, {74.0, 296.72, 3034.906},
        {70.0, 243.58, 9037.513}, {58.0, 119.81, 33718.147},
        {52.0, 297.17, 150.678}, {50.0, 21.02, 2281.226},
        {45.0, 247.54, 29929.562}, {44.0, 325.15, 31555.956},
        {29.0, 60.93, 4443.417}, {18.0, 155.12, 67555.328},
        {17.0, 288.79, 4562.452}, {16.0, 198.04, 62894.029},
        {14.0, 199.76, 31436.921}, {12.0, 95.39, 14577.848},
        {12.0, 287.11, 31931.756}, {12.0, 320.81, 34777.259},
        {9.0, 227.73, 1222.114}, {8.0, 15.45, 16859.074}
    };
    const double m=(year-2000)/1000.0;
    const double mean=2451623.80984+m*(365242.37404+m*(0.05169-m*(0.00411+0.00057*m)));
    const double t=(mean-2451545)/36525;
    const double angle=35999.373*t-2.47;
    const double speed=1+0.0334*cosine(angle)+0.0007*cosine(2*angle);
    double sum=0;
    for (auto term:terms) sum+=term.amplitude*cosine(term.phase+t*term.rate);
    const double u=year-2000, v=year-1820;
    const double seconds=year<=2050 ? 62.92+u*(0.32217+u*0.005589)
        : -20+0.0032*v*v-(year<2150 ? 0.5628*(2150-year) : 0);
    return mean+sum*1e-5/speed-seconds/86400;
}
inline Day tehran(Day year) {
    // Midnight for this civil date is UT+03:30. Use the NOAA fractional
    // year at UTC noon to evaluate the Sun's altitude on the setting arc.
    // Testing altitude directly avoids rounding a sunset to civil seconds.
    const double utc=equinox(year)+0.5;
    const Day j=sky::floorDay(utc+3.5/24);
    const double g=360.0*(j-civil(year,1))/(365+leap(year));
    const auto [s1,c1]=sky::circle(g);
    const auto [s2,c2]=sky::circle(2*g);
    const auto [s3,c3]=sky::circle(3*g);
    const double eq=229.18*(0.000075+0.001868*c1-0.032077*s1-0.014615*c2-0.040849*s2);
    const double hour=((utc-j)*1440-720+eq)/4+51.3890;
    if (hour<=0) return j;
    const double declination=0.006918-0.399912*c1+0.070257*s1-0.006758*c2+
                             0.000907*s2-0.002697*c3+0.001480*s3;
    const auto [sd,cd]=sky::circle(declination/sky::rad);
    constexpr auto latitude=sky::circle(35.6892);
    const double altitude=latitude.s*sd+latitude.c*cd*sky::cosine(hour);
    return j+(altitude<=sky::sine(-0.833));
}
inline Day nawRuz(Day g) {
    if (g<2015 || g>3000) return civil(g,3,21);
    return sky::memo<128>(g,[=] { return tehran(g); });
}
inline bool readDate(Day j,Date& d) {
    Day g=split(j).year;
    if (j<nawRuz(g)) --g;
    const Day start=nawRuz(g), next=nawRuz(g+1);
    if (next-start<365 || next-start>366) return false;
    const int n=static_cast<int>(j-start);
    const Day year=g-1843;
    if (n<342) d={year,1+n/19,1+n%19,0,false};
    else if (j<next-19) d={year,0,n-341,0,true};
    else d={year,19,static_cast<int>(j-next+20),0,false};
    return true;
}
inline bool move(Day j,Day amount,bool years,Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    Day g=d.year+1843;
    // The API represents Ayyám-i-Há as month zero. Chronologically this
    // is the nineteenth period, between Mulk and ‘Alá’.
    int p=d.special ? 19 : (d.month==19 ? 20 : d.month);
    if (years) g+=amount; else shift(g,p,20,amount);
    if (g<INT32_MIN || g>=INT32_MAX) return false;
    const Day a=nawRuz(g), b=nawRuz(g+1);
    if (b-a<365 || b-a>366) return false;
    if (p==19) out=a+341+lesser(d.day,static_cast<int>(b-a-361));
    else out=(p==20 ? b-19 : a+19*(p-1))+d.day-1;
    return true;
}

inline bool first(Day j, Day& out) {
    Date d{};
    if (!readDate(j,d)) return false;
    out = j - (d.day-1);
    return true;
}
} // namespace calendar
