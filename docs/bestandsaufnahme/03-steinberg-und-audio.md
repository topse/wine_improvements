# Bestandsaufnahme 03: Steinberg-Software und Audio in vstenv

Stand: 2026-12-30. Untersucht: `dguedry/vstenv`, Commit `c216a93` (Release 0.1.344), lokal geklont unter
`/var/tmp/claude/claude-1000/-home-topse-dev-projects-wine-improvements/3f3eff82-9cd5-4838-ad4e-ae20d100d32d/scratchpad/repos/vstenv`
(im Folgenden `R/`). Nur gelesen, nichts ausgeführt, nichts gebaut, nichts getestet. Es gibt keine eigene Messung.

Kennzeichnung der Belege:
- **[Code]** = im Quelltext oder im Patch selbst gesehen (Datei:Zeile).
- **[Doku]** = Behauptung der Projektdokumentation (README, `docs/`, `patches/wine/README.md`, Issue-Texte), von mir nicht nachprüfbar.
- **[Upstream]** = von mir direkt aus dem WineASIO-Quelltext gelesen.
- **[Schluss]** = meine Folgerung, ausdrücklich keine Fundstelle.

Zeilenangaben zu `patches/wine/README.md` heißen kurz `PR:<zeile>`.

---

## Zusammenfassung

1. **Activation Manager / License Engine:** Der einzige Wine-Eingriff ist der Patch `advapi32-credential-attributes` (PR:258-276). Wine verwirft
   Credential-Attribute bei `CredWriteW` und liefert bei `CredReadW` `AttributeCount=0`. Steinbergs License Engine hält ihr Refresh-Token damit
   als generische Credential samt Format-Attribut, hält es für ein altes Format und meldet den Nutzer bei jedem Start ab. Alles andere am Activation
   Manager (URL-Schema-Handler, Segoe-UI-Ersatzschrift, Mono, Direct3D-Override) ist Umfeld, kein Lizenzmechanismus. Das ist eine saubere, allgemein
   nützliche Wine-Lücke (Wine-Bugreport-Entwurf in `R/docs/wine-bug-reports.md:22-63`).
2. **Download Assistant:** JavaFX-Text (Wine-eigenes Direct3D plus `-Dprism.lcdtext=false`), URL-Schema `net-steinberg-sda://`, Wine Mono für den
   .NET-Install-Assistant, und, der größte Workaround, eigene Paketextraktion + `msiexec`, weil der Install Assistant das signierte
   `preinstall.ps1` per WinVerifyTrust prüft und mit "not trusted" (Code 231) abbricht. Vstenv **überspringt** diese Skripte und installiert die MSIs selbst
   (`R/vstenv/installers/steinberg.py:143,155`). Die Ursache ist laut Doku das Fehlen eines Authenticode-Providers (SIP) für PowerShell-Skripte in Wine; das ist
   eine Behauptung der Doku, nicht von mir geprüft.
3. **Kein Lizenz-/Kopierschutz-Bypass gefunden** (Abschnitt B). Zwei Dinge sind sauber zu benennen: (a) das Überspringen der `prerun`-Skripte
   umgeht eine *Integritätsprüfung des Installers* (Signaturprüfung eines Skripts), keinen Lizenzmechanismus; die Behauptung, die Skripte stoppten "nur Steinberg-Prozesse",
   wird im Code nicht überprüft (das Skript wird nie gelesen); (b) beim eLicenser hört das Projekt ausdrücklich dort auf, wo der Kopierschutz beginnt.
4. **Cubase-Stand:** Fast alle Cubase-Patches wurden mit **Cubase 14.0.41** geprüft (KDE/Xwayland bzw. niri/AMD, teils Cinnamon/X11 mit Cubase 16). Cubase 15/16 erscheinen
   nur in den Audio-Messungen und in Fehlerberichten zu Fokus/Klicks. In der Tabelle "Tested in detail" steht **kein Cubase**, nur HALion Sonic 7
   (`R/docs/how-it-works.md:277`). Zu MIDI in Cubase und zum Headtracking-Betrieb gibt es keine Aussage. Mindestens vier Cubase-Patches sind laut Doku
   nur "aus dem Quelltext gelesen" bzw. nicht in Cubase getestet (Abschnitt C).
5. **WineASIO:** Version 1.3.0 (SHA256 gepinnt), 64-bit, gegen den gepatchten Wine-Baum gebaut. Registry-Werte unter `HKCU\Software\Wine\WineASIO`. **Voreinstellung 16 Ein / 16 Aus**
   (Treiber-Default). Vstenv erlaubt 0 bis 128 pro Richtung (`R/vstenv/wineasio.py:95-96`). Im Upstream-`asio.c` gibt es **keine Obergrenze** (Wert wird ungeprüft aus der Registry übernommen).
   32 Ein / 32 Aus sind also per Einstellung erreichbar, wurden aber **nirgends dokumentiert getestet**.
6. **Echtzeit:** `server-realtime-priority` lässt Threads mit Windows-Priorität >= 15 als `SCHED_FIFO` 70..80 laufen, nur in Prozessen mit `WINE_RT_THREADS=1`, begrenzt durch `RLIMIT_RTPRIO`,
   mit Guard-Thread (SCHED_FIFO 81). `server-new-thread-not-realtime` setzt *neu* erzeugte Threads, die `SCHED_FIFO/RR` geerbt haben, auf `SCHED_OTHER` zurück. Gemessen wurde nur
   Cubase bei 64 Samples über 30 s mit PipeWire-Null-Senken und je einer bis vier Wiederholungen; **keine** Roundtrip-Latenzmessung, **kein** Test mit echter Hardware, **keine** Messung mit 32 Kanälen.
7. **Wichtiger Randbefund für das Projekt:** Die Doku sagt ausdrücklich, das Wine-Projekt nehme **keinen LLM-geschriebenen Code** an, und vstenv-Patches seien mit KI-Assistent geschrieben; daher dürfen
   die Patches nicht eingereicht, zitiert oder verlinkt werden, nur Befund und Lösungsrichtung in Worten (`R/docs/wine-bug-reports.md:7-12`). Das gilt auch für
   `winex11-zzzz-activating-click` (PR:871-872). Die Patches sind für uns Evidenz und Ideengeber, keine übernehmbare Vorlage.

---

## A. Activation Manager / License Engine und Download Assistant, getrennt

### A.1 Activation Manager (Qt-6-Frontend) und License Engine

**Was vstenv konkret tut**

| Schritt | Fundstelle | Art |
|---|---|---|
| Patch `advapi32.dll`: `CredWriteW` speichert `Attributes` als `Attribute<n>`-Binärwerte (Flags, Größe, Keyword, Wert); `CredReadW`/`CredEnumerateW` liefern sie zurück. Derselbe Patch exportiert `CloseThreadWaitChainSession` als No-op | PR:258-276 [Doku], Patchdatei `R/patches/wine/advapi32-credential-attributes-11.17.patch` (von mir nicht im Detail gelesen) | **Wine-Patch** |
| URL-Schema `net-steinberg-activation-manager://` wird als Host-Handler (`.desktop` + Skript unter `~/.local`) registriert; Ziel: `SteinbergActivationManager.exe --redirect "%1"` | Code: `R/vstenv/vendors/steinberg/__init__.py:90-95,190-193`; Mechanismus `R/vstenv/urlschemes.py:1-30` | Workaround außerhalb Wine (Linux-Desktop-Integration) |
| Ersatzfamilie "Segoe UI" (Microsofts Selawik, umbenannt) damit DirectWrite-Dialoge (Beenden, Crash-Reporter) Text haben | Code: `R/vstenv/fontalias.py:1-26`; Begründung `R/vstenv/vendors/steinberg/__init__.py:52-55` | Workaround (Schrift) |
| Wine-eigenes Direct3D für jede Steinberg-Exe (statt DXVK) via `HKCU\Software\Wine\AppDefaults\<exe>\DllOverrides` | Code: `__init__.py:80-88,228,249-255`; `R/vstenv/dcomp.py:27-28` | Workaround (DLL-Overrides) |
| Klick-Ignorieren während "HALion verbindet" | `__init__.py:47-50` [Doku, ausdrücklich ungelöst] | nicht behandelt |

