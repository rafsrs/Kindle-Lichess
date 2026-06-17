# KindleLichess

KindleLichess is a native GTK2/KUAL Kindle client foundation for standard-chess play through the Lichess Board API.

Current implementation status: staged production foundation. This tree contains the Stage 0/1 baseline, core domain/protocol modules, host tests, packaging scripts, and release-blocking evidence hooks. It is **not** a GA package until transport/OAuth/device qualification gates in `.omx/plans/prd-kindle-lichess.md` pass.


KindleLichess is inspired/based on the Kindle-Chess project by Tiger2911-KindleHB (https://github.com/Tiger2911-KindleHB/Kindle-Chess)

This repository is maintained as a separate Kindle/Lichess client implementation focused on fair-play online use with the Lichess Board API.

## Build and test on host

```sh
meson setup builddir
meson test -C builddir
meson compile -C builddir
```

The GUI target is optional and disabled automatically when GTK2 is unavailable. Core tests do not require GTK.

## Fair-play boundary

Online builds intentionally exclude engine, hint, analysis, opening-book, tablebase, local-undo UI, and child-process chess helper paths. The package verifier scans the source/package boundary before producing release artifacts.

## Release blockers

- Complete Stage 0A transport/OAuth/storage feasibility on representative hardware.
- Complete live Lichess/manual device gates only with non-privileged test accounts and redacted evidence.


## License

KindleLichess is licensed under the **PolyForm Noncommercial License 1.0.0**. You may use the code for noncommercial purposes under the terms in `LICENSE`.

Commercial use is not permitted without a separate commercial license from the copyright holder. Because of this noncommercial restriction, this is a source-available noncommercial license rather than an OSI-approved open-source license.
