> Historical notes for the previous implementation at `a3cd3d8c6f31`. See the [current design](../README.md#design).

# Bahai Badi Calendar

The Badíʿ chronology, astronomy corrections, lunar/solar rules and translations are provider-owned. Common 1.19.81 (a99ef676b0e43c7e645c81756e3fd38be0a54406) owns public ABI and generic arithmetic. Build uses a real exact Common submodule and its static archive, rather than copied generic sources. The provider-local stronger equinox/sunset calculations remain until Common has a verified equally strong public contract. Offline source installers and historical model fixtures remain mandatory.
