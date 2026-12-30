# Checkliste: erster Reproduktionslauf mit DxO PhotoLab

Stand: 2026-12-30. Für einen Agenten, der den Lauf zusammen mit dem Eigentümer durchführt, sobald dieser den PhotoLab-Installer bereitstellt. Grundlage: `docs/bestandsaufnahme/02-dxo-analyse.md` (`02`) und `05-bugzilla-suche-dxo.md` (`05`); Methode und Report-Regeln in `docs/bugreports/ablauf.md`, Kandidaten in `docs/bugreports/kandidaten.md`.

## Kennzeichnung der Aussagen

Alles, was in den Abschnitten „Stolpersteine" und „Kandidaten" über das Verhalten von PhotoLab unter Wine steht, ist **nur aus den Fremd-Repos behauptet** (`rschr/DxO-PhotoLab-Wine`, `dxo-linux`) und **auf diesem System noch nie gesehen**. Die Bestandsaufnahme hat nichts ausgeführt (`02` §9). Die Repos haben mit Wine Staging 11.19 bzw. 11.21 gearbeitet, geprüft wurde nur gegen Wine master 12.0-rc3; ob das Verhalten auf der Wine-Version des Notebooks gleich ist, ist offen (`02` §9). Auch die Zielversion von PhotoLab unterscheidet sich: `dxo-linux` nennt PhotoLab 8, `rschr/DxO-PhotoLab-Wine` 9.13.1 und 10.4; die aktuelle Version ist laut `04` §9 PhotoLab 10 (erschienen 2026-09-01, mindestens 10.3 vorhanden). Behauptungen sind deshalb als Hypothese zu behandeln und im Lauf zu bestätigen oder zu widerlegen.

## Zielsystem

Die Daten des Linux-Notebooks und des Windows-Referenzrechners stehen im Abschnitt „Zielsystem" in `CLAUDE.md`. Vor dem Lauf die Werte ins Laufprotokoll kopieren und um Grafiktreiber-Version und Anzahl der Datenträger ergänzen.

## Grenzen

- Keine Umgehung von Lizenz oder Kopierschutz. Die Online-Aktivierung von DxO (laut `02` §7 über LicenseSpring) bleibt unangetastet. In den Fremd-Repos wurde keine Umgehung gefunden (`02` §7).
- Nichts aus `vstenv`, `dxo-linux` oder `DxO-PhotoLab-Wine` installieren oder ausführen: weder die Installer-Skripte noch Proxy-DLLs, Binärpatches oder Launcher. Sie dienen nur als Lesequelle für die Hypothesen. (Es steht dem Eigentümer frei, diese Projekte für den Alltagsbetrieb separat zu nutzen; das ist nicht Ziel dieses Repos.)
- Clean-Room-Grenzen aus `ablauf.md`, Schritt 7: kein Disassemblieren von Microsoft-Code, kein `+relay` mit nativen Microsoft-Komponenten.
- Die DxO-Modelle und -Dateien nicht auslesen oder weitergeben. `02` §7 weist auf einen Randfall bei `dxo-linux` hin (im Speicher entschlüsselte ONNX-Modelle); dieser Teil wird nicht übernommen.
- Lizenzhinweis: `02` §7 zitiert `dxo-linux`: Das Wine-Präfix zählt als eine Maschine; ein neu gebautes Präfix ändert die Host-ID und belegt einen weiteren Aktivierungsplatz. `rschr/DxO-PhotoLab-Wine` empfiehlt, einen alten Platz im DxO-Konto vorher freizugeben, und nennt die Testversion als ausreichend (README Zeilen 229 und 55, `02` §7). **Daraus folgt: das frische Präfix sparsam neu anlegen, vorzugsweise zuerst mit der Testversion arbeiten und den Aktivierungsplatz im DxO-Konto im Blick behalten.** Das ist eine Quellenaussage, keine geprüfte DxO-Regel.

## 1. Voraussetzungen

