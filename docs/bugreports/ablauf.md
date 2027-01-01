# Ablauf für einen qualifizierten Wine-Bugreport

Stand: 2026-12-30. Der Ablauf gilt für jeden Report aus diesem Repo. Er stützt sich auf `docs/bestandsaufnahme/06-ki-in-bugreports.md` (im Folgenden `06`) und die Wine-Regeln in `04-externe-fakten.md` (`04`). Fundstellen stehen in Klammern.

## Rahmen

- Der Eigentümer reicht jeden Report selbst unter seinem Namen über sein Bugzilla-Konto bei https://bugs.winehq.org ein. Der Agent schreibt nur den Entwurf.
- Der Report enthält einen Satz zur KI-Unterstützung (Schritt 8). KI-gestützte Reports sind erlaubt und gängige Praxis; die LLM-Regel gilt nur für Code im Wine-Quellbaum (`06` Kurzantwort, §1).
- Kein eigener Code für Wine, kein Patch im Anhang, kein Link auf KI-geschriebenen Code (`04` §1, `06` Folgerung 5).
- Die Aufnahme ist unterschiedlich: Der Projektleiter hält solche Reports für nützlich, einzelne Kernentwickler lehnen KI-Inhalte ab und reagieren auf lange KI-Analysen gereizt (`06` §2, §3). Deshalb: knapp und belegt.

## Pflicht vor jedem Report: die Regeln von WineHQ

Das Bugzilla-Formular nennt unter „When reporting a bug" fünf Punkte. Jeder wird **vor dem Ausfüllen des Formulars** für genau diesen Report geprüft; Ergebnis und Abweichungen bekommt Tobias genannt, bevor er abschickt. Die Seiten neu lesen, wenn der Stand hier (2027-01-01) älter als einige Wochen ist.

