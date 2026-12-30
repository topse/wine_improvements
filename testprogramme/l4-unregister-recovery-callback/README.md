# L4: `kernel32!UnregisterApplicationRecoveryCallback`

Testprogramme zum Kandidaten 1 in `docs/bugreports/kandidaten.md`. KI-geschrieben; sie bleiben im Repo und werden nicht eingereicht.

- `l4-export.c`: fragt per `GetProcAddress`, ob `kernel32.dll` die Funktion exportiert. Ist sie vorhanden, ruft es sie in drei Lagen auf (ohne Registrierung, nach `RegisterApplicationRecoveryCallback`, ein zweites Mal) und gibt je den `HRESULT` aus. Läuft unter Wine und unter Windows.
- `l4-import.c`: ruft die Funktion über die Importtabelle auf, wie ein gewöhnliches Programm. Zeigt Wines Meldung beim echten Aufruf.

## Bauen

Braucht `gcc-mingw-w64-x86-64`.

```bash
make
```

## Ausführen

Mit `winehq-devel` und einem frischen Präfix (`docs/bugreports/ablauf.md`, Schritt 2). Das Log gehört nach außerhalb des Repos.

```bash
export WINEPREFIX="$HOME/wine-prefixes/api-tests-01"
wine --version
wine l4-export.exe
wine l4-import.exe
```
