# Bahai Badi Calendar · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

The Badí‘ calendar counts years from 1844. Nineteen months of nineteen days make 361 regular days. Ayyám-i-Há supplies the remaining four or five before the last month of fasting. A day begins at sunset. The modern universal rule relates Naw-Rúz to the March equinox and Tehran.

## Construction and inverse conversion

For underlying Gregorian G the year number is G−1843. The start A(G) is 21 March before 2015 and after 3000 in this projection. Within the modelled interval use the equinox calculation below. Derive length as A(G+1)−A(G) and require 365 or 366. Offsets 0–341 form eighteen periods of nineteen. For offsets from 342 up to length−20 inclusive use month 0, special true and day offset−341. Begin month 19 at A(G+1)−19. Period order is 1 through 18, 0, 19. Year moves clamp intercalary days to the destination length.

## Worked example

The published Naw-Rúz for year 181 is 20 March 2024, JDN 2460390. Adding 342 days reaches Ayyám-i-Há on 25 February 2025. The next year starts on 20 March 2025. Subtract nineteen days to get 1 March for the start of ‘Alá’. This leaves four intercalary days.

## Scope and uncertainty

The authoritative test sequence uses the Bahá’í World Centre dates 172–221. The last entry closes the preceding complete year. Dates outside the published interval are projections. This civil date provider does not implement local sunset rollover or a holy-day scheduler.

### Published Naw-Rúz dates

Each entry gives the Gregorian year G and the day in March. To obtain the Badí‘ year subtract 1843 from G.

| Year | March | Year | March | Year | March | Year | March | Year | March |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 2015 | 21 | 2016 | 20 | 2017 | 20 | 2018 | 21 | 2019 | 21 |
| 2020 | 20 | 2021 | 20 | 2022 | 21 | 2023 | 21 | 2024 | 20 |
| 2025 | 20 | 2026 | 21 | 2027 | 21 | 2028 | 20 | 2029 | 20 |
| 2030 | 20 | 2031 | 21 | 2032 | 20 | 2033 | 20 | 2034 | 20 |
| 2035 | 21 | 2036 | 20 | 2037 | 20 | 2038 | 20 | 2039 | 21 |
| 2040 | 20 | 2041 | 20 | 2042 | 20 | 2043 | 21 | 2044 | 20 |
| 2045 | 20 | 2046 | 20 | 2047 | 21 | 2048 | 20 | 2049 | 20 |
| 2050 | 20 | 2051 | 21 | 2052 | 20 | 2053 | 20 | 2054 | 20 |
| 2055 | 21 | 2056 | 20 | 2057 | 20 | 2058 | 20 | 2059 | 20 |
| 2060 | 20 | 2061 | 20 | 2062 | 20 | 2063 | 20 | 2064 | 20 |

## Display conventions

Resolve month zero before indexing the ordinary names. The compound form ends in B.E.

### Ordered vocabulary and tables

Ordered catalogue from the first public slot. Pattern lines describe the compound label. Source catalogues and language selections remain in [i18n](../../i18n).

| Index | Text |
| --- | --- |
| 0 | Ayyám-i-Há |
| 1 | Bahá |
| 2 | Jalál |
| 3 | Jamál |
| 4 | ‘Aẓamat |
| 5 | Núr |
| 6 | Raḥmat |
| 7 | Kalimát |
| 8 | Kamál |
| 9 | Asmá’ |
| 10 | ‘Izzat |
| 11 | Mashíyyat |
| 12 | ‘Ilm |
| 13 | Qudrat |
| 14 | Qawl |
| 15 | Masá’il |
| 16 | Sharaf |
| 17 | Sulṭán |
| 18 | Mulk |
| 19 | ‘Alá’ |
| 20 | %d %s %lld B.E. |

## Day numbers and arithmetic

Use J for the integral Julian day number of the local civil date. Astronomical JD changes its integer at noon. On an already selected civil time axis J=floor(JD+0.5). At UTC midnight on 1 January 1970 JD=2440587.5, so J=2440588. A different civil offset can select a neighbouring date. The provider receives J after this choice. It never changes the underlying event instant.

For positive divisor b define div(a,b)=floor(a/b) and mod(a,b)=a−b×div(a,b). Thus div(−1,7)=−1 and mod(−1,7)=6. Correct a negative machine remainder before using it as an array index. The seven-day civil weekday index is J mod 7, where Monday is zero. Check the alignment at J=2451545, Saturday 1 January 2000. A proposal with days outside the week needs its own weekday rule.

### Gregorian and Julian coordinates

For astronomical year Y, count t=Y−1 complete years from the start of year 1. Year 0 means 1 BCE. Define the two January starts below.

```text
Gregorian = 1721426 + 365t + div(t,4) − div(t,100) + div(t,400)
Julian    = 1721424 + 365t + div(t,4)
```