**Eigentliche Ursache**
- Wine `dlls/advapi32/cred.c`: `FIXME: Attributes` auf der Leseseite, `FIXME("custom attributes not supported")` auf der Schreibseite [Doku, `R/docs/wine-bug-reports.md:28-31`; ich habe Wine-Master nicht geprüft].
- Die License Engine speichert das Refresh-Token als `CRED_TYPE_GENERIC` mit einem Attribut als Format-Marker; fehlt es, loggt sie "Format refresh token detecting -- resetting", löscht das Token und meldet ab
  (`wine-bug-reports.md:39-46`, PR:262-267) [Doku]. Die Engine redet laut Code-Kommentar "nanomsg over named pipes" (`__init__.py:243`), das ist nicht weiter untersucht.

**Verifikation laut Doku:** Round-Trip-Test (2026-09-26, PR:269-270); "Sign-in that survives restarts" (`how-it-works.md:277`). Kein Test in der Testsuite des Repos gefunden, der den Patch selbst abdeckt (`tests/` enthält nichts zu advapi32).

**Allgemeine Wine-Verbesserung, die den Workaround überflüssig macht:** Credential-Attribute in `CredWriteW`/`CredReadW`/`CredEnumerateW` implementieren (bis 64 Attribute, Keyword, Flags, Wert bis 256 Byte). Das ist
eine isolierte, testbare Änderung mit TestBot-Abdeckung (Bugreport-Entwurf nennt die Lücke in den bestehenden advapi32-Tests: nur `AttributeCount = 0`, `wine-bug-reports.md:57-63`). Der Patch ist laut Doku "candidate for upstreaming as is" (PR:270), siehe aber Randbefund 7: nicht übernehmbar, neu schreiben.
Die URL-Handler-, Schrift- und Override-Schritte sind kein Wine-Thema (Desktop-Integration bzw. Direct3D/DirectComposition, siehe `01`/`02`-Berichte falls vorhanden).

### A.2 Download Assistant (SDA, JavaFX) und Install Assistant (.NET)

**Was vstenv konkret tut**

| Schritt | Fundstelle | Art |
|---|---|---|
| JavaFX-Text: Wine-eigenes `d3d9, d3d10core, d3d11, dxgi` für `Steinberg Download Assistant.exe` (DXVK lässt Direct2D-Glyphen scheitern: `DWGlyph.createRenderingTarget` NPE) | Code `__init__.py:80-81,129-143`; Begründung `:6-18` [Doku] | DLL-Override (Registry) |
| JVM-Option `-Dprism.lcdtext=false` in `[JVMOptions]` der `app/<App>.cfg`; wird vor *jedem* Start neu gesetzt, weil sich SDA beim Update selbst überschreibt | Code `__init__.py:97-123,180` | Dateipatch an Fremdsoftware |
| URL-Schema `net-steinberg-sda://` registrieren (Login-Callback landet sonst nirgends); "Try Again" im Browser schließt den Login ab | Code `__init__.py:89,190-191`; Beschreibung `:19-24` | Desktop-Integration |
| Wine Mono bei Bedarf installieren (der Prefix hat `mscoree` standardmäßig deaktiviert); sonst `STATUS_DLL_NOT_FOUND`, "failed to update Steinberg Library Manager" | Code `R/vstenv/mono.py:1-10`; `__init__.py:57-62,175` | Laufzeit nachinstalliert |
| Fehlgeschlagene Pakete finden: Status-Datei `Steinberg_<Artefakt>_Installer.json` mit `success:false` unter `…/AppData/Local/Temp/*/` | Code `R/vstenv/installers/steinberg.py:177-192` | eigene Logik |
| **Paketextraktion** (ZIP per `zipfile`, RAR-Selbstentpacker per 7-Zip), `setup.xml` parsen, `prerun`-Skripte **überspringen**, jede MSI per `msiexec /i … /qn /l*v` installieren; bei Minor-Update `REINSTALL=ALL REINSTALLMODE=vomus`; Exit 194 mit "INSTALL. Return value 1" im Log wird als Erfolg gewertet | Code `steinberg.py:56-66,75-90,136-168` | **Workaround außerhalb Wine** |
| Zweimal pro Download versuchen (`MAX_TRIES=2`), dann warten | Code `steinberg.py:194-205` | eigene Logik |
| Bibliotheks-Einträge (`<libraryManager>`, VST-Sound-Content) werden **nicht** behandelt, nur geloggt | Code `steinberg.py:73,165` | Lücke |
| Hooks: nach Schließen des SDA und per `vstenv finish-installs` werden hängende Pakete nachinstalliert | Code `__init__.py:265-269` | eigene Logik |

**Eigentliche Ursache**
- Laut Modul-Docstring prüft der Install Assistant die Authenticode-Signatur des `prerun`-Skripts per `WinVerifyTrust`, Wine habe keinen Signature-Provider für PowerShell-Skripte, daher "preinstall.ps1: not trusted" (Code 231)
  (`steinberg.py:6-12`) [Doku/Code-Kommentar]. Die Fehlermeldung ist als Testdatenbeispiel im Repo (`R/tests/test_steinberg_packages.py:60`), aber **ohne echtes Log**; ich habe die Ursache nicht verifiziert (z. B. ob es am fehlenden SIP, an der Zertifikatskette oder am Root-Store liegt).
