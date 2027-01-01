# L5: `concrt140` `_Concurrent_queue_iterator_base_v4`

Testprogramm zu Kandidat 4 in `docs/bugreports/kandidaten.md`. KI-geschrieben; es bleibt im Repo und wird nicht eingereicht oder in Reports verlinkt.

`l5-iterator.c` legt mit den Funktionen aus `concrt140.dll` eine leere Queue an (Gegenprobe) und ruft dann genau eine Iterator-Funktion auf: `ctor` (Vorgabe), `dtor`, `advance` oder `assign`. Die letzten drei laufen nur unter Wine. MSVC ist nicht nötig, weil die Funktionen über `GetProcAddress` geladen werden.

Bauen mit `make` (Paket `gcc-mingw-w64-x86-64`), ausführen mit:

```bash
wine l5-iterator.exe ctor
```

Auf einem Desktop wartet Wine danach im Absturzdialog auf einen Klick. Mit dem Registry-Wert `HKCU\Software\Wine\WineDbg\ShowCrashDialog` = 0 (DWORD) endet das Programm sofort; danach den Wert wieder löschen.