1. Die aktuelle Entwicklungsversion von Wine aus dem WineHQ-Paketrepository installieren (`winehq-devel`); Ubuntus eigenes Paket ist zu alt, wine-staging ist kein unverändertes Wine (`ablauf.md` Schritt 2). Ausgabe von `wine --version` ins Laufprotokoll. Zusätzlich festhalten, wie sich die Version zu master 12.0-rc3 verhält, gegen die `02` geprüft hat.
2. Kein `vstenv`, kein `dxo-linux`, kein `DxO-PhotoLab-Wine`, keine Proxy-DLLs, keine DXVK- oder `vkd3d-proton`-Installation ins Präfix. Prüfen: `which vstenv`, die Home-Verzeichnisse und `~/.local` auf Reste dieser Projekte durchsehen.
3. Frisches eigenes `WINEPREFIX` nur für diese Läufe anlegen, z. B. `export WINEPREFIX="$HOME/wine-prefixes/photolab-repro-01"`. Nicht das Standardpräfix `~/.wine` verwenden. Ein neues Präfix pro Versuchsreihe, Nummer im Namen.
4. Den PhotoLab-Installer vom Eigentümer entgegennehmen: genaue Dateiversion, Bezugsquelle und Prüfsumme (`sha256sum`) im Laufprotokoll notieren. Der Installer bleibt außerhalb des Repos.
5. Ordner für Logs und Laufprotokoll außerhalb des Repos anlegen (siehe Abschnitt 2).
6. Systemzustand notieren: Grafikkarte, Treiber, Sitzungstyp (Wayland oder X11), Anzahl der Laufwerke. Dazu liefert `CLAUDE.md` das Zielsystem.

## 2. Logs sichern