- Zusätzlich: MediaBays Installer endet weiterhin mit Exit 231 (`__init__.py:61-62`). Ein Nutzer meldet für Cubase 14 sogar, `Setup.exe` verweigere sich, weil der Install Assistant "Windows 6.2" sehe, er installierte die MSI von Hand (GitHub-Issue #45, abgerufen per `gh api repos/dguedry/vstenv/issues/45`) [Nutzerbericht, vstenv hat dazu im Code nichts].
- Mono statt .NET: fehlendes WMI/`System.Management` in Wine Mono ist bei anderen Herstellern (WinSW/UJAM) belegt (PR:240-256), bei Steinberg nicht.

**Das PowerShell-Thema ist bei Steinberg nicht der Auslöser.** Der PowerShell-Ersatz `tools/psshim/powershell.c` (PR:175-236) bedient Softube, Minimal Hub, Waves, UJAM. Das Steinberg-Verhalten ist ein WinVerifyTrust-Check *auf* ein `.ps1`, kein
`powershell.exe`-Aufruf. Ein Zusammenhang besteht nur insoweit, als psshim eigene Authenticode-Logik mitbringt, weil Wines `WinVerifyTrust` laut Doku zwei Fälschungen als gültig bewertet hat (PR:215-227, [Doku], 2026-12-28, Wine 11.17).
Das ist eine **sicherheitsrelevante** Wine-Lücke und für uns wichtig (siehe Liste unten).

**Allgemeine Wine-Verbesserungen, die den Workaround überflüssig machen könnten** (alle [Schluss], nicht vom Projekt behauptet):
1. Wintrust-SIP für PowerShell-Skripte (`.ps1`, `.psm1`) und korrektes Ergebnis für signierte/unsignierte Skripte. Nötig ist zuerst ein Log, das die tatsächliche Fehlerursache im Install Assistant zeigt.
2. Saubere Ketten- und Hash-Prüfung in `WinVerifyTrust` (Doku nennt zwei Fälschungsfälle) plus Code-Signing-Roots, die im Linux-Root-Store fehlen.
3. `powershell.exe` nicht als Erfolgs-Attrappe, sondern mit korrekten Rückgaben für die häufigsten Abfragen (nur falls Wine das überhaupt wollen würde; naheliegender: Wine-Mono/echtes PowerShell-Paket).
4. WMI/`System.Management` in Wine Mono (WinSW-Fall).
5. Für die Darstellung des Download Assistant ist der ClearType-Pfad von DirectWrite relevant:
   Wine füllt die 3-Subpixel-Textur mit *einem* Grauwert, JavaFX-LCD-Blending macht daraus fetten, gezackten Text (`__init__.py:12-16`) [Doku, Code-Kommentar]. Das ist ein echter DirectWrite-Fehler (`IDWriteGlyphRunAnalysis::CreateAlphaTexture` mit `DWRITE_TEXTURE_CLEARTYPE_3x1`), der `-Dprism.lcdtext=false` überflüssig machen würde.

---

## B. Wird irgendwo ein Lizenz- oder Kopierschutzmechanismus umgangen?

Geprüft per Volltextsuche (`elicenser|licen[cs]e engine|activation|SYNSO|POSException|licensing`) über Code, Skripte, Doku, Tests und Patchtexte, plus Lesen der Steinberg-Module vollständig.

**Befund: Nein.** Belege im Einzelnen:

1. **Activation Manager:** Es wird nur die *Persistenz des legitimen* Anmelde-Tokens korrigiert (Credential-Attribute). Es wird kein Token erzeugt, gelesen, ersetzt oder verändert; es gibt keinen Code, der Lizenzserver, Antworten, Zertifikate oder Hostdateien anfasst
   (grep ohne Treffer außerhalb der genannten Stellen). Der Nutzer meldet sich weiterhin bei Steinberg an (Browser-Flow, `__init__.py:19-24`).
2. **Download Assistant / Install Assistant:** Es werden nur MSIs aus dem vom SDA *selbst heruntergeladenen* Paket installiert. Es wird **kein Lizenzschritt** ausgelassen, sondern das signierte `prerun`-Skript.
   - Das ist das Überspringen eines **Signaturprüfpunkts des Installers**, kein Lizenzmechanismus. Das Projekt begründet es: die bisher gesehenen Skripte "only stop running Steinberg processes" (`steinberg.py:11-13,143`). **[Schluss/Lücke]:** der Code liest die Skripte nie
     (`parse_setup` listet nur ihre Namen, `steinberg.py:86`), die Begründung ist also eine Beobachtung des Autors ohne Prüfung zur Laufzeit. Ein späteres Steinberg-Paket mit anderem Skriptinhalt würde unbemerkt übergangen.
   - Das Projekt prüft die **Paketsignatur nicht selbst** (kein Hash-/Signaturvergleich, `steinberg.py:56-66`); es verlässt sich darauf, dass das Paket aus dem SDA-Download stammt. Das ist eine Sicherheits-, keine Lizenzfrage, aber für ein WineHQ-Projekt erwähnenswert.
3. **eLicenser (USB-Dongle):** Die Doku sagt wörtlich: "The eLicenser Control Center itself still stops later, inside its copy protection (a POSException in SYNSOACC), which is not Wine's to fix." (PR:1736-1737). Der Code enthält keinen Verweis auf SYNSOACC außer in diesem Satz
   und keine Umgehung. Die Nutzerhinweise (`R/vstenv/fixes.json:37-45`) verweisen auf den legalen Weg: Schlüssel im MySteinberg-Konto registrieren und Steinberg Licensing nutzen. **Das ist die richtige Grenze.**
4. **Ähnliches im Umfeld, nur der Vollständigkeit halber:** `wineasio.py:9-10` enthält den unklaren Kommentar "Wine commands from a foreign environment start the prefix's services there and break Steinberg's licence". Gemeint ist offenbar, dass ein fremd gestarteter `wineserver` mit anderer Umgebung die
   Aktivierung stören kann; es gibt dazu keinen Beleg. Kein Hinweis auf Umgehung, aber eine **offene Frage**.
5. **Nicht Steinberg, aber im selben Code:** PACE/iLok (Soundtoys) funktioniert laut Doku "unverändert" (`how-it-works.md:281`), der Patch `sechost-query-failure-actions` (iLok License Support 6, PR:1068-1111) macht eine Dienstabfrage funktionsfähig. Ich habe ihn nicht im Detail gelesen. Waves-MAC-Adressen werden auf echte Karten gefiltert (PR:116-135, nicht gelesen), das
   ist nahe an Lizenzbindung, aber ebenfalls kein Umgehen.

**Fazit B:** Es wird die *legitime Aktivierung funktionsfähig gemacht* (Token-Speicherung) bzw. ein *Installer-Signaturcheck* ersetzt. Für unser Projekt gilt: den Signaturcheck-Ersatz nicht kopieren, sondern die Wine-Ursache beheben (A.2); die eLicenser-Grenze beibehalten.

---

## C. Cubase-Status laut vstenv

### C.1 Getestete Versionen und Umgebungen

| Version | wofür belegt | Umgebung | Quelle |
|---|---|---|---|
| Cubase 14.0.41 (Pro) | Hauptentwicklungsziel der dcomp/d2d1/winex11-Patches; Scroll-/Resize-Fixes | KDE Plasma/Xwayland; niri + xwayland-satellite, AMD RX 9070 XT, Mesa 26.2; kein Cubase auf der Testmaschine des Maintainers (PR:971-972) | PR:620-830, 1310-1363; Issues #24, #25, #45 |
| Cubase 15 | nur WineASIO-Audiomessung (64 Samples) | PipeWire, Null-Senken | PR:1283-1293 |
| Cubase 16 / 16.0 | Audiomessung; Fokus-/Klick-Patches; Hub; `headtracking.dll` nur isoliert aufgerufen; Installationstest 2026-11-30 | Linux Mint 22.3, Cinnamon/X11 | PR:850-877, 1381-1383; `steinberg.py:146-161`; `wine-bug-reports.md:189-191` |
| Cubase Elements | nur Erwähnung, lädt `headtracking.dll` nicht | n/a | PR:1369-1370 |

Das Cubase-Binary ist `Cubase14.exe` (`R/scripts/install-from-source.sh:9,43-45`). Ein Cubase-15/16-Exe-Name kommt im Repo nicht vor.

### C.2 Was funktioniert laut Doku

- Start inklusive Hub und Projektfenster, wenn dcomp-Patches + Wine-Direct3D (statt DXVK) + Segoe-UI-Ersatz vorhanden sind (PR:717-719, `__init__.py:25-40`).
- Menü-Icons (Alpha), Projekt-Scrollen, Lineal nach Höhenänderung, Cursor-Linie, Minimieren/Wiederherstellen (PR:619-702, 721-744, 1310-1363).
- Drag&Drop einer Audiodatei aus Dolphin auf eine Audiospur (PR:830-846).
- WM-Schließen bei offenem Kontextmenü (PR:797-809).
- Audio über "Steinberg built-in ASIO Driver" (2 Ein/2 Aus, 480 Samples, 48 kHz, PR:1040-1042) und über WineASIO mit 64 Samples ohne Aussetzer (PR:1292-1308), nur mit gepatchtem Server.
- Cubase-Installation aus dem Download-Assistant-Paket (Cubase 16, 2026-11-30), mit MSI-Fallback (`steinberg.py:146-161`).

### C.3 Was laut Doku nicht (oder nicht sicher) funktioniert

- **Splash:** Fortschrittsbalken wird in Cubase 14 weiterhin nicht angezeigt (PR:702; Issue #25: "The splash's progress bar still does not show").
- **Headtracking-Absturz (Cubase Pro/Artist, Safe-Start-Dialog, `kernelbase.dll`):** Patch fügt `Windows.Globalization.Calendar` hinzu (PR:1365-1387, Issue #48). Getestet wurde nur der **Konstruktor von `headtracking.dll` einzeln**, nicht Cubase.
  Der Maintainer schreibt selbst "I couldn't test inside Cubase Pro itself"; `Windows.Perception.Spatial.SpatialLocator` und `PerceptionTimestampHelper` fehlen in Wine ebenfalls, "whether Cubase does that at start or only when head tracking is turned on is not known yet" (PR:1384-1387).
  Issue #48 wurde ohne Bestätigung des Melders geschlossen ("If Cubase still stops … reopen").
- **Fokus-/Klick:** Ersten Klick auf inaktives Wine-Fenster (Cubase 16) verlor Wine; Fix `winex11-zzzz-activating-click` getestet auf Cubase 16/Cinnamon mit XTest-Klicks, **nicht** getestet: Plugin-Editor in einem Linux-DAW (PR:863-877). Upstream-Backport `6aba44f1` (bug 60290, ab wine-11.18) (PR:848-861).
- **Menü-Verzögerung:** "about 55 ms per item" für das Kontextmenü, nur teilweise (Shader-Cache, Shared wined3d) behoben (PR:742-744, 746-758, 780-795).
- **DXVK:** Cubase 14 hängt mit DXVK als `d3d11` ohne Mehrthread-Schutz (PR:704-719); vstenv setzt standardmäßig `d3d11.enableContextLock = True` (`R/vstenv/wine.py:164,221-225`) *und* Wine-Direct3D für Steinberg-Exe. Ein Nutzer meldet bei `renderer=vulkan` eine wined3d-Assertion (Issue #45, "unrelated").
- **Nicht dokumentiert (also unbekannt):** MIDI-Betrieb in Cubase (nur FL-Studio-Patch `winealsa-subscribable-midi-ports`, PR:1789-1815, Cubase nicht erwähnt), VST3-Plugin-Betrieb in Cubase, Dateiexport, Cubase 15/16 GUI-Vollständigkeit, Wine-Versionen ≠ 11.17.
- **eLicenser-Dongle-Produkte** laufen nicht (siehe E).
- Cubase-eigene Plugins unter `Program Files/Steinberg/Cubase 16/VST3` werden von der Bridge bewusst **nicht** gebrückt (`R/vstenv/yabridge.py:274-285`; sie ließen den REAPER-Scan hängen, 2026-11-30).

### C.4 Cubase-relevante Patches (Liste)

Spalte "Test": **C** = in Cubase getestet laut Doku, **Q** = nur aus Quelltext/Testprogramm, **–** = nicht getestet.

| Patch (alle `-11.17.patch`) | Wirkung | Test | Belege |
|---|---|---|---|
| `dcomp-steinberg` | DirectComposition für VSTGUI `graphics2d.dll` | HALion Sonic 7 (nicht Cubase) | PR:582-617 |
| `dcomp-swapchain-present` (+ `-child-update`, `dxgi-composition-resize`) | echte DXGI-Composition-Swapchains, Menü-Alpha in win32u | Spitfire/JUCE; Cubase-Icons über win32u.so C | PR:278-358, 907-933 |
| `dcomp-swapchain-present-offscreen` | Cursorlinie flackert nicht, Offscreen-Komposition | **C** (14) | PR:619-637 |
| `dcomp-zz-compose-thread-keeps-running` | Redraw nach Minimieren | **Q** ("built, not yet run in Cubase") | PR:639-651 |
| `dcomp-zz-swapchain-alpha-blend` | schwarzer Splash-Streifen | Testprogramm; **in Cubase nicht gesehen** | PR:653-667 |
| `dcomp-zz-recompose-on-restore` | Frame-Erhalt, Child-Fix Splash | Testprogramm; Splash-Balken **weiter nicht sichtbar** | PR:669-702 |
| `dcomp-zzz-direct-single-visual` | CPU-Regression für andere Programme | Mehrfach-Visual-Pfad (Cubase) **nicht getestet** ("there is no Cubase on the test machine") | PR:951-972 |
| `dcomp-zzzz-surface-scroll` | `IDCompositionSurface::Scroll` | **C** (14.0.41) | PR:1310-1336 |
| `dcomp-zzzzz-surface-resize-keeps-content` | Resize erhält Inhalt | **C** (14.0.41) | PR:1338-1363 |
| `d2d1-zzz-multithread-protect` | Hang bei Projekt-Öffnen mit DXVK | **C** (3 Läufe) | PR:704-719 |
| `d2d1-zz-layer-opacity-mask` | PushLayer/PopLayer-Maske, Menü-Icons | **C**; später erweitert | PR:721-744, 1880-1913 |
| `d2d1-zz-shader-cache`, `dxgi-zz-shared-wined3d` | Menü-Öffnungszeit | Mikrobenchmark (Xvfb/llvmpipe) | PR:746-795 |
| `d2d1-zzzz-device-d3d-objects` | Performance | "Not tested: Cubase, HALion Sonic" | PR:776 |
| `d2d1-zzzzzzzzz-layers-and-smooth-fills` | Layer/Fills | "Not tested: Serum's own editor pages and Cubase" | PR:1913 |
| `win32u.so` (kein eigener Patch; Hunk in `dcomp-swapchain-present`) + `win32u-post-move-no-erase` | Menü-Icons mit Alpha; Neuzeichnen nach Verschieben | **C** (14, KDE) | PR:907-949 |
| `winex11-xdnd-deferred-drop` | Drop aus Dateimanager, Import-Dialog | **C** (14) | PR:830-846 |
| `winex11-zz-close-ends-menu` | Schließen bei offenem Menü | **C** | PR:797-809 |
| `winex11-zz-wm-restore-follows` | Wiederherstellen aus Taskleiste | **C**; Re-Iconify-Race "from reading the source" | PR:811-828 |
| `winex11-zzz-focus-raw-events-6aba44f1` | Upstream-Backport, Klicks fremder Fenster | **C** (16) | PR:848-861 |
| `winex11-zzzz-activating-click` | verlorener Aktivierungsklick | **C** (16), Plugin-Editor nicht getestet | PR:863-877 |
| `windows.globalization-calendar` | Safe-Start-Absturz Pro/Artist | nur `headtracking.dll`-Konstruktor | PR:1365-1387 |
| `server-realtime-priority`, `server-new-thread-not-realtime` | siehe D | **C** (14/15/16 Audio) | PR:1142-1171, 1196-1308 |
| `advapi32-credential-attributes` | Anmeldung (Activation Manager) | HALion/Activation Manager | PR:258-276 |
| `server-device-names-below-driver`, `ntoskrnl-device-file-name-and-partial-mdl` | eLicenser-USB | nicht in Cubase | PR:1695-1737 |
| `winealsa-subscribable-midi-ports` | MIDI-Ports (FL Studio) | Cubase nicht erwähnt | PR:1789-1815 |
| `ole32-dragdrop-stale-target`, `user32-*` | allgemein/WebView2 | nicht Cubase-spezifisch | PR:360-422 (nicht gelesen) |

---

## D. Audio: WineASIO und Echtzeit-Scheduling

### D.1 WineASIO-Einrichtung (vstenv)

- **Version/Build:** WineASIO **1.3.0**, Archiv `v1.3.0.tar.gz` mit gepinntem SHA256 `91267e22…10b9325`, wird in CI mit `winegcc/winebuild` des gepatchten Wine-Baums gebaut, **nur 64-bit**; Ergebnis `x86_64-unix/wineasio.dll.so` + PE-Stub `wineasio.dll`
  (`R/scripts/build-wine-fixes.sh:150-177`). Upstream-Latest ist laut GitHub-API `v1.3.0` (2025-07-24), und `asio.c` auf `master` ist **byte-identisch** zu `v1.3.0` ([Upstream], per `diff` geprüft).
- **Opt-in:** `vstenv wineasio enable` kopiert den Stub als `wineasio64.dll` nach `system32` und führt `regsvr32 /s` über den prefixeigenen Wine-Runner aus (`R/vstenv/wineasio.py:133-148`); legt `HKLM\Software\ASIO\WineASIO` an (`:35`).
  `unregister` nur, wenn der Wineserver nicht läuft (`:157-165`).
- **libjack/PipeWire-Auswahl:** Host-Skript prüft, ob `$XDG_RUNTIME_DIR/pipewire-0` existiert und kein `jackd` läuft; dann wird das erste vorhandene Verzeichnis aus
  `/usr/lib/x86_64-linux-gnu/pipewire-0.3/jack`, `/usr/lib64/pipewire-0.3/jack`, `/usr/lib/pipewire-0.3/jack` an `LD_LIBRARY_PATH` von Wine vorangestellt (`wineasio.py:38-70`, eingehängt in `R/vstenv/wine.py:242-246`).
  Grund: auf Debian/Ubuntu/Mint ist `libjack.so.0` JACK2s, trotz PipeWire, und WineASIO scheitert mit "Unable to open a JACK client" (PR:1044-1053 [Doku], Messung dort: Mint, PipeWire 1.0.5, 16/16, 1024 Samples, 48 kHz mit eigenem ASIO-Testclient).
  Paket `pipewire-jack` muss installiert sein (README:365-366, `how-it-works.md:697-699`). Health-Check dazu: `R/vstenv/doctor.py:54-60`.
- **Registry-Werte** (alle `REG_DWORD`, `HKCU\Software\Wine\WineASIO`), Tabelle `wineasio.py:91-101`:

  | Name (CLI) | Registry-Wert | Default | Bereich (vstenv) |
  |---|---|---|---|
  | `inputs` | Number of inputs | 16 | 0..128 |
  | `outputs` | Number of outputs | 16 | 0..128 |
  | `buffer` | Preferred buffersize | 1024 | 16..8192, nur Zweierpotenzen 16..8192 |
  | `fixed-buffer` | Fixed buffersize | 1 | 0/1 |
  | `connect-hardware` | Connect to hardware | 1 | 0/1 |
  | `autostart-jack` | Autostart server | 0 | 0/1 |

  Bedienung: `vstenv wineasio set <name> <wert>` oder das GTK/Adw-Fenster (`R/vstenv/wineasio_gui.py:14-75`), das über den Control-Panel-Button des Treibers per Launcher `wineasio-settings` im PATH aufgerufen wird (`wineasio.py:72-89`).
  Die Fenster-Spinbox übernimmt den Bereich 0..128 (`wineasio_gui.py:25-27`).
- **Kanalzahl-Obergrenze/Voreinstellung für 32 Ein/32 Aus:** Voreinstellung **16/16** (Upstream `asio.c:1431-1432` [Upstream], vstenv übernimmt sie, `wineasio.py:95-96`). vstenv-Obergrenze **128**. In den Cubase-Dokumenten ist 32/32 **nirgends** erwähnt.
  Cubase-Test: "opened at 2 in / 2 out" nur beim eingebauten Steinberg-Treiber (PR:1041-1042); Einstellungs-Test mit WineASIO: `inputs 4`, `fixed-buffer 0`, `buffer 256` ergab 4 Eingänge und 16..8192/256 (PR:1064-1066, mit dem eigenen ASIO-Testclient, **nicht** in Cubase).
- Hinweise im Issue #45: Ein Nutzer hat WineASIO und das Alternativprojekt "PipeASIO 1.10.0" getestet, "same rendering" (nur GUI). PipeASIO ist **nicht** Teil von vstenv.

### D.2 WineASIO-Upstream (`asio.c`, raw.githubusercontent.com/wineasio/wineasio/v1.3.0/asio.c)

Alle Zeilen aus `/…/scratchpad/wasio/asio-v1.3.0.c` (heruntergeladen am 2026-12-30), identisch mit `master`:

- Defaults: `wineasio_number_inputs = 16`, `wineasio_number_outputs = 16`, `fixed_buffersize = TRUE`, `preferred_buffersize = 1024` (`asio.c:1431-1436`).
- Buffergrenzen: `WINEASIO_MINIMUM_BUFFERSIZE 16`, `WINEASIO_MAXIMUM_BUFFERSIZE 8192`, `WINEASIO_PREFERRED_BUFFERSIZE 1024` (`:57-60`). Bei `fixed_buffersize` sind min=max=preferred=aktuelle JACK-Größe und `granularity 0` (`:737-742`), sonst `granularity -1` (Zweierpotenzen), vgl. Prüfung `setBufferSize` (`:964-975`).
- **Kanalzahl: keine Obergrenze und keine Plausibilitätsprüfung.** Der Registrywert wird direkt in `int wineasio_number_inputs/outputs` geschrieben (`:1451-1478`). Das Umgebungs-Override (`WINEASIO_NUMBER_INPUTS/OUTPUTS`) nutzt einen Puffer von `MAX_ENVIRONMENT_SIZE 6` Zeichen, also höchstens 5 Ziffern (`:56,1551-1564`).
  Jeder Kanal erhält einen JACK-Port `in_%i` / `out_%i` (Puffer `WINEASIO_MAX_NAME_LENGTH 32`, `:490-506`). **Der Rückgabewert von `jackbridge_port_register` wird nicht geprüft** (`:494-496,503-505`), d. h. wenn JACK/PipeWire weniger Ports erlaubt, bliebe `port == NULL` ohne Fehlermeldung ([Schluss]; Auswirkung in Cubase nicht untersucht).
  Audiopuffer: `(In+Out) * 2 * Bufferlänge * sizeof(float)` (`:1011`), 32+32 Kanäle bei 64 Samples sind speichermäßig trivial.
- Upstream-Readme bestätigt Defaults "16 in and 16 out" mit Umgebungsvariablen (README Zeile 90-92) [Upstream].
- JACK-Callback läuft über einen `jack_thread_creator`, der den JACK-Thread als **Windows-Thread** per `CreateThread` startet (`asio.c:1366-1392`). [Schluss] Das erklärt, warum der Server-Patch Threads "anderer, schon echtzeitfähig gemachter" Herkunft in Ruhe lassen muss; ob pipewire-jack diesen Hook tatsächlich nutzt, habe ich nicht untersucht.
- 32-bit-Build existiert upstream (README Zeile 15-33), vstenv baut nur 64-bit.

### D.3 `server-realtime-priority-11.17.patch` (im Patch selbst gelesen, 342 Zeilen)

- **Ausgangslücke:** Wines Server bildet Windows-Priorität nur auf `nice` ab ("FIXME: handle realtime priorities", PR:1198). Staging hatte `server-Realtime_Priority`/`STAGING_RT_PRIORITY_BASE` bis Februar 2025 (PR:1245-1246 [Doku]).
- **Policy [Code]:** `apply_thread_priority` setzt, wenn Guard läuft und `thread->priority >= LOW_REALTIME_PRIORITY - 1` (also 15), `SCHED_FIFO` mit
  `prio = max(0, min(min(rt_guard_prio - 1, process_rt_limit(...)), 70 + (effective_priority - 15) * 10 / 16))` (Patch Zeile 285-290). Ergebnis 70 (Windows-Prio 15) bis 80 (31), nie über Guardprio-1 und nie über die Prozess-Rlimit.
  Dazu wird `SCHED_RESET_ON_FORK` gesetzt (Z. 235), und der nice-Wert wird "even under SCHED_FIFO" weiter gesetzt (Z. 291).
- **RLIMIT_RTPRIO [Code]:** Beim Serverstart wird das weiche Limit auf das harte angehoben (`setrlimit`, Z. 267-272); pro Client liest der Server `prlimit(pid, RLIMIT_RTPRIO)` und **hebt das weiche Limit des Clients ebenfalls auf das harte** (Z. 192-197, `prlimit` mit schreibendem Aufruf auf *fremden* Prozess). Unendlich zählt als 99, Deckel 99. Bei 0 oder Fehler gilt wie bisher die nice-Abbildung.
  vstenv setzt `RLIMIT_RTPRIO` **nicht** selbst (kein Treffer außerhalb der Doku), der Nutzer muss es über z. B. `limits.d`/Audiogruppe/rtkit-Setup haben (`gui.py:204`: "Works only where your user is allowed realtime priority"). Issue #40 schreibt "set by a separate change", die ich im Repo nicht gefunden habe.
- **Umgebungsvariablen-Gate [Code]:** `process_wants_rt(pid)` liest `/proc/<pid>/environ` und sucht exakt `WINE_RT_THREADS=1` (Z. 167-180). vstenv setzt sie pro Programm, wenn die Recipe-Einstellung `audio_helpers=on` ist (`R/vstenv/recipes.py:562`, Defaults aus: `:68`). Kein Programm bekommt es automatisch ("Nothing is guessed from the program's name", `recipes.py:561`).
  Begründung (PR:1219-1225): SINE Player standalone (`REALTIME_PRIORITY_CLASS`) hatte alle 24 Threads auf FF 75-80, darunter Fensterthread und wined3d; 70-80 liegt über Kernel-IRQ-Threads (50).
- **Threads, die in Ruhe bleiben [Code]:** Ist ein Thread bereits SCHED_FIFO/RR und nicht vom Server so gemacht worden, wird er nicht angefasst ("pipewire-jack's data loop", Z. 228-230); ebenso wenn jemand nach dem Server Policy/Prio änderte (`has_policy`-Prüfung, Z. 219-226).
- **Guard-Thread [Code]:** `init_rt_guard` erzeugt einen Thread mit `SCHED_FIFO` bei `min(rt_limit, 81)`; ist `rt_limit < 2` kein Guard und damit keine RT-Threads (Z. 123-148). Alle 250 ms liest er `/proc/<pid>/task/<tid>/schedstat`; ein Thread, der seit der letzten Messung (>= 200 ms) mehr als **80 %** CPU-Zeit verbrauchte, wird 1 s lang auf `SCHED_OTHER` zurückgesetzt, danach wieder auf FIFO (Z. 71-121). Tabelle: **256 Einträge** (Z. 38); bei voller Tabelle bleibt der Thread auf `nice` (`free_slot` fehlt, Z. 232).
  Priority-Inheritance-Mutex schützt die Tabelle (Z. 126-136). Motivation: bei abgeschalteter Realtime-Drosselung (`sched_rt_runtime_us=-1`) würden Spinner auf allen CPUs den (SCHED_OTHER) Server aushungern (Z. 22-29).
  [Schluss] Ein echter Audio-Worker, der bei kleinen Puffern dauerhaft >80 % CPU verbraucht, würde vom Guard heruntergestuft; das Verhalten im Dauerlastbetrieb mit 32 Kanälen ist nicht untersucht.
- **ntsync-Abhängigkeit:** Der Patch selbst enthält **keinen** ntsync-Code. Die Abhängigkeit liegt im Build (PR:1254-1260): Wines `configure` lässt ntsync ohne Meldung weg, wenn `linux/ntsync.h` fehlt (Ubuntu 24.04, Kernel 6.8); vstenv vendoriert `patches/wine/include/linux/ntsync.h`, verlangt `HAVE_LINUX_NTSYNC_H` und lässt den Build scheitern, wenn der Server den String `/dev/ntsync` nicht enthält. Zur Laufzeit wird der Kernel-Treiber `ntsync` gebraucht
  (`R/vstenv/ntsync.py:1-20`, per `pkexec` + `modprobe`, nur mit Zustimmung). Laut Messung (D.5) war ntsync entscheidend.
- **Tests:** `R/tests/test_wine_rt.py` (9 Testfunktionen, `:124-189`) auf echtem Wine mit `tools/rtcheck` (`SetThreadPriority`); Ergebnisse PR:1264-1276.

### D.4 `server-new-thread-not-realtime-11.17.patch` (im Patch selbst gelesen, 107 Zeilen)

- **Problem [Code-Kommentar]:** Ein Linux-Thread erbt Policy seines Erzeugers; yabridge fährt Setup- und Kontrollthreads absichtlich mit `SCHED_FIFO 5`, also kamen alle vom Plugin gestarteten Worker als FIFO an (SINE Player, 12 Instanzen: 57 FIFO-Threads, ~1 s Desktop-Freeze, Xruns; Issue #41, abgerufen).
- **Änderung [Code]:** In `init_thread` ruft der Server `reset_inherited_rt` auf (Patch Z. 99-105): ist die Policy des neuen Threads `SCHED_FIFO` oder `SCHED_RR` (ohne `RESET_ON_FORK`-Bit), wird er auf `SCHED_OTHER` gesetzt, bevor die Windows-Priorität angewendet wird. Der erste Thread eines Prozesses ist nicht betroffen ("init_thread, so not a process's first thread").
  Opt-out: `WINE_KEEP_INHERITED_RT=1` in der Prozessumgebung (per `/proc/<pid>/environ`, einmal gelesen, Z. 66-81).
- **Nicht betroffen:** nach dem Start auf FIFO gesetzte Threads (yabridge `audio-N` FF 80, JACKs, `chrt`).
- Nur ein Teilaspekt von "Echtzeit-Scheduling für Cubase", aber relevant, sobald Cubase *in einem* yabridge-Host-Szenario läuft; für Cubase als eigenständiges Programm ist es nicht der Auslöser. Das Gate fehlt hier (wirkt in allen Prozessen, außer Opt-out).
- **Maintainer-Notiz:** Die erste Version (Adam Delman) war Opt-in (`WINE_RESET_INHERITED_RT=1`, Issue #41), die ausgelieferte ist Standard-an (PR:1151-1158).

### D.5 Dokumentierte Messungen und Nichtgemessenes

**Gemessen (alle [Doku]):**
- Cubase 15/16, 64 Samples, WineASIO auf PipeWire, Quantum 64, **private Null-Senken, je 30 s**; ERR = PipeWire-Xrun-Zähler des Cubase-Knotens. Stock: ERR +4…+13 (Clicks 4-13); mit einer *früheren* Patchversion deutlich weniger; mit "final server" 0 Dropouts in je 4 Läufen vs. 15-132 pro 30 s stock (PR:1280-1293).
- Cubase 14, 64 Samples, **ein Lauf pro Zeile**, Last 3,6-5,4: ohne ntsync 2-3 Clicks bzw. ERR +2…+40, mit ntsync 0/0 in allen vier Szenarien (Sinus, HALion-Pad, Vital, Pad mit verstecktem Projektfenster). Ohne ntsync ~200 Dropouts/30 s bei Last 18. Mit ntsync auch 128 Samples sauber; Audio-Threads warten in `ntsync_schedule` statt `anon_pipe_read` (PR:1295-1308).
- Ein nativer JACK-Client auf demselben Graphen verliert bei 64 Samples ebenfalls 2-8 Perioden/Minute (PR:1306-1308), also ist ein Teil der Reste Host-/PipeWire-seitig.
- `server-new-thread-not-realtime`: 12 SINE Player, 57 FIFO-5-Threads davor, 0 danach; `audio-N` bleiben FF 80 (PR:1168-1169, am 2026-12-01).
- Unit-/Integrationstests mit `rtcheck` (PR:1264-1276).

**Ausdrücklich nicht gemessen / offen:**
- Die Xruns und der Desktop-Freeze von #41 selbst ("no JACK load test here"), und Multithread-Plugins, deren Audio-Worker sich auf die Vererbung verließen (PR:1169-1171). Der Freeze wurde nur vom Melder (mit Kernel 7.1.6, JACK) als behoben bestätigt (Issue #41).
- Der Fall "Guard und Lockup" (braucht Kernel < 6.12) und Wiederverwendung der Linux-Thread-ID: "Not verified" (Issue #40).
- Aus meiner Prüfung, **nicht dokumentiert**: Roundtrip-Latenz, Verhalten mit echter Audio-Hardware (nur Null-Senken), Pufferwerte < 64 oder andere Abtastraten als 48 kHz, 32 Ein-/32 Ausgänge, Langzeitbetrieb, Last mit vielen Plugins in Cubase, Verhalten mit `sched_rt_runtime_us` Standard (950000), Verhalten unter anderen Kerneln/Distros, die Nutzerumgebung für `RLIMIT_RTPRIO`.
- Die Messreihe ist teilweise mit "an earlier build of the patch" (PR:1283) gemacht; die Tabelle der finalen Version fehlt, nur der Satz "0 dropouts in 4 runs each" (PR:1292).

---

## E. eLicenser

**Was vstenv sagt/tut:**
- Zwei Patches machen den *Zugriff* auf den USB-Dongle möglich (PR:1695-1737, 2026-12-13): Der Treiber `SYNSOPOS` (läuft in `winedevice`) und das Control Center sprechen über benannte Pipes **unterhalb** der Geräteschnittstelle (`\\.\usb#vid_0819&pid_0101#…#{guid}\PIPE00`). Unter Windows setzt der I/O-Manager `\PIPE00` nach `FileObject->FileName`; Wine brach den Open mit `STATUS_OBJECT_NAME_NOT_FOUND` ab.
  - `server-device-names-below-driver`: Der Server öffnet bei diesem Fehler für Namen der Form `\??\<…#…>{guid}\<mehr>` die Schnittstelle allein und gibt den Rest im Create-Request weiter (Beschränkung auf Schnittstellennamen, weil eine frühere Version `\\?\Volume{…}\path` und `CreateNamedPipe` störte, PR:1708-1714).
  - `ntoskrnl-device-file-name-and-partial-mdl`: `dispatch_create` kopiert den Rest in `FileObject->FileName`; `IoBuildPartialMdl` (war ein abstürzender Stub) wird implementiert (PR:1718-1724).
  - Tests: Wines Conformance-Tests (ntoskrnl, ntdll, kernel32, hid, dinput) in frischen Prefixes mit/ohne Patch gleich; eigene Ergänzung im PnP-Test; 30 000 Open/Close ohne Speicherzuwachs (PR:1728-1736) [Doku].
  - Upstream-Stand laut Doku (geprüft 2026-12-22 von ihnen): kein Upstream-Support; Master wartet inzwischen auf den Create des Treibers (`fd_ops->create`), daher beim nächsten Bump rebase nötig (PR:1725-1728).
- Linux-seitig: `devaccess.py` schreibt per `pkexec` (nur mit Zustimmung) eine udev-Regel `70-vstenv-elicenser.rules` (`TAG+="uaccess"`, `MODE="0660"`) für USB-Vendor `0819` (`R/vstenv/devaccess.py:34-60`); Wine/`wineusb` öffnet `/dev/bus/usb/*`.
- **Wo es endet:** Das Control Center sieht den Dongle, "then closes itself" bzw. endet in `POSException in SYNSOACC`, "which is not Wine's to fix" (PR:1736-1737; `R/README.md:243`; `R/vstenv/fixes.json:37-45`). Das Projekt versucht ausdrücklich **nicht**, diesen Kopierschutz zu umgehen.
  Alternativweg laut Doku: Steinberg hat den eLicenser-Dienst im Mai 2025 abgekündigt und überführt Lizenzen zu Steinberg Licensing, das ohne Dongle über den Activation Manager funktioniert; der Nutzer registriert seinen Schlüssel im MySteinberg-Konto (dafür braucht er das Control Center auf Windows oder Mac) (`fixes.json:45`).
- **Allgemeine Wine-Lücken dahinter:** (1) Zugriff auf Gerätenamen unterhalb einer Schnittstelle (ReactOS/Windows-Semantik); (2) `IoBuildPartialMdl`; (3) `NtQueryObject` benennt weiter nur das Gerät (Doku: Windows fragt den Treiber, Wine nicht, PR:1715-1716). Das Projekt-Ziel "Cubase mit Dongle-Lizenz" ist damit **nicht** erreicht; für Cubase 14+ mit Steinberg Licensing ist es laut README nicht nötig.

---

## Allgemeine Wine-Lücken hinter den Workarounds (Kandidaten für Bugreports/Upstream-Arbeit)

Alle gelten für Wine 11.17 (Staging); Master-Stand jeweils [Doku] bzw. ungeprüft. Reihenfolge nach Eignung als eigenständiges Upstream-Thema:

1. **advapi32: Credential-Attribute** (`CredWriteW/ReadW/EnumerateW`). Klein, isoliert, testbar. Steinberg License Engine (Cubase/Dorico/HALion). Bugreport-Entwurf liegt vor (`wine-bug-reports.md:22-63`).
2. **wintrust/crypt32: korrektes `WinVerifyTrust`.** Die Doku nennt zwei Fälle, in denen Wine 11.17 Fälschungen als gültig bewertet (PR:217-221, 2026-12-28), sowie einen gültigen Fall, der als ungültig gilt (FL Studio, authenticated-attribute order, bereits upstream `a358d7ec`, bug 60231; PR:1768-1787). Sicherheitsrelevant.
3. **wintrust: SIP für PowerShell-Skripte (`.ps1`)** als mögliche Ursache für Steinbergs "preinstall.ps1: not trusted" (nur Doku-Behauptung, Ursache nicht belegt).
4. **powershell.exe-Stub meldet Erfolg für alles** (inkl. `exit 1`; PR:177-186). Betroffen: Softube, Minimal Hub, UJAM, Waves; bei Steinberg nicht ursächlich.
5. **Wine Mono: `System.Management`/WMI** (WinSW/UJAM, PR:240-247).
6. **Wine-Server: Echtzeit-Priorität.** `FIXME: handle realtime priorities`; opt-in-Staging-Patch wurde Februar 2025 entfernt. Ein Gate (Umgebungsvariable per `/proc/<pid>/environ`) ist für Upstream vermutlich nicht akzeptabel; ein Upstream-Weg müsste die Policy anders signalisieren (z. B. Prozessklasse + Rlimit). [Schluss]
7. **Wine-Server/ntdll: Vererbung der Scheduling-Policy bei Threaderzeugung** (ein Windows-Thread startet mit normaler Priorität, ein Linux-Thread erbt FIFO). Allgemein, kein Cubase-Spezifikum.
8. **configure: `ntsync` wird still weggelassen, wenn `linux/ntsync.h` fehlt.** Build-/Packaging-Thema (Ubuntu 24.04).
9. **DirectComposition** (`dcomp`): `CreateSurface/VirtualSurface`, `Scroll`, `Resize` mit Inhaltserhalt, Komposition mehrerer Visuals/Child-Targets, Alpha-Swapchains, `GetFrameStatistics`, Transform-Objekte statt `E_NOTIMPL`. (Upstream: Stub, Staging: ~65-Patch-Serie von CodeWeavers, PR:21-42.)
10. **Direct2D:** `PushLayer/PopLayer` (Opazitätsmaske), `D2D1_PRIMITIVE_BLEND_COPY`, `ID3D11Multithread`-Schutz bei Multithread-Factory, Shader-/Objekt-Caching pro Device (Performance), Dreiecksenden (bug 60115).
11. **DirectWrite:** ClearType-3x1-Textur mit nur einem Grauwert (JavaFX), `IDWriteTextAnalysisSource`-Single-Chunk-Lesefehler, Segoe-UI-Familienname für DirectWrite (GDI-Substitution reicht nicht).
12. **winex11:** nested-event-Handling bei XDND-Drop (Dialog innerhalb `IDropTarget::Drop`), WM-Restore-Race, `WM_DELETE_WINDOW` beendet offenes Menü nicht, XI2-Raw-Button-Zählung (Upstream-Fix 6aba44f1), verlorener Aktivierungsklick, Popup mit `WS_SYSMENU` als "managed", Cursor aus anderem Prozess.
13. **win32u/user32:** `BitBlt` statt `AlphaBlend` für 32-bit-Menü-Bitmaps (Alpha-Icons); sowie das Bauen von `win32u.so` im Patch-Set.
14. **combase/Windows.Globalization:** Klasse `Windows.Globalization.Calendar` fehlt; `Windows.Perception.Spatial.SpatialLocator`, `PerceptionTimestampHelper` ebenfalls (Cubase-Headtracking).
15. **Server/ntoskrnl:** Namen unterhalb einer Gerätenamensschnittstelle, `IoBuildPartialMdl`, `NtQueryObject` nach Treiber-Abfrage (eLicenser).
16. **advapi32:** `CloseThreadWaitChainSession` fehlt (HALion-Beenden zeigt Crash-Reporter, PR:272-276).
17. **winealsa:** nicht abonnierbare Sequencer-Ports (PipeWire) werden als MIDI-Ports gelistet (FL Studio; für Cubase nicht belegt).
18. **Install-Assistant/Setup.exe sieht "Windows 6.2"** (Nutzerbericht in #45): Versionsmeldung prüfen; kein Beleg aus dem Repo.

## Offene Unsicherheiten

- **Alles Behauptete aus der Doku ist ungeprüft:** Ich habe nichts gebaut, ausgeführt oder reproduziert, kein Wine-Master gelesen und die Wine-Quelle (`cred.c`, `wintrust`) nicht eingesehen. Die Ursache des Exit-Codes 231 ("not trusted") ist nur in einem Kommentar behauptet; kein Original-Log liegt im Repo.
- **Patchdateien:** vollständig gelesen habe ich nur `server-realtime-priority`, `server-new-thread-not-realtime`. Alle anderen Patches kenne ich nur aus der Beschreibung in `patches/wine/README.md`. Insbesondere `advapi32-credential-attributes-11.17.patch`, `server-device-names-below-driver-11.17.patch`, `ntoskrnl-…patch` und alle dcomp-/d2d1-Patches sind **nicht im Quelltext geprüft**.
- **GitHub-Issues:** gelesen via `gh api` (die `gh issue view`-Variante scheiterte an der Projects-Classic-Deprecation): #24, #25, #33, #40, #41, #45, #48. Nicht gelesen: #37-#38, #44, #46-#47, #50, #53, #57 u. a.
- **Cubase 15/16:** Nur Audio und Klick-/Fokus-Beobachtungen; keine Aussage zu GUI-Vollständigkeit, Absturzfreiheit, Plugin-Scan, MIDI, Export. Der Cubase-Exe-Name für 15/16 ist im Repo nirgends belegt.
- **32 Ein/32 Aus:** nirgends getestet, weder in vstenv noch von mir. Offen: Grenzen von PipeWire/JACK-Portzahl, Verhalten von Cubase bei 32/32 mit dem WineASIO-Callback, Unterschied zwischen Kanalzahl in der Registry und tatsächlich registrierten JACK-Ports (Rückgabewert nicht geprüft). Cubase selbst hat Kanalgrenzen je Version, die ich nicht geprüft habe.
- **Echtzeit:** Das tatsächliche Verhalten des Guard-Threads bei dauerhaft hoher Last (Demotion bei >80 %), die Rolle des `RLIMIT_RTPRIO` im Nutzerumfeld (vstenv setzt ihn nicht) und die Gültigkeit der Messungen (Null-Senken, wenige Wiederholungen, frühere Patchversion in einer Tabelle) sind nicht geklärt.
- **Kommentar `wineasio.py:9-10`** ("foreign environment … break Steinberg's licence"): Bedeutung unklar.
- **Rechtlich/Projektpolitisch:** Die Doku sagt, die Patches seien mit KI-Assistent entstanden und Wine nehme keinen LLM-Code an. Welche Lizenz-/Herkunftslage sich daraus für unser Projekt ergibt, habe ich nicht bewertet. Die Patches sind unter LGPL-2.1+ (PR:14-16); Teile stammen aus dem Fork `giang17/wine` und von Dritten (Adam Delman, Carl Blomqvist), Herkunft einzelner Zeilen nicht geprüft.
- **Version/Stand:** Alles bezieht sich auf Wine 11.17 (Staging, Kron4ek-Build laut Issue #45) und vstenv 0.1.344; Master-Stand der Wine-Lücken wurde vom Projekt am 2026-11-30 bzw. 2026-12-22 geprüft (`wine-bug-reports.md:3-5`, PR:1725), nicht von mir.
