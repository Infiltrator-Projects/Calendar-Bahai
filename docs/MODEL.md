# Bahai Badi Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The Badí‘ calendar counts years from 1844. Nineteen months of nineteen days make 361 regular days. Ayyám-i-Há supplies the remaining four or five before the last month of fasting. A day begins at sunset. The modern universal rule relates Naw-Rúz to the March equinox and Tehran.

For underlying Gregorian G the year number is G−1843. The start A(G) is 21 March before 2015 and after 3000 in this projection. Within the modelled interval use the equinox calculation below. Derive length as A(G+1)−A(G) and require 365 or 366. Offsets 0–341 form eighteen periods of nineteen. For offsets from 342 up to length−20 inclusive use month 0, special true and day offset−341. Begin month 19 at A(G+1)−19. Period order is 1 through 18, 0, 19. Year moves clamp intercalary days to the destination length.
