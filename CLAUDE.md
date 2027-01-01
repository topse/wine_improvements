# wine_improvements

Ziel: Wine durch **qualifizierte Bugreports** zu kleinen Verbesserungen verhelfen, ausgehend von den Lücken, die Cubase und DxO PhotoLab betreffen. Ein qualifizierter Bugreport belegt einen einzelnen Fehler mit einem eigenen Reproduktionslauf auf unverändertem aktuellem Wine.

Der Eigentümer (Tobias) reicht jeden Report selbst über sein Bugzilla-Konto ein. Du lieferst Anleitung, Logauswertung und Entwürfe; alles, was dieses Repo an Wine weitergibt, ist Text. Begründung und verworfene Alternativen: `docs/adr/0001-beitrag-nur-ueber-bugreports.md`.

> **PFLICHT VOR JEDEM BUGREPORT:** Erst die Checkliste „Pflicht vor jedem Report: die Regeln von WineHQ" in `docs/bugreports/ablauf.md` Punkt für Punkt abarbeiten (Schreibregeln, häufigste Bugs, bekannte Probleme, Dubletten, Regressionstest bei Regressionen), dann das Bugzilla-Formular ausfüllen. Nenne Tobias Ergebnis und Abweichungen, bevor er abschickt.

> **STOPP – NIEMALS LOG-INHALT IN DIE DESCRIPTION ODER IN EINEN KOMMENTAR.** Keine Logzeile, keine Wine-Meldung (`wine: …`, `fixme:`, `err:`), kein Backtrace, auch keine einzelne Zeile und kein Ausschnitt. Das Ergebnis steht im Text in eigenen Worten, die vollständige Terminalausgabe kommt als Anhang (`text/plain`). Bugzilla verlangt das direkt am Eingabefeld, und Tobias wurde für eingefügte Logzeilen schon heftig angefahren. Prüfe Entwurf und ausgefülltes Formular darauf, bevor Tobias abschickt.

## Wiedervorlage: ab 2027-01-29 die Tickets prüfen

Kommt ab dem **2027-01-29** ein Prompt in diesem Repo, egal zu welchem Thema, dann prüfe zuerst die Tickets und berichte Tobias kurz das Ergebnis. Vorher nur, wenn Tobias danach fragt.

1. **Bug 58192 (L3)** samt Merge Requests 12199 und 11433: Was hat sich seit dem 2027-01-01 getan, und was fehlt noch? Bedingungen für einen Kommentar: `docs/bugreports/kandidaten.md`, Kandidat 5.
2. **Unsere Reports 61157, 61158, 61159 und 61172**: neue Kommentare, Statuswechsel, Rückfragen?
3. Nur lesen: `https://bugs.winehq.org/rest/bug/<Nummer>` und `/comment` mit `curl` (Python-urllib bekommt 403). Nicht kommentieren und nicht nachfragen, wann etwas behoben wird. Auf eine Rückfrage eine Antwort entwerfen, die Tobias selbst abschickt.
4. Danach Befund in `docs/bugreports/kandidaten.md` eintragen und hier das nächste Prüfdatum setzen oder den Abschnitt entfernen.

## Stand (2027-01-01)

Die Bestandsaufnahme ist abgeschlossen, das Ziel entschieden. `winehq-devel` 12.0-rc3 ist auf diesem Rechner installiert. L4 ist mit einem Testprogramm reproduziert und als Bug 61157 eingereicht. Ein PhotoLab- oder Cubase-Lauf hat noch nicht stattgefunden: Jede Aussage über PhotoLab oder Cubase unter Wine stammt bisher aus fremden Repos, nicht von diesem System.

L2 ist unter Wine und Windows gemessen und als Bugs 61158 und 61159 eingereicht. L1 bekommt keinen Report, weil Wine-Merge-Request 12966 die Lücke bereits schließt. L5 ist reproduziert und als Bug 61172 eingereicht. L3 ist zurückgestellt, weil Wine selbst daran arbeitet. Damit ist die erste Runde abgeschlossen; es gilt der Haltepunkt (Reaktionen abwarten). Tobias hat am 2026-12-30 entschieden, die Lücken zuerst anwendungsunabhängig zu belegen: PhotoLab braucht laut den Fremd-Repos .NET 4.8 und die VC++-Laufzeit von Microsoft und kommt in der Standardkonfiguration vermutlich nicht bis zu den späten Lücken. Der PhotoLab-Lauf bleibt möglich, ist aber nicht mehr der erste Schritt.

## Testprogramme je Kandidat

