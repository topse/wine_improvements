# Kandidaten für die ersten Bugreports

Stand: 2027-01-01. Quellen: `docs/bestandsaufnahme/02-dxo-analyse.md` (`02`) und `05-bugzilla-suche-dxo.md` (`05`). L4 ist seit 2026-12-30 mit einem Testprogramm **reproduziert** und als Bug 61157 eingereicht, L2 unter Wine reproduziert und unter Windows gemessen und am 2026-12-31 als Bugs 61158 und 61159 eingereicht, L1 entfällt (wird in Wine bereits bearbeitet), L5 am 2027-01-01 reproduziert und als Bug 61172 eingereicht, L3 hat den Status **Reproduktion ausstehend**. Keine der Lücken wurde bisher in einem eigenen PhotoLab-Lauf beobachtet (`05`, „Nicht geprüft"). Die Master-Prüfung in `02` bezieht sich auf Wine master mit `VERSION` „12.0-rc3" (abgerufen 2026-12-30, `02` Kopf und §9). Wine-Quelltext-Fundstellen sind Zeilenangaben dieses Abrufs und können sich verschieben.

Die Reihenfolge folgt der Kosten-Nutzen-Reihenfolge in `02` §8 (L4, L1, L2, L3, L5). Der Ablauf steht in `docs/bugreports/ablauf.md`, der Lauf in `docs/bugreports/dxo-reproduktionslauf.md`.

Belegweg (Entscheidung vom 2026-12-30): Die Kandidaten werden zuerst anwendungsunabhängig mit je einem Testprogramm unter `testprogramme/` belegt, in der Reihenfolge L4, L2, L5, L3; L1 entfällt. Ein eigener PhotoLab-Lauf ist dafür keine Voraussetzung mehr. Solange er fehlt, nennt ein Report PhotoLab nur als Angabe der Fremd-Repos.

Zur Einordnung: Bis zum Stable-Release 12.0 sind laut `04` §2 nur Regressionen und Bugfixes realistisch; neue Funktionen und Stubs haben eher danach Aussicht (Heuristik). Das beeinflusst den Zeitpunkt, nicht die Reihenfolge.

## 1. L4: `kernel32!UnregisterApplicationRecoveryCallback` fehlt

| Feld | Inhalt |
|---|---|
| Lücke | Der Export fehlt; `UnregisterApplicationRecoveryCallback(void)` (Vista+, Rückgabe `HRESULT`) soll den Callback zurücksetzen und `S_OK` liefern (`02` §4.6, §5 L4). |
| Fundstelle in Wine master | `dlls/kernel32/kernel32.spec:1594`: `# @ stub UnregisterApplicationRecoveryCallback` (auskommentiert); in `dlls/kernelbase/kernelbase.spec` kein Eintrag. Zum Vergleich existieren `RegisterApplicationRecoveryCallback` (Zeile 1288) und `UnregisterApplicationRestart` (1595) (`02` §4.6). |
| Bugzilla-Stand | Eigener Eintrag seit 2026-12-30: Bug 61157. Davor gab es keinen. Bug 60082 (UNCONFIRMED, 2026-07-28, Adobe Elements 2023) nennt den fehlenden Export als ersten Blocker, ist aber unter `mshtml` einsortiert und behandelt danach andere Fehler. Bug 43817 (CLOSED FIXED) behob das Gegenstück `RegisterApplicationRecoveryCallback` wegen PhotoLab 2 (`05`). |
| Erwartetes Symptom in PhotoLab | Absturz beim Beenden, weil `Microsoft.WindowsAPICodePack` per P/Invoke den fehlenden Export aufruft (nur Behauptung von `rschr/DxO-PhotoLab-Wine`, README Zeile 172, nicht auf diesem System gesehen; `02` §4.6). Das andere Repo beschreibt einen Hang beim Beenden; ob es dasselbe Symptom ist, ist offen (`02` §4.6, L11). |
| Beleg im Log | Ohne Zusatzkanal: `wine: Unimplemented function KERNEL32.dll.UnregisterApplicationRecoveryCallback called at address ...`. Das gilt für ein Programm, das die Funktion importiert; welche Meldung PhotoLab per P/Invoke auslöst, ist offen. |
| Windows-Referenz | Voraussichtlich nein (Funktion fehlt ganz, Soll `S_OK` laut `02` §5). Offen, ob zusätzlich der Rückgabewert bei nie registriertem Callback geprüft werden soll. |
| Zusatz | Anwendungsunabhängig prüfbar (`02` §5 L4): Testprogramme in `testprogramme/l4-unregister-recovery-callback/` (Ergebnis siehe Status). Das Testprogramm wird nicht eingereicht. Auch andere .NET-Programme können betroffen sein (`02` §4.6). |
| Status | **Reproduziert** am 2026-12-30 mit Testprogramm unter `winehq-devel` 12.0-rc3 (Ubuntu 26.10, frisches Präfix ohne Overrides, ohne Wine Mono): `GetProcAddress` liefert NULL mit `GetLastError` 127, der direkte Aufruf bricht das Programm ab. In PhotoLab nicht geprüft. Bugzilla am selben Tag erneut durchsucht: weiterhin nur die Erwähnung in 60082. **Eingereicht** am 2026-12-30 als [Bug 61157](https://bugs.winehq.org/show_bug.cgi?id=61157); Text: `entwuerfe/l4-unregister-recovery-callback.md`. |

## 2. L1: `RandomAccessStreamReference::CreateFromStream` gibt `E_NOTIMPL`

| Feld | Inhalt |
|---|---|
| Lücke | `windows.storage`: `IRandomAccessStreamReferenceStatics::CreateFromStream` und `IRandomAccessStreamReference::OpenReadAsync`. Erwartet: Die Referenz hält den Stream, `OpenReadAsync` liefert asynchron abgeschlossen einen lesbaren Stream ab Position 0 mit `IContentTypeProvider` (`02` §4.1). |
| Fundstelle in Wine master | `dlls/windows.storage/streams.c:135-143`: `FIXME ... stub!`, `*stream_reference = NULL`, `E_POINTER` bei NULL-Stream, sonst `E_NOTIMPL`. `CreateFromFile` und `CreateFromUri` (Zeilen 121-133) ebenfalls `E_NOTIMPL`. `InMemoryRandomAccessStream` wird aktiv weiterentwickelt (Commits 2026-07-06 bis 2026-07-08) (`02` §4.1). |
| Bugzilla-Stand | Bereits gemeldet, aber unter Anwendungsnamen statt Funktionsnamen: [Bug 60026](https://bugs.winehq.org/show_bug.cgi?id=60026) (Camera Raw, KI-Entrauschen) und [Bug 54963](https://bugs.winehq.org/show_bug.cgi?id=54963) (Lightroom), beide UNCONFIRMED. Die Suche nach dem Funktionsnamen findet sie nicht. Bug 56106 (CLOSED FIXED, Roon) hat nur die Klasse eingeführt (`05`). |
| Erwartetes Symptom in PhotoLab | Jeder DeepPRIME-Render im Originalpfad scheitert mit „HResult error (0x80004001): Not implemented" in `DeepRaw2RGB` (Behauptung von `dxo-linux`, `src/winrt-streamref/streamref.c` Zeilen 4-8; `rschr/DxO-PhotoLab-Wine` bestätigt dieselbe Ursache, README Zeile 165; nicht auf diesem System gesehen; `02` §4.1). `rschr/DxO-PhotoLab-Wine` umgeht es, indem es den WinML-Pfad abschaltet (`UseWindowsMLAccelerationWhenAvailable=False`, `02` §3 Nr. 15). Ob ohne diesen Schalter der Pfad auf unverändertem Wine überhaupt erreicht wird, ist offen. |
| Beleg im Log | Der HRESULT-Wert `0x80004001` und die FIXME-Zeile aus `streams.c`; Kanalname offen (`02` sagt nur, dass die Funktion ein `FIXME` loggt). |
| Windows-Referenz | Für das Symptom selbst nicht nötig, für den Content-Type ja: `02` §4.1 und §9 halten fest, dass das Windows-Verhalten (Content-Type für In-Memory-Streams) unverifiziert ist und unabhängig belegt werden sollte. Für den ersten Report reicht die Meldung der Lücke; die Messung ist nur nötig, wenn der Report ein Soll für den Content-Type nennt. |
| Zusatz | Anwendungsunabhängig prüfbar mit einem WinRT-Test auf `InMemoryRandomAccessStream` (`02` §5 L1). |
| Status | **Kein Report** (entschieden am 2027-01-01): Die Lücke wird schon bearbeitet. [Merge Request 12966](https://gitlab.winehq.org/wine/wine/-/merge_requests/12966) von Nikolay Sivov (CodeWeavers, offen seit 2026-12-13) implementiert `CreateFromStream`, `OpenReadAsync` und `CloneStream` samt Tests und nennt beide Bugs. Kein eigenes Testprogramm, keine eigene Messung. Nach der Aufnahme in Wine erneut ansehen; `CreateFromFile` und `CreateFromUri` bleiben auch dort Stubs. |

## 3. L2: `mscms` `Wcs*`-Funktionen sind Stubs

| Feld | Inhalt |
|---|---|
| Lücke | `WcsGetDefaultColorProfile`, `WcsGetDefaultColorProfileSize` und `WcsGetUsePerUserProfiles` in `mscms.dll`. Erwartet: Standardprofil je Gerät und Scope (je Gerät der Dateiname, gemessen, siehe Windows-Referenz), Größe in Bytes inklusive Terminator, Per-User-Flag (`02` §4.2, §5 L2). |
| Fundstelle in Wine master | `dlls/mscms/profile.c:1451-1456` (`WcsGetUsePerUserProfiles`), `1471-1478` (`WcsGetDefaultColorProfile`), `1483-1490` (`...Size`): jeweils `FIXME`, `SetLastError(ERROR_CALL_NOT_IMPLEMENTED)`, `return FALSE`. In `mscms.spec` Zeilen 94-97 exportiert (`02` §4.2). |
| Bugzilla-Stand | Eigene Einträge seit 2026-12-31: Bugs 61158 und 61159. Davor gab es keinen offenen. Bugs 48541 und 45861 (beide CLOSED FIXED) wurden geschlossen, als die Stubs hinzukamen; dass die Stubs fehlschlagen, ist nirgends gemeldet (`05`). |
| Erwartetes Symptom in PhotoLab | Bei jedem Start der Dialog „ICC profile is invalid" (Behauptung von `dxo-linux`, `02` §3 Nr. 2; `rschr/DxO-PhotoLab-Wine` erwähnt ihn bei `--system-wine`, README Zeile 29; nicht auf diesem System gesehen). |
| Beleg im Log | `fixme:mscms:WcsGetDefaultColorProfile ...` (Kanal `mscms`, ohne Zusatzkanal sichtbar), entsprechend für die beiden anderen. |
| Windows-Referenz | Gemessen unter Windows 11, Build 26300.10251 (`testprogramme/l2-mscms-wcs/ergebnis-windows-a.md`). **Format:** für einen Bildschirm nur der Dateiname; der volle Pfad kommt nur bei Gerät NULL mit `CPST_RGB_WORKING_SPACE` und `LCS_sRGB`. Das löst den Widerspruch der Fremd-Repos (`02` §4.2, §9) für Bildschirme zugunsten des Dateinamens. **Gerätename:** `DeviceID` und `DeviceKey` des Monitors funktionieren gleich; `\\.\DISPLAYn` und unbekannte Namen ergeben Fehler 2; NULL ergibt je nach Profiltyp Erfolg, Fehler 2 oder 87. **Kein Profil zugeordnet:** auch Windows liefert `FALSE`, aber mit `GetLastError` 2 (gemessen auf Benutzerebene). Zu kleiner Puffer: Fehler 122. `WcsGetUsePerUserProfiles` gelingt für jeden Namen außer NULL (Fehler 87). |
| Zusatz | Anwendungsunabhängig prüfbar, aber mit Windows-Referenzlauf (`02` §5 L2). |
| Status | **Unter Wine reproduziert** am 2026-12-30 mit `testprogramme/l2-mscms-wcs/` unter `winehq-devel` 12.0-rc3: Alle drei Funktionen liefern in jedem Aufruf `FALSE`, `GetLastError` 120, Ausgabeparameter unverändert. Windows verhält sich anders, beide Reports sind berechtigt. **Eingereicht** am 2026-12-31: `WcsGetDefaultColorProfile` und `...Size` als [Bug 61158](https://bugs.winehq.org/show_bug.cgi?id=61158) (`entwuerfe/l2a-default-color-profile.md`), `WcsGetUsePerUserProfiles` als [Bug 61159](https://bugs.winehq.org/show_bug.cgi?id=61159) (`entwuerfe/l2b-use-per-user-profiles.md`). In PhotoLab nicht geprüft. Bugzilla am 2026-12-31 vor dem Einreichen erneut durchsucht: kein eigener Eintrag; das Log in Bug 58617 (ON1 Photo 2025, `winevulkan`) zeigt einen Aufruf von `WcsGetDefaultColorProfile` mit dem `DeviceKey`. |

## 4. L5: `concrt140` `_Concurrent_queue_iterator_base_v4`

| Feld | Inhalt |
|---|---|
| Lücke | `Concurrency::details::_Concurrent_queue_iterator_base_v4` (und die zugehörige Concurrent-Queue-Klasse) ist in `concrt140` nicht implementiert. `_Concurrent_queue_base_v4` selbst ist implementiert (Wines `dlls/msvcp90/details.c`, geprüft 2027-01-01). |
| Fundstelle in Wine master | `dlls/concrt140/concrt140.spec:21-23` (arm/i386/win64) und 246-247: `@ stub`. Die Spec enthält insgesamt 245 `@ stub`-Einträge (`02` §4.8). |
| Bugzilla-Stand | Kein Eintrag (Suche nach dem Namen und nach `Concurrent_queue_iterator`) (`05`). |
| Erwartetes Symptom in PhotoLab | Bilder bleiben auf „Loading, please wait..." (Behauptung von `rschr/DxO-PhotoLab-Wine`, `install-dxo-photolab.sh` Zeilen 267-269, die deshalb `concrt140` auf `native,builtin` setzt; nicht auf diesem System gesehen; `02` §3 Nr. 10). |
| Beleg im Log | Ohne Zusatzkanal: `wine: Unimplemented function concrt140.dll.??0_Concurrent_queue_iterator_base_v4@... called at address ...`. Wine protokolliert den Aufruf eines `@ stub`-Exports also immer. |
| Windows-Referenz | Nicht nötig (Funktionen fehlen ganz). |
| Zusatz | Aufwand für Wine laut `02` §8 größer („eher nicht für Einsteiger"); als Report trotzdem sinnvoll, weil nur die Lücke gemeldet wird. Anwendungsunabhängig prüfbar (C++-Test, `02` §5 L5). Der Override `native,builtin` nutzt eine Microsoft-DLL und ist deshalb für den Report kein zulässiger Workaround (siehe `ablauf.md`). |
| Merge Requests | Stand 2027-01-01: keiner zur Concurrent Queue gefunden (Suche nach `concrt`, `concurrent_queue`). |
| Status | **Reproduziert** am 2027-01-01 mit `testprogramme/l5-concrt-queue-iterator/` unter `winehq-devel` 12.0-rc3: Konstruktor, Destruktor, `_Advance` und `_Assign` brechen das Programm ab; die Queue selbst (Anlegen, `_Internal_empty`, `_Internal_size`) funktioniert. MSVC war nicht nötig. Nicht geprüft: PhotoLab selbst und ein mit MSVC gebautes Programm mit `concurrent_queue`. Am 2027-01-01 von Tobias eingereicht als [Bug 61172](https://bugs.winehq.org/show_bug.cgi?id=61172), Entwurf: `entwuerfe/l5-concurrent-queue-iterator.md`. |

## 5. L3: `dxcore`-Stubs, Ergänzung zu Bug 58192

| Feld | Inhalt |
|---|---|
| Lücke | `IDXCoreAdapter::IsAttributeSupported`, `IsPropertySupported`/`GetProperty` (IsIntegrated, IsDetachable), `IsQueryStateSupported`/`QueryState` (AdapterMemoryBudget), `IsSetStateSupported`/`SetState` (AdapterMemoryReservation) (`02` §4.5, §5 L3). |
| Fundstelle in Wine master | `dlls/dxcore/dxcore.c`: `IsAttributeSupported` mit `FIXME ... stub!` und `return FALSE` (92-96); `IsPropertySupported` liefert FALSE (99-103); `get_property_size` kennt nur acht Properties (105-136); `IsQueryStateSupported`/`IsSetStateSupported` liefern FALSE, `QueryState`/`SetState` `E_NOTIMPL` (227-252) (`02` §4.5). |
| Bugzilla-Stand | Bug 58192 (UNCONFIRMED, zuletzt 2026-09-11) fordert eine erweiterte `dxcore`-Implementierung (Mesa Dozen) und ist der passende Ort, um Belege zu ergänzen. Bugs 58133 (CLOSED FIXED) und 58858 (UNCONFIRMED) wurden nur als Titel und Status gelesen (`05`). Folge: **Kommentar zu 58192**, nicht neuer Report. |
| Erwartetes Symptom in PhotoLab | PhotoLab erkennt keine GPU für die KI-Verarbeitung und bietet nur CPU; OpenCL steht nicht zur Verfügung (Behauptung von `rschr/DxO-PhotoLab-Wine`, README Zeile 162; dass dxcore die alleinige Ursache ist, ist laut `02` §4.5 nur Repo-Behauptung; nicht auf diesem System gesehen). |
| Beleg im Log | `FIXME`-Zeile aus `dxcore.c` (Kanalname offen). Welche DXCore-Aufrufe PhotoLab oder WinML tatsächlich tätigen, ist aus `02` nicht ableitbar; dazu wäre ein Log mit eigenem Aufrufbeleg nötig (offen). |
| Windows-Referenz | Ja, voraussichtlich: `02` §5 L3 nennt „Windows-Referenz nötig" für die Semantik der Auskünfte. Für den Kommentar an 58192 genügt zunächst das Log. |
| Merge Requests | Stand 2027-01-01: [12199](https://gitlab.winehq.org/wine/wine/-/merge_requests/12199) (offen, Nikolay Sivov) ergänzt `IsIntegrated`. Weitere Speicher-Properties kamen im Juli 2026 dazu. Vor einem Kommentar den dann aktuellen Stand prüfen. |
| Status | Reproduktion ausstehend |

## Später: Lücken aus vstenv

Nicht Teil der ersten Runde. Vorab ist für jede Lücke zu prüfen, ob der vstenv-Autor sie schon selbst bei WineHQ meldet (Dubletten vermeiden). **Diese Prüfung steht aus.** Bekannt ist: vstenv führt sieben Bugzilla-Einträge, die alle existieren (57833, 58922, 60115, 60231, 60290, 51870, 36958; Status in `04` §10), und sieben Bug-Entwürfe in `docs/wine-bug-reports.md` (vstenv-Repo), von denen keiner als eingereicht markiert ist (`01` §5.1); der Entwurf Nr. 5 (`winex11-zzzz-activating-click`) ist nicht einreichbar, weil sein Befund seit wine-11.18 nicht mehr zutrifft (`01` §1, Befund 1).

Cubase-relevante Lücken, deren Kontext laut `01` (`fw OK` gegen master `4b6832c74120`, 2026-12-23) bzw. `03` in Wine master unverändert besteht. Alle Aussagen über Cubase-Nutzen stammen aus der vstenv-Dokumentation und sind nicht reproduziert (`01` §8, Punkt 1):

- **`advapi32`: Credential-Attribute** (`CredWriteW`/`CredReadW`/`CredEnumerateW`): Steinberg License Engine verliert sonst das Anmelde-Token bei jedem Start. In `01` als guter Kandidat geführt, in `03` §A.1 als erste Lücke; der Bug-Entwurf liegt in vstenv (`03` §A.1). Wine-master-Prüfung: `FIXME` für Attribute in `cred.c`, laut `01` §6 bestätigt.
- **`advapi32!CloseThreadWaitChainSession` fehlt** (HALion zeigt beim Beenden den Crash-Reporter) (`03`, Liste Nr. 16; Master-Stand in `03` nur als „Doku bzw. ungeprüft" geführt, vor einem Report prüfen).
- **`Windows.Globalization.Calendar` fehlt** (Absturz im Safe-Start-Dialog von Cubase Pro/Artist; nur der Konstruktor von `headtracking.dll` wurde getestet, nicht Cubase selbst). `Windows.Perception.Spatial.SpatialLocator` und `PerceptionTimestampHelper` fehlen ebenfalls (`03` §C.3 und Liste Nr. 14). Der Patch ist in master nicht enthalten (Datei `dlls/windows.globalization/calendar.c` existiert dort nicht, `01` §2).
- **winex11: XDND-Drop** (Dialog innerhalb von `IDropTarget::Drop`, Import per Drag & Drop in Cubase), **`WM_DELETE_WINDOW` beendet offenes Menü nicht**, **WM-Restore-Race** (Cubase 14 getestet). In `01` als Kandidaten geführt; beim XDND-Patch war Fuzz 2 nötig (`01` §1, §8 Nr. 5; `03` §C.4).
- **Server: Echtzeit-Priorität**: In master gibt es nur `nice` und den `FIXME`-Kommentar `handle realtime priorities using SCHED_RR if possible` (`04` §4). Die vstenv-Lösung arbeitet mit einem Umgebungsvariablen-Gate und ist laut `03` vermutlich nicht einreichbar. Hier wäre ein Report (Feature-Wunsch mit Messung) nur sinnvoll, wenn die Messbasis stimmt; die vstenv-Messungen sind klein (`03` §D.5).
- **DirectComposition, Direct2D, DirectWrite**: dcomp in master nur Stubs (`04` §3); zugehöriger Bugzilla-Eintrag 57833 (NEW, „JUCE 8 needs dcomp"). Direct2D: Bug 60115 (`d2d_cdt_insert_segment()`, offener MR 11421). Beides sind bereits gemeldete Themen, kein Kandidat für einen neuen Report (`04` §10).
- **Install Assistant**: `WinVerifyTrust` bewertet laut vstenv-Doku zwei Fälschungen als gültig (sicherheitsrelevant) und die Ursache der Meldung „preinstall.ps1: not trusted" ist nicht belegt (`03` Liste Nr. 2 und 3). Bug 60231 (`crypt32`, UNCONFIRMED) betrifft Authenticode-Signaturen (`04` §10).
