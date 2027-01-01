# Bahai Badi Calendar

The Badí‘ calendar counts years from 1844. Nineteen months of nineteen days make 361 regular days. Ayyám-i-Há supplies the remaining four or five before the last month of fasting. A day begins at sunset. The modern universal rule relates Naw-Rúz to the March equinox and Tehran.

The InfiltratorOS calendar resource `bahai` implements the rules in the [Bahai Badi Calendar manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=19) from page 19
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Bahai Badi Calendar.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The authoritative test sequence uses the Bahá’í World Centre dates 172–221. The last entry closes the preceding complete year. Dates outside the published interval are projections. This civil date provider does not implement local sunset rollover or a holy-day scheduler.

## Installed files

The portable and native packages install `/System/Libraries/Calendars/Bahai Badi.so` and `/System/Resources/Manuals/Calendars/Bahai Badi.pdf`. The package identifier remains `calendar-bahai`.
