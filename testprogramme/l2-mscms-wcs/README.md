# L2: `mscms` `Wcs*`-Funktionen

Testprogramm zu Kandidat 3 in `docs/bugreports/kandidaten.md`. KI-geschrieben; es bleibt im Repo und wird nicht eingereicht oder in Reports verlinkt.

`l2-wcs.c` ruft `WcsGetUsePerUserProfiles`, `WcsGetDefaultColorProfileSize` und `WcsGetDefaultColorProfile` für alle gefundenen Bildschirme auf und gibt Markdown-Tabellen aus. Es liest nur und ändert keine Einstellung.

- `l2-wcs.exe`: fertig gebaut (64 Bit, mingw-w64), SHA-256 `394bd957999ddea299594f1274e93ff416932b7b152563eec574b26d3096590a`
- `ergebnis-wine-12.0-rc3.md`: Messung unter Wine vom 2026-12-30
- `ergebnis-windows-a.md`: Messung unter Windows 11 (Build 26300.10251) vom 2026-12-30/31, bereinigt

Selbst bauen unter Linux mit `make` (Paket `gcc-mingw-w64-x86-64`), unter Windows in einer „x64 Native Tools"-Eingabeaufforderung mit `cl l2-wcs.c mscms.lib advapi32.lib user32.lib`. Der MSVC-Weg ist ungetestet.