1. Je Kandidat ein Ordner unter `testprogramme/` mit einem kleinen Windows-Programm, das nur die betroffene Funktion aufruft und Rückgabewert, Ausgabeparameter und `GetLastError` ausgibt. Gebaut wird hier mit `x86_64-w64-mingw32-gcc`.
2. Du führst es unter `winehq-devel` in einem frischen Präfix ohne Overrides aus, Logs nach `~/wine-repro-logs/`; zeigt es den Fehler nicht, ist die Behauptung der Fremd-Repos überholt und der Kandidat entfällt.
3. Ist das Soll unklar, führt Tobias dasselbe Programm auf dem Windows-Rechner aus.
4. Befund in `docs/bugreports/kandidaten.md` festhalten, dann der Entwurf nach `docs/bugreports/ablauf.md`.
5. Der Report nennt PhotoLab nur als Angabe der Fremd-Repos, nicht als eigene Beobachtung, solange kein eigener PhotoLab-Lauf die Lücke erreicht hat.

Vor jedem neuen Testprogramm Bugzilla **und** die Merge Requests durchsuchen (`docs/bugreports/ablauf.md`, Schritt 1).

Zurückgestellt: L3 (Bug 58192). Ab 2027-01-29 wieder prüfen (Abschnitt „Wiedervorlage"), bis dahin nicht kommentieren; Bedingungen in `docs/bugreports/kandidaten.md`, Kandidat 5.

## Wenn du auf dem Windows-Rechner läufst

Erkennbar am Betriebssystem und an Sätzen wie „Mach den Test zu Ende" oder „Mach deinen Teil des Tests". Lies `docs/bugreports/uebergabe-windows.md` vollständig und erledige den dort offenen Auftrag bis einschließlich Report-Entwurf, Einreichung mit Tobias und Push.

## Wenn Tobias das PhotoLab-Setup bereitstellt

Erkennbar an Sätzen wie „Hier ist das Setup von DxO, lass uns den Test machen".

1. Lies `docs/bugreports/dxo-reproduktionslauf.md` und `docs/bugreports/kandidaten.md` vollständig.
2. Arbeite die Checkliste Schritt für Schritt mit Tobias ab. Er führt Installer und Programm aus; du gibst je einen Schritt vor, wertest das Log aus und bestimmst den nächsten.
3. Gehe **schälend** vor: unverändertes Wine starten, den ersten Blocker mit Log sichern, dann genau einen Workaround zuschalten, um den nächsten Blocker zu erreichen. Jeder Blocker ist ein Report-Kandidat; notiere zu jedem, welche Workarounds aktiv waren.
4. Halte nach jedem Blocker den Befund in `docs/bugreports/kandidaten.md` fest (Status, Wine-Version, Logzeile).
5. Fertig ist der Lauf, wenn jeder Kandidat der Liste den Status „reproduziert", „nicht reproduzierbar" oder „nicht erreicht, weil …" trägt.

Danach folgen die Report-Entwürfe nach `docs/bugreports/ablauf.md`, je eine Datei pro Report unter `docs/bugreports/entwuerfe/`.

## Regeln für Reports

Der vollständige Ablauf steht in `docs/bugreports/ablauf.md`. Was immer gilt:

- **Unverändertes Wine**: aktuelle Entwicklungsversion aus dem WineHQ-Paketrepository (`winehq-devel`), frisches eigenes `WINEPREFIX` nur für diese Läufe, getrennt von vstenv, dxo-linux und DxO-PhotoLab-Wine. Das Präfix bleibt frei von Microsoft-DLLs: Wine Mono statt `winetricks dotnet48`.
- **Knapp**: Symptom, Anwendung mit Version, Schritte, eigenes Konsolenlog, Wine-Version. Wine-Entwickler lesen lange KI-Analysen als Zeitverschwendung (`docs/bestandsaufnahme/06-ki-in-bugreports.md`).
- **Nur Text**: Schritte und Messergebnisse in Worten. Testprogramme dürfen hier KI-geschrieben entstehen und bleiben im Repo.
- **Verhaltensreports als Tabelle**: Funktionsprototyp aus der öffentlichen Microsoft-Dokumentation, darunter eine Tabelle mit je einer Zeile pro Aufruf: Eingabewerte und Vorbedingungen, Ergebnis unter Windows, Ergebnis unter Wine (Rückgabewert, Ausgabeparameter, `GetLastError`). Dazu Windows-Version mit Build-Nummer und Wine-Version. Fragt ein Wine-Entwickler nach dem Quelltext, bekommt er ihn mit dem Hinweis auf die KI-Herkunft.
- **Kein Markdown in Bugzilla**: Es zeigt nur reinen Text in Festbreitenschrift. Tabellen mit Leerzeichen ausrichten, höchstens 79 Zeichen je Zeile; Vorlage in `docs/bugreports/ablauf.md`.
- **Offenlegung**: ein Satz zur KI-Unterstützung in jedem Report.
- **Clean Room**: Erkenntnisse stammen aus Wines Quelltext, aus Logs und aus dem beobachteten Verhalten von Windows. Disassemblierter Microsoft-Code, ReactOS-Quelltext und `+relay` mit nativen Microsoft-DLLs sind als Quelle ausgeschlossen; das gilt auch für die Ghidra-Werkzeuge dieser Umgebung.
- **Lizenzmechanismen** der Programme bleiben unangetastet.
- **Logs liegen außerhalb des Repos** (es ist öffentlich); vor dem Anhängen an einen Report auf Benutzernamen, Pfade und Lizenzdaten prüfen.

## Reihenfolge und Haltepunkt

1. DxO-Lücken zuerst.
2. Dann einige Wochen die Reaktion der Wine-Entwickler abwarten. Erst danach entscheidet Tobias, ob weitere Reports folgen.
3. Lücken aus vstenv erst nach einer Dubletten-Prüfung: Der vstenv-Autor meldet offenbar selbst bei WineHQ.

## Zielsystem

- Dieses Notebook ist das Linux-Testsystem: Ubuntu 26.10, KDE auf Wayland, Intel Core i5-1135G7 mit Iris-Xe-Grafik, 15 GB RAM. Ohne dedizierte GPU ist GPU-beschleunigtes DeepPRIME hier kein sinnvoller Testgegenstand.
- Ubuntus eigenes Wine-Paket ist 10.0 und für Reports zu alt.
- Das WineHQ-Paketrepository führt Ubuntu 26.10 (`stonking`) nur für `amd64`; `winehq-devel` stand dort am 2026-12-30 bei 12.0-rc3.
- Windows-Referenzmessungen laufen auf einem separaten Windows-Rechner von Tobias. Eine Linux-VM dort taugt für reine API-Tests; Programmläufe brauchen die Grafikpfade dieses Notebooks.
- Lizenzen: Cubase bis Version 15 (16 folgt), DxO PhotoLab in aktueller Version.
- Die Allen & Heath SQ-5 und der Betrieb von Cubase sind geparkt: `docs/hintergrund.md`.

## Wo was steht

- `docs/bugreports/ablauf.md`: bevor du einen Report entwirfst oder einen Reproduktionslauf planst.
- `docs/bugreports/kandidaten.md`: die priorisierte Liste mit Status; einzige Stelle für den Stand je Kandidat.
- `docs/bugreports/dxo-reproduktionslauf.md`: Checkliste für den PhotoLab-Lauf.
- `docs/bugreports/uebergabe-windows.md`: Aufträge für den Agenten auf dem Windows-Rechner (zurzeit keiner offen).
- `testprogramme/`: KI-geschriebene Testprogramme, je Kandidat ein Ordner mit eigener `README.md`.
- `docs/bestandsaufnahme/`: die geprüften Fakten vom 2026-12-30 (vstenv-Patches, DxO-Projekte, Steinberg und Audio, Wine-Regeln, Bugzilla). Lies den passenden Bericht, bevor du etwas über Wine, vstenv oder die DxO-Projekte behauptest; `README.md` dort ist das Inhaltsverzeichnis.
- `docs/hintergrund.md`: Ursprungsidee, warum sie verworfen wurde, und geparkte Themen.

## Arbeitsweise

- Sprache: Deutsch, in Dateien und im Gespräch.
- Subagenten: Opus für Entscheidungen und Planung, Sonnet für Umsetzung und Recherche; bei Reviews nach eigenem Ermessen.
- Git: solange das Projekt in der Konzeptionsphase ist, direkt auf `main`. Ein Commit schließt den Push ein.
- Die Bestandsaufnahme ist eine Momentaufnahme (Wine 12.0-rc3, vstenv `c216a936`). Prüfe Versionsstände neu, bevor ein Report darauf baut.

## Agent skills

### Issue tracker

Issues and specs live as GitHub issues in `topse/wine_improvements` (public), via the `gh` CLI. See `docs/agents/issue-tracker.md`.

### Triage labels

The five default triage labels: `needs-triage`, `needs-info`, `ready-for-agent`, `ready-for-human`, `wontfix`. See `docs/agents/triage-labels.md`.

### Domain docs

Single-context: one `GLOSSARY.md` and `docs/adr/` at the repo root. See `docs/agents/domain.md`.