- **Kein `logs/` im Repo.** Das Repo ist öffentlich; Logs enthalten Benutzernamen, Pfade und möglicherweise Lizenzdaten (Host-ID, Aktivierungsdaten, Mail-Adresse). Vorschlag: `~/wine-repro-logs/<JJJJ-MM-TT>-photolab-<Nr>/` mit einer Datei je Lauf (`lauf-01-installer.log`, `lauf-02-start.log`, ...) und einer Datei `laufprotokoll.md` (Wine-Version, Prüfsumme, aktive Workarounds, Ergebnis je Lauf).
- Jeden Lauf mit `2>&1 | tee <Datei>` mitschneiden. Der `WINEDEBUG`-Kanal je Kandidat ist nach `kandidaten.md` meist offen; im Zweifel zuerst ohne Zusatzkanäle starten (die Standardmeldungen enthalten die `FIXME`-Zeilen, auf die sich `02` beruft) und Kanäle erst nach dem ersten Befund gemeinsam wählen. Kein `+relay` mit nativen Microsoft-Komponenten.
- **Vor dem Anhängen an einen Report auf private Daten prüfen**: Benutzername im Pfad (z. B. `/home/<name>/`, `C:\users\<name>\`), Rechnername, Mail-Adresse, Lizenz- und Aktivierungsdaten, Host-ID, Tokens und URLs mit Parametern. Nur den relevanten Auszug anhängen und die Schwärzung im Laufprotokoll vermerken.
- Das Laufprotokoll nennt, welche Workarounds bei welchem Lauf aktiv waren (siehe Abschnitt 3).

## 3. Schrittweise Methode

Regel (aus `ablauf.md`): unverändert starten, den ersten Blocker mit Log festhalten, genau einen Workaround zuschalten, nächster Blocker, wieder Log. Pro Workaround ein neuer Eintrag im Laufprotokoll mit Name, Quelle, Ergebnis. Wo ein Workaround ein neues Präfix verlangt (z. B. weil er per `winetricks` ins Präfix schreibt), die Läufe danach auf einem neuen Präfix wiederholen, damit der erste Blocker unverfälscht bleibt.

Die folgende Reihenfolge entspricht der Reihenfolge der Schritte im Installationsskript von `rschr/DxO-PhotoLab-Wine` und den Befunden von `02`. `02` gibt keine gemessene zeitliche Abfolge von Fehlern an; die Reihenfolge ist daher ein Arbeitsvorschlag, kein Befund.

### Lauf 0: unverändert

1. Neues Präfix anlegen (Abschnitt 1, Punkt 3), `wineboot` laufen lassen, Log sichern.
2. PhotoLab-Installer ohne jeden Workaround starten. Ergebnis (Start, Abbruch, Fehlermeldung) und Log festhalten. Das ist der **erste Blocker**; er kann selbst ein Report-Kandidat sein (`ablauf.md`).

### Stolpersteine in der Reihenfolge der Repos

Für jeden Punkt gilt: Nur zuschalten, wenn der vorherige Lauf genau an dieser Stelle scheitert. Quelle jeweils `02` §3, soweit nicht anders vermerkt. **Alles nur Behauptung der Fremd-Repos.**

| Nr. | Stolperstein | Workaround der Fremd-Repos | Report-Tauglichkeit |
|---|---|---|---|
| W1 | Windows-Version: PhotoLab 9 verweigert ältere Builds, PhotoLab 10 braucht für die KI-Masken 24H2 (`02` §4.8) | Windows 11 über Wine-Einstellung wählen; `rschr/DxO-PhotoLab-Wine` trägt zusätzlich Build 26100 / 24H2 in der Registry ein | Versionsangabe ist ein Spoofing (`02` §4.8). Nur als Umgebung offenlegen, kein Report-Gegenstand |
| W2 | .NET 4.8 und VC++ 2022 fehlen im Präfix | `winetricks dotnet48` bzw. direkter Download von VC++ 2022, weil das Winetricks-Verb laut `rschr/DxO-PhotoLab-Wine` scheitert (Nr. 9) | Beides bringt Microsoft-DLLs ins Präfix und verlässt die Standardkonfiguration (`ablauf.md` Schritt 2). Zuerst mit Wine Mono laufen lassen; woran PhotoLab dort scheitert, ist der Befund. Befunde hinter dieser Grenze nur anwendungsunabhängig oder mit Offenlegung melden |
| W3 | WebView2 (DxO Hub) | WebView2 installieren; der DxO Hub kann trotzdem leer bleiben (README Zeile 27 des Repos) | offen |
| W4 | PhotoLab-MSI scheitert an zwei Aktionen (`CheckWindowsAppSDKRuntime`, `SetIsWebView2RuntimeRequired`) (Nr. 11) | `rschr/DxO-PhotoLab-Wine` setzt per `msidb` beide Bedingungen auf 0; die Ursache der Fehler ist nicht untersucht | möglicher Report-Kandidat; Ursache erst aus dem eigenen Log ableiten (offen) |
| W5 | `concrt140`: Bilder bleiben auf „Loading, please wait..." (Nr. 10) | Override `native,builtin` für `concrt140` | Kandidat 4 (L5). Der Override ist kein zulässiger Workaround für den Report |
| W6 | Start: Dialog „ICC profile is invalid" bei jedem Start (Nr. 2, 19) | Proxy-DLL oder Byte-Patch an `mscms.dll` | Kandidat 3 (L2). Workaround nicht zuschalten |
| W7 | GPU: PhotoLab erkennt keine GPU, nur CPU, kein OpenCL (Nr. 12) | Byte-Patch an einer Kopie von `dxcore.dll` | Kandidat 5 (L3). Workaround nicht zuschalten |
| W8 | WPF-Menüs und Popups werden schwarz (Nr. 16, L7) | WPF-Hardwarebeschleunigung abschalten (`DisableHWAcceleration=1`); `dxo-linux` geht entgegengesetzt vor (DXVK plus `d3d9`-Proxy) (`02` §4.3, §4.9) | nicht geprüft (`02` §9); separate Reproduktion ohne DxO wäre nötig |
| W9 | DeepPRIME-Render scheitert mit `0x80004001` (Nr. 1) | WinML abschalten über `UseWindowsMLAccelerationWhenAvailable=False` in der Benutzerkonfiguration (Nr. 15) | Kandidat 2 (L1). Dieser Schalter ändert nur die Konfiguration der Anwendung; für den Report den Lauf ohne ihn dokumentieren |
| W10 | Export hängt bei gültigem Kerberos-Ticket (`SEC_E_BUFFER_TOO_SMALL`) (L8) | Umgebungsvariable `KRB5CCNAME` auf eine nicht vorhandene Datei | nicht geprüft; nicht Teil der ersten Runde |
| W11 | Beenden: Absturz, weil der Export `UnregisterApplicationRecoveryCallback` fehlt (Nr. 17) | IL-Patch an `Microsoft.WindowsAPICodePack.dll` | Kandidat 1 (L4). Workaround nicht zuschalten; die DxO-DLL darf nicht verändert werden |
| W12 | Per-Monitor-DPI: Wine meldet 96 dpi je Monitor (L9) | Binärpatch am Manifest der DxO-EXE | nicht Teil der ersten Runde (große Aufgabe, `02` §5) |
| W13 | Host-ID ändert sich bei mehreren Datenträgern, Neuaktivierung nötig (L6) | Skript `pin-disk.py` (Aufruf von `busctl` vor dem Start) | nicht Teil der ersten Runde; verlangt ein System mit zwei Datenträgern und ist unreproduziert (`02` §4.7). Aktivierung nicht anfassen |

Zuschalten, Lauf, Log; einer nach dem anderen. Die Workarounds W5, W6, W7, W11 und W12 ändern oder ersetzen Wine-eigene oder DxO-eigene DLLs bzw. Dateien und werden **nicht** zugeschaltet. W9 ist nur ein Konfigurationsschalter der Anwendung und darf erst nach einem dokumentierten Lauf ohne ihn gesetzt werden. Scheitert PhotoLab an einem nicht zugeschalteten Punkt, ist das das Ergebnis des Laufs und der Report-Kandidat, nicht ein Anlass zum Umgehen. Der Lauf endet dann bei diesem Blocker.

Das ist gewollt: Ob PhotoLab ohne diese Eingriffe überhaupt bis zu den späten Lücken kommt, ist die Kernfrage des ersten Laufs (`ablauf.md`, Abschnitt „Schrittweises Vorgehen"). Lässt sich ein später Kandidat auf unverändertem Wine nicht erreichen, wird er entweder mit einem eigenen kleinen Testprogramm anwendungsunabhängig belegt (`02` §5 nennt für L1, L2, L4 und L5 die Prüfbarkeit ohne Anwendung; das Testprogramm wird nicht eingereicht) oder zurückgestellt.

## 4. Prüfschritte je Kandidat

Jeweils nach dem Lauf, in dem der Punkt erreichbar ist. Ergebnis jeweils im Laufprotokoll: erreicht (ja/nein), Symptom beobachtet (ja/nein), Logzeile, aktive Workarounds.

1. **Kandidat 1, L4 (`UnregisterApplicationRecoveryCallback`)**
   1. PhotoLab regulär beenden (Fenster schließen, Menü „Beenden").
   2. Beobachten: Absturz, Hang oder sauberes Ende. Die Fremd-Repos beschreiben Absturz (`rschr/DxO-PhotoLab-Wine`) und Hang (`dxo-linux`), ob es dasselbe Symptom ist, ist offen (`02` §4.6).
   3. Im Log nach der Fehlermeldung zum fehlenden Export suchen; Kanal und Zeile offen. Nur wenn die Meldung den fehlenden Export belegt, gilt L4 als reproduziert; bei einem Hang ohne diese Meldung eigenen Kandidaten L11 prüfen und nicht mit L4 vermischen.
   4. Optional: kleines eigenes Testprogramm, das den Export in `kernel32.dll` auflöst (nicht einreichen).
2. **Kandidat 2, L1 (`RandomAccessStreamReference::CreateFromStream`)**
   1. Eine RAW-Datei öffnen (vom Eigentümer bereitgestellt) und DeepPRIME aktivieren.
   2. Vorschau oder Export auslösen.
   3. Erwartet laut Behauptung: Fehler „HResult error (0x80004001): Not implemented" in `DeepRaw2RGB`. Log nach `0x80004001` und der `FIXME`-Zeile zu `RandomAccessStreamReference` durchsuchen.
   4. Ohne GPU-Erkennung (L3) kann PhotoLab in den CPU-Pfad fallen, der die WinRT-Stream-Schnittstelle vielleicht nicht nutzt. Ob dann L1 erreichbar ist, ist offen; ggf. mit „Use CPU only" und der Standardeinstellung gegenüberstellen.
3. **Kandidat 3, L2 (`mscms` `Wcs*`)**
   1. Beim Start des Programms auf den Dialog „ICC profile is invalid" achten, bei jedem Start.
   2. Log nach `FIXME`-Zeilen aus `mscms` durchsuchen. Meldung und Zeitpunkt festhalten.
   3. Windows-Referenz wird erst gebraucht, wenn der Report ein Soll für Dateiname oder Pfad nennen soll (`kandidaten.md`).
4. **Kandidat 4, L5 (`concrt140`)**
   1. Einen Ordner oder ein Bild öffnen und prüfen, ob die Anzeige auf „Loading, please wait..." stehen bleibt.
   2. Im Log nach Hinweisen auf `concrt140` suchen (Kanal offen).
   3. Ohne Override durchführen; keine native `concrt140.dll` ins Präfix kopieren.
5. **Kandidat 5, L3 (`dxcore`, Kommentar zu Bug 58192)**
   1. In den Einstellungen für die KI-Beschleunigung prüfen, welche Geräte PhotoLab anbietet und ob OpenCL verfügbar ist.
   2. Im Log nach `FIXME`-Zeilen aus `dxcore` suchen.
   3. Beachten: Ob `dxcore` die alleinige Ursache für „nur CPU" ist, ist Repo-Behauptung (`02` §4.5). Der Kommentar zu Bug 58192 nennt nur die beobachtbaren Fakten.

## 5. Abschluss des Laufs

1. Laufprotokoll vervollständigen: Wine-Version, PhotoLab-Version, aktive Workarounds je Lauf, Ergebnisse je Kandidat.
2. Logs auf private Daten prüfen (Abschnitt 2), relevante Auszüge ablegen.
3. Pro reproduziertem Kandidat einen Entwurf nach der Vorlage in `ablauf.md` schreiben. Der Eigentümer prüft und reicht selbst ein.
4. `kandidaten.md` aktualisieren: Status je Kandidat (z. B. „reproduziert", „nicht erreichbar", „eingereicht als Bug <Nr.>"). Im Repo keine Logs ablegen.
5. Haltepunkt: erst die erste Runde einreichen, dann einige Wochen auf Reaktionen warten, dann über weitere Reports (auch vstenv-Lücken) entscheiden.