- [ ] **Schreibregeln** gelesen und eingehalten: https://gitlab.winehq.org/wine/wine/-/wikis/Bugs und https://bugs.winehq.org/page.cgi?id=bug-writing.html
  - Titel nennt Symptom und, falls ein Programm betroffen war, dessen Name und Version; Richtwert 60 Zeichen.
  - **Keine Logzeile und kein Backtrace im Text, auch keine einzelne.** Das Formular verlangt es ausdrücklich („Please do not PASTE logs and back traces (create an attachment below, instead)"), und Tobias wurde dafür schon einmal scharf kritisiert. Im Text das Ergebnis in eigenen Worten beschreiben, die vollständige Terminalausgabe als `text/plain` **anhängen**.
  - Tatsache und Vermutung trennen: Was nicht selbst getestet ist, steht ausdrücklich als ungetestet da.
  - Download-Link zum betroffenen Programm, wenn es einen gibt; Severity höchstens `normal`.
- [ ] **Häufigste Bugs** durchgesehen: https://bugs.winehq.org/duplicates.cgi
- [ ] **Bekannte Probleme** durchgesehen: https://gitlab.winehq.org/wine/wine/-/wikis/Known-Issues
- [ ] **Dubletten** gesucht (Schritt 1). In der AppDB (https://appdb.winehq.org) sucht Tobias selbst, weil sie für automatische Abrufe gesperrt ist.
- [ ] **Regressionstest** nur, wenn die Funktion in einer früheren Wine-Version ging: https://gitlab.winehq.org/wine/wine/-/wikis/Regression-Testing. Bei nie umgesetzten Funktionen entfällt er.

Nach dem Einreichen erwartet WineHQ, dass der Melder den Fehler alle 3 bis 6 Monate mit einer neueren Wine-Version prüft und das Ergebnis kommentiert.

## Schritte

1. **Bugzilla vorab durchsuchen.** Mit der REST-Suche, z. B. `https://bugs.winehq.org/rest/bug?quicksearch=ALL <Begriff>`, nach Funktionsnamen und Klassennamen (so wurde in `05` gesucht). Treffer lesen, bevor etwas geschrieben wird. Gibt es einen passenden offenen Eintrag, wird dort ein Kommentar mit Belegen ergänzt statt neu gemeldet (Beispiel `dxcore`: Bug 58192, `05`). Gibt es nur geschlossene Einträge (`CLOSED FIXED`), prüfen, ob sie dieselbe Funktion betrafen oder nur die Klasse angelegt haben (Beispiel Bug 56106, `05`). Bei Lücken aus vstenv zusätzlich prüfen, ob der vstenv-Autor den Fehler bereits selbst meldet (`01` §5.1, `docs/hintergrund.md`).
   Zwei Suchen gehören immer dazu, und zwar **bevor** ein Testprogramm entsteht: (a) offene und gemergte Merge Requests, z. B. `https://gitlab.winehq.org/api/v4/projects/wine%2Fwine/merge_requests?scope=all&state=all&search=<Begriff>`, nach Funktion, Klasse und DLL; (b) Bugzilla nach Programmen mit demselben Symptom, nicht nur nach dem Funktionsnamen. Beispiel L1: Die Funktionssuche fand nichts, aber ein Merge Request implementierte die Lücke bereits und verwies auf zwei Bugs, die nach Adobe-Programmen benannt sind.
2. **Auf unverändertem aktuellem Wine reproduzieren.** Maßgeblich ist die Wiki-Seite „Bugs" (https://gitlab.winehq.org/wine/wine/-/wikis/Bugs, gelesen 2026-12-30). Ein Fehler ist danach meldbar, wenn Wine ein Programm anders ausführt als Windows „with the default Wine configuration (i.e. no dlls from Windows, or `DllOverrides` set)", getestet mit der „latest *development* version of Wine (not stable)" und einem „clean Wine directory". Daraus folgt:
   - Die aktuelle Entwicklungsversion aus dem WineHQ-Paketrepository (`winehq-devel`), nicht Ubuntus Paket und nicht wine-staging. Wer staging nutzt, muss es laut Wiki im Report angeben.
   - Ein frisches eigenes `WINEPREFIX`, ohne DLL-Overrides, ohne vstenv, ohne Proxy-DLLs oder Binärpatches aus den DxO-Projekten.
   - **Keine DLLs von Microsoft im Präfix.** `winetricks dotnet48` und die VC++-Laufzeit installieren Microsoft-DLLs; ein Lauf damit ist keine Standardkonfiguration mehr. Zuerst mit dem zu Wine gehörenden Wine Mono testen.
   - Wine-Version, Distribution und Datum festhalten.
3. **Ein Fehler pro Report.** Mehrere Symptome werden getrennt gemeldet. Der Fall Bug 60397 zeigt, dass ein zusammengefasster Report abgewiesen und erst nach Aufteilung in Einzelfehler und mit Windows-Messungen angenommen wurde (`06` §4).
4. **Knapp schreiben.** Der Report enthält nur: Symptom, Anwendung mit Version, Schritte zur Reproduktion, eigenes Konsolenlog (vollständig und nur als Anhang), Wine-Version, Distribution (`06` Folgerung 2). Keine langen Ursachenanalysen: Sie werden als „verbose" und fehleranfällig gelesen („This one is valid but really didn't need to be more than a single sentence", Zeb Figura, Bug 60316 Kommentar 5; „better to just report the bug symptoms and reproduction instructions", Bug 60820 Kommentar 1; beide `06` §3). Eine Lösungsrichtung höchstens in einem Satz, und nur wenn sie belegt ist.
5. **Eigenes Log, aus eigenem Lauf.** Nicht aus den Fremd-Repos übernehmen. Vor dem Anhängen auf private Daten prüfen (siehe `docs/bugreports/dxo-reproduktionslauf.md`, Abschnitt Logs).
6. **Windows-Referenzmessung nur, wenn das Soll-Verhalten unklar ist.** Fehlt eine Funktion ganz oder gibt sie `E_NOTIMPL` zurück, ist das Soll meist klar und eine Messung nicht nötig. Unklar ist es z. B. bei Rückgabewerten, Formaten oder Content-Types (in `02` §4.1 und §4.2 für `RandomAccessStreamReference` und `Wcs*` ausdrücklich so vermerkt). Dann misst der Eigentümer auf seinem Windows-Rechner; ein Testprogramm darf KI-geschrieben sein, wird aber weder eingereicht noch verlinkt. Der Report nennt den Funktionsprototyp aus der öffentlichen Microsoft-Dokumentation und darunter eine Tabelle mit einer Zeile je Aufruf: Eingabewerte und Vorbedingungen (etwa Puffergröße oder ein vorher gesetzter Fehlercode), Ergebnis unter Windows, Ergebnis unter Wine (Rückgabewert, Ausgabeparameter, `GetLastError`). Dazu die Windows-Version mit Build-Nummer und ein Satz, dass die Werte mit einem kleinen Testprogramm ermittelt wurden. Fragt ein Wine-Entwickler nach dem Quelltext, bekommt er ihn mit dem Hinweis auf die KI-Herkunft. Der Fall Bug 60397 zeigt, dass Windows-Messungen überzeugen (`06` §4, Folgerung 4). Eine Linux-VM auf dem Windows-Rechner dient nur für reine API-Tests.
7. **Clean-Room-Grenzen einhalten** (`04` §1, Wiki „Clean Room Guidelines"):
   - Kein Disassemblieren von Microsoft-Code („Don't disassemble Microsoft code"), also auch kein Ghidra auf Microsoft-DLLs.
   - Kein Quellcode von Microsoft und kein ReactOS-Code („Don't look at ReactOS code either").
   - Kein `+relay` mit nativen Microsoft-Komponenten, keine Debug-Symbole von Microsoft-Code.
   - Keine Testprogramme, die interne Tabellen ausgeben.
   - Messungen unter Windows beschränken sich auf das öffentlich beobachtbare Verhalten der dokumentierten API.
8. **Offenlegung in einem Satz**, z. B.: „This report was drafted with the help of an AI assistant; the reproduction and logs are from my own runs." Der Report selbst wird auf Englisch entworfen (alle in `06` zitierten Bugzilla-Kommentare sind englisch); das Repo bleibt deutsch. Der Satz enthält keinen Code und keinen Link auf KI-Code.
9. **Vor dem Einreichen prüfen:** Ist die Lücke auf dem Wine-Stand des Laufs noch vorhanden? Die Bestandsaufnahme prüfte nur gegen master `12.0-rc3` (`02` §9). Zeitpunkt beachten: Bis zum Stable-Release 12.0 sind laut `04` §2 nur Regressionen und Bugfixes realistisch, neue Funktionen und Stubs eher nach dem Freeze (Heuristik, keine belegten Freeze-Daten).
10. **Nach dem Einreichen** Nummer und Datum im Eintrag des Kandidaten in `docs/bugreports/kandidaten.md` vermerken. Reaktionen abwarten; erst nach der ersten Runde und einigen Wochen Wartezeit entscheiden, ob weitere Reports folgen.

## Schrittweises Vorgehen bei PhotoLab

PhotoLab lässt sich auf unverändertem Wine vermutlich nicht bis zu den späten Lücken bringen. Beide DxO-Projekte brauchen schon für Installation und Start Eingriffe: einen privaten Wine-Staging-Build, Winetricks-Pakete (.NET 4.8, VC++-Laufzeit), WebView2, gefälschte Windows-Versionsangaben in der Registry, Änderungen am MSI-Installer und an DxO-DLLs (`02` §3 Nr. 7, 9, 11, 13, 14, 22; §4.8). Das alles ist laut `02` nur von den Repos behauptet und nicht auf dem Zielsystem gesehen. Deshalb gilt:

1. **Unverändert starten.** Installer und Programm auf dem Wine-Stand aus Schritt 2, ohne jeden Workaround. Den **ersten Blocker** mit Log festhalten. Der erste Blocker ist selbst ein Report-Kandidat, sofern er auf eine Wine-Lücke zurückgeht und nicht auf eine fehlende Laufzeit, die jeder Windows-Nutzer ohnehin installieren müsste.
2. **Genau einen Workaround zuschalten**, der diesen Blocker laut `02` behebt, und nur diesen. Danach nächster Lauf, nächster Blocker, wieder Log.
3. **Jeden Workaround protokollieren**: Name, Quelle (Fundstelle in `02`), Zeitpunkt, Ergebnis.
4. **Im Report offenlegen, welche Workarounds aktiv waren.** Ein Report über eine späte Lücke (z. B. beim Beenden) nennt alle bis dahin zugeschalteten Workarounds. Workarounds, die Wine-eigene DLLs patchen oder ersetzen (Proxy-DLLs, Binärpatches an `dxcore.dll` oder `mscms.dll`), sind für einen Report tabu: Sie würden gerade die gesuchte Lücke verdecken.
5. **Zulässige Workarounds** sind solche, die nur die Umgebung der Anwendung vorbereiten, ohne Microsoft-DLLs ins Präfix zu bringen, etwa eine Windows-Versionsangabe über `winecfg`. Die Windows-Version über die Registry auf einen höheren Build zu setzen, ist laut `02` §4.8 ein Spoofing der Versionsangabe; sie wird wie jeder Workaround offengelegt.
6. **Microsoft-Laufzeiten sind die Grenze der Standardkonfiguration.** Kommt PhotoLab mit Wine Mono nicht weiter, ist genau das der Befund dieses Laufs. Wird danach `dotnet48` oder die VC++-Laufzeit installiert, um spätere Lücken zu erreichen, gilt jeder Befund dahinter nur als Hinweis: Für einen Report wird die Lücke dann anwendungsunabhängig belegt (Schritt 6 oben) oder der Report legt die Microsoft-Laufzeit ausdrücklich offen.

Der konkrete Ablauf für PhotoLab steht in `docs/bugreports/dxo-reproduktionslauf.md`.

## Report-Vorlage

```text
Title: <component>: <function/class> <symptom in one sentence>

Symptom: <one or two sentences>
Application: <name, version, where to get it>
Wine: <version>, <distribution>, clean prefix, no overrides, no native DLLs
Active workarounds: <none | list>
Steps: <numbered, short>
Log: <attached, checked for private data>
Windows reference: <not needed | prototype and table, Windows version with build number>
Note: This report was drafted with the help of an AI assistant; the reproduction and logs are from my own runs.
```

Tabelle für eine Windows-Referenz. Bugzilla kennt kein Markdown und zeigt Festbreitenschrift: Spalten mit Leerzeichen ausrichten, höchstens 79 Zeichen je Zeile, Abkürzungen in einer Legende davor erklären (Beispiel: `entwuerfe/l2a-default-color-profile.md`):

```text
<prototype from the Microsoft documentation>

Call (inputs) | Windows <version, build>  | Wine <version>
--------------+---------------------------+---------------
<...>         | <return value, out, GLE>  | <...>
```