Gregorian intercalation keeps multiples of four except centuries indivisible by 400. Julian keeps every multiple of four. A common year uses month lengths 31,28,31,30,31,30,31,31,30,31,30,31. Its month offsets are 0,31,59,90,120,151,181,212,243,273,304,334. Add one after February in a long year, then add day minus one. Validate month and day before doing the addition. The same formulas work on either side of the era with floor division.

### Inverting a monotone sequence

For a start function A, find y with A(y)≤J<A(y+1). Bracket the solution by doubling a signed interval about a known epoch or use whole cycles. Bisect until adjacent. Then subtract the selected start and walk the lengths in chronological order. If the remainder equals a period length, move to the next period. For nonuniform year labels, solve in the underlying coordinate and apply the era or cyclical transformation last.

```text
while upper − lower > 1
    middle ← lower + floor((upper − lower) / 2)
    if A(middle) ≤ J then lower ← middle else upper ← middle
remainder ← J − A(lower)
for each existing period in chronological order
    if remainder < length then return period, remainder + first_day
    remainder ← remainder − length
reject inconsistent evidence
```

Compute in checked arithmetic. On wide year domains avoid forming a product before range checks. In particular guard subtraction from the minimum signed day and shifting past the last representable period. Results outside the stated domain do not wrap.

### Navigation

For a fixed number N of chronological periods, let k be the zero-based chronological position. For a move of a periods compute z=k+a, carry div(z,N) years and select mod(z,N). For variable calendars step a serial month index or look up the adjoining year. Keep the source ordinal day, capped at the target length. A zero displacement preserves the original J exactly. A year move preserves the named period except where the profile specifies a missing period. A clamped move can lose information, so a round trip is guaranteed only if no day was clipped and no leap identity was lost.

Public fields are year, month, day, auxiliary and special in that order. Unless the chapter overrides them, months and days start at one, auxiliary is zero and special is false. Find the period start by subtracting day minus its origin. A week, festival or unnumbered interval can change the interpretation. The ABI directly exposes J to fields, formatting, period start, period movement and year movement. The inverse algorithm above is also useful for constructing test evidence.

## March equinox and Tehran boundary

Use degrees in periodic terms. Let m=(G−2000)/1000 and B=2451623.80984+365242.37404m+0.05169m²−0.00411m³−0.00057m⁴. Set T=(B−2451545)/36525 and W=35999.373T−2.47. Divide the sum of a cos(b+cT) over the following rows by 1+0.0334 cos(W)+0.0007 cos(2W). Multiply the quotient by 0.00001 and add to B.

```text
a b c
485.0 324.96 1934.136
203.0 337.23 32964.467
199.0 342.08 20.186
182.0 27.85 445267.112
156.0 73.14 45036.886
136.0 171.52 22518.443
77.0 222.54 65928.934
74.0 296.72 3034.906
70.0 243.58 9037.513
58.0 119.81 33718.147
52.0 297.17 150.678
50.0 21.02 2281.226
45.0 247.54 29929.562
44.0 325.15 31555.956
29.0 60.93 4443.417
18.0 155.12 67555.328
17.0 288.79 4562.452
16.0 198.04 62894.029
14.0 199.76 31436.921
12.0 95.39 14577.848
12.0 287.11 31931.756
12.0 320.81 34777.259
9.0 227.73 1222.114
8.0 15.45 16859.074
```

For G≤2050 subtract (62.92+0.32217u+0.005589u²)/86400 with u=G−2000. Later use (−20+0.0032(G−1820)²−0.5628 max(2150−G,0))/86400. This correction approximates Earth rotation. Add 0.5 to the corrected value to get midnight coordinate t. Use J=floor(t+3.5/24).

Use the harmonic equations below at noon for date J and coordinates 35.6892° north, 51.3890° east. Compute local hour angle h=((t−J)1440−720+E)/4+51.3890 degrees. If h≤0 choose J. On the setting arc compute sin(φ)sin(δ)+cos(φ)cos(δ)cos(h). If this value is at most sin(−0.833°), choose J+1. Otherwise choose J. Validate successive starts before using the result.

## Solar coordinates

Work on the UTC date, with longitude λ positive east. Number 1 January as n=0. Let L be 365 or 366 from the Gregorian leap predicate and f the UTC fraction since midnight. Define g=2π(n+f−0.5)/L. For short notation Ck=cos(kg), Sk=sin(kg). Use the following compact NOAA harmonics.

```text
E = 229.18 (0.000075 + 0.001868 C1 − 0.032077 S1
             − 0.014615 C2 − 0.040849 S2)                 minutes
δ = 0.006918 − 0.399912 C1 + 0.070257 S1
             − 0.006758 C2 + 0.000907 S2
             − 0.002697 C3 + 0.001480 S3                    radians
A = 86400 f + 240 λ + 60 E                                seconds
```

