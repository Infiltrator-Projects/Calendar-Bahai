> Historical notes for the previous implementation at `a3cd3d8c6f31`. See the [current packaging](../README.md#packaging).

# Bahai Badi Calendar packaging

Version: `VERSION`. Package: `infiltrator-calendar-bahai`.

`make release` creates two uploaded assets: a portable amd64 Debian package and a small text-only native network installer (`-native-installer.run`). GitHub supplies its automatic source ZIP separately. The installer fetches the exact provider revision and its pinned Common submodule, verifies their identities, builds locally and installs a native package; it embeds neither source archives nor binary payloads.

The aggressive installer compiles twice with GCC: instrumentation and actual provider-ABI training, then `-O3`, the compiler's local CPU target, LTO and measured PGO. Missing profile data is a build failure. Copy-regression and model-accuracy checks run during training, on the final build and after stripping. Floating-point semantics are preserved; no fast-math flag is used. Calendar authority comparison remains a separate forensic audit because some published authorities intentionally disagree.

The native package has version `VERSION+native1`; the generic release uses `VERSION`. Both own only `/System/Resources/Calendars/Bahai Badi Calendar.so` and one provider-owned PDF at `/System/Resources/Documentation/Calendar-Bahai.pdf`. No installer scripts, training code or source archive are installed. Debian package metadata records source revision, flags, PGO, package identity and the installed module's SHA-256. Runtime dependencies include the actual minimum GLIBC symbol version, GLib where needed, and an ICU 72–81 alternative for ICU-backed formatting.

`Replaces: infiltrator-calendar-resources` permits dpkg to transfer this provider's existing path from the old combined package without deleting the other providers. Removing this package removes its own module and PDF; removing a consumer does not. Reinstalling the legacy combined package is not the independent upgrade path; InfiltratorOS now installs the independent providers. Common's source implementation is preserved.

The release workflow installs and tests the exact native `.run` on Ubuntu 24.04, qualifies the two uploaded artifacts, stages a draft release, verifies every remotely uploaded byte, and publishes that draft. Published releases are immutable; product changes require advancing `VERSION`. A rerun for a superseded main commit does not publish.

Translations use the provider-owned gettext domain `infiltrator-calendar-bahai`. The provider embeds its compiled messages in the shared object; no standalone locale catalogue is installed. The exact compiled catalogues are checked through the provider ABI before packaging.

The release includes the verified `docs/GUIDE.pdf`. Maintainers refresh it from `docs/GUIDE.json` with `python3 common/tools/prepare-temporal-release.py` before committing a documentation change. Portable and native builds verify and copy the PDF directly.