The quotient floor(A/86400) is a possible day displacement. The positive remainder is the apparent phase. For an apparent clock, a positive E puts it ahead of the uniform meridian clock. Re-evaluate g across 1 January including any change of denominator. Calculate the date using integer days before forming f. The precision of a single floating-point count of all elapsed microseconds deteriorates far from 1970.

### Numerical construction without a maths library

Use radians for trigonometric arguments unless an angle is explicitly given in degrees. Let r=π/180, with π≈3.14159265358979323846. Keep at least binary64 precision, reduce angles before conversion to radians and disable automatic contraction when matching the published arithmetic. Retain extra precision for phase offsets. Round only at the stated boundaries.

For sine and cosine in degrees, subtract the nearest multiple of 90°. If the reduced radian angle is x, start with sin term x and cos term 1. For n=1…9 multiply the preceding terms respectively by −x²/((2n)(2n+1)) and −x²/((2n−1)(2n)). Sum each series. Restore the quadrant by repeatedly replacing (sin,cos) with (cos,−sin) for each quarter turn modulo four. Magnitude is at most π/4 before summing.

For atan2(y,x), divide the smaller absolute component by the larger. If that ratio t exceeds √2−1, substitute (t−1)/(t+1) and add π/4 to the arctangent afterwards. Evaluate the alternating odd series t−t³/3+t⁵/5… through degree 41. Undo a swapped axis with π/2 minus the angle and use the original signs for the quadrant. Reject a zero vector. For acos(c) use atan2(√((1−c)(1+c)),c). For nonnegative square roots scale by powers of four into [1,4), iterate u←(u+x/u)/2 from 2 until stable, then restore the corresponding powers of two. Return zero directly at zero.

The chosen approximations define reproducible software readings. Numerical agreement to an output unit does not establish equal accuracy against a measured sky. Compare the displayed unit exactly for the selected model. Track observed or tabulated errors separately, especially at a calendar midnight or a grazing horizon.

## Provider interface

The module is `Bahai Badi Calendar.so`. Its stable identifier is `bahai`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_calendar.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `40229eeab44333eb49039826aca43e6e70e5259b`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_calendar_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 1. Set ID, exact display name `Bahai Badi Calendar` and the flags below. Use the same ID in the callback table. Keep the calendar symbols unversioned.

The inclusive input interval is **-784350575165 to 784354017078 JDN**. Representability and historical evidence have different limits. The three clock capability flags are false. The table stores size, version, calendar ID, fields_from_jdn, format, period_start, add_periods and add_years. Every callback starts with self and signed 64-bit JDN. Return fields through a pointer to signed 64-bit year, three signed 32-bit fields month, day, auxiliary, and a boolean special, in order. The last three operations output a signed 64-bit JDN. The two movement calls take a signed 32-bit delta before that pointer.

Format takes a date part after JDN, then destination, capacity and optional length. The public codes are 1 day, 2 month, 3 year, 4 short and 5 full. Reject code zero and unsupported parts. Use the part’s label alone for a component. Ordinary short and full forms coincide. Use day, month and year separated by spaces unless this chapter defines a different expression.

Read a language list in the order LANGUAGE, LC_ALL, LC_MESSAGES, LANG where supported. Scan complete tokens with region or encoding suffixes. Prefer the explicit local vocabulary when matched. Use the English fallback if no supported selection exists. For a host-supplied name accept only a nonempty, bounded and valid UTF-8 string. In the C locale use the English names. The optional weak host hooks are getenv and nl_langinfo where applicable. A missing hook must leave the fallback usable.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

The independent [period generator](../../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **80,353 consecutive days**, JDN 2394647 through 2474999, in 4,400 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2460390. The full English face must be `1 Bahá 181 B.E.`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Bahá’í Reference Library · adoption of the Badí‘ calendar](<https://www.bahai.org/library/authoritative-texts/the-universal-house-of-justice/messages/20140710_001/20140710_001.pdf?18acd0eb=#page=2>)
- [Bahá’í Reference Library · adoption of the Badí‘ calendar · further reading](<https://reference.bahai.org/en/t/b/KA/ka-43.html>)
- Jean Meeus, *Astronomical Algorithms*, second edition, chapters 25, 27 and 49. Coefficients and evaluation order appear in the calculation chapter.
- [NASA · piecewise rotation correction](<https://eclipse.gsfc.nasa.gov/SEhelp/deltatpoly2004.html>)
- [Bahá’í World Centre · dates for years 172 to 221](<https://bahai-library.com/pdf/uhj/uhj_bahai_dates_172-221.pdf>)
- [US Naval Observatory · absolute day conversion](<https://aa.usno.navy.mil/faq/JD_formula.html>)
