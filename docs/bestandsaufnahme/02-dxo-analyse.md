# 02 - Analyse der DxO-PhotoLab-Projekte (Bestandsaufnahme)

Stand der Analyse: 2026-12-30. Reine Lesearbeit, nichts ausgeführt, nichts gebaut.

Abkürzungen für Fundstellen:
- **RS** = `DxO-PhotoLab-Wine` (github.com/rschr/DxO-PhotoLab-Wine, HEAD 9356449, 2026-12-24). Dateien: `README.md`, `install-dxo-photolab.sh` (RS-sh).
- **DL** = `dxo-linux` (github.com/significantwear395/dxo-linux, HEAD ccc5798, 2026-11-05). Pfade relativ zum Repo.
- **WM** = Wine master, per curl von `https://gitlab.winehq.org/wine/wine/-/raw/master/<pfad>` am 2026-12-30 abgerufen. `VERSION` meldet dort "Wine version 12.0-rc3" (so geliefert; nicht weiter hinterfragt).
- Kennzeichnung: **[geprüft]** = von mir gegen Wine master verifiziert; **[Repo-Behauptung]** = nur so im Repo beschrieben, nicht von mir verifiziert.

Beide Repos liegen unter `/var/tmp/claude/claude-1000/-home-topse-dev-projects-wine-improvements/3f3eff82-9cd5-4838-ad4e-ae20d100d32d/scratchpad/repos/`.

---

## 1. Kurzfassung

1. **Keines der beiden Repos enthält einen Patch gegen den Wine-Quelltext.** Es gibt weder `.patch`/`.diff`-Dateien noch Änderungen an Wine-C-Code. Alles wirkt von außen:
   - RS: Bash-Installer, der Winetricks/Registry/Umgebungsvariablen setzt und **Binärpatches** per eingebettetem Python auf Wine-eigene DLLs (`dxcore.dll`, `mscms.dll`) und auf DxO-DLLs/-EXE anwendet (RS-sh:355-460, 554-600, 604-655, 657-690, 693-775).
   - DL: Freestanding-C-Ersatz-/Proxy-DLLs (clang + lld-link), ein natives Linux-Inferenz-Daemon und Launcher-Skripte.
2. **Die frühere Einschätzung stimmt nur grob und ist an zwei Stellen falsch.** RS = Installer/.NET/Wine-Konfiguration stimmt, aber RS enthält zusätzlich die interessantesten Wine-Lücken (dxcore, mscms, WinRT-Registrierung, concrt140, `UnregisterApplicationRecoveryCallback`). DL = "GPU-Beschleunigung, Vulkan, DXVK, WinML-Ersatz, ONNX Runtime, CUDA/OpenVINO" stimmt, **aber** DL enthält auch Installer (`setup.sh`) und drei kleine echte Wine-Kompatibilitätsshims. Siehe Abschnitt 6.
3. **Allgemein upstream-fähig** sind nur wenige, kleine Dinge, alle als Wine-Lücken (nicht als Übernahme der Repo-Lösungen):
   - `RandomAccessStreamReference::CreateFromStream` + `OpenReadAsync` in `dlls/windows.storage` **[geprüft: auf master weiterhin `E_NOTIMPL`]**.
   - `mscms`: `WcsGetDefaultColorProfile[Size]`, `WcsGetUsePerUserProfiles` **[geprüft: auf master weiterhin Stub mit `ERROR_CALL_NOT_IMPLEMENTED`]**.
   - `dxcore`: `IsAttributeSupported`, `IsQueryStateSupported`/`QueryState`(MemoryBudget), `SetState` **[geprüft: auf master weiterhin Stubs]**.
   - `kernel32!UnregisterApplicationRecoveryCallback` fehlt **[geprüft: auskommentierter Stub in `kernel32.spec`, nicht in kernelbase]**.
   - `concrt140`: `_Concurrent_queue_iterator_base_v4` ist `@ stub` **[geprüft]**.
4. **WinML in Wine zu implementieren ist nicht realistisch als Upstream-Ziel.** Es existiert kein `dlls/windows.ai.*`-Verzeichnis auf master **[geprüft]**; `Microsoft.AI.MachineLearning.dll` ist eine Anwendungs-DLL (NuGet/Windows App SDK), keine Wine-DLL. Der kleinste allgemeine Teil sind die WinRT-Streams (siehe oben), nicht WinML.
5. **Keine Kopierschutz-Umgehung gefunden.** Beide Repos lassen die DxO-Online-Aktivierung (LicenseSpring) unverändert laufen. RS enthält einen Mechanismus, der die *Stabilität* der Host-ID sichert (kein Fälschen). DL's WinML-Bridge nimmt allerdings die von PhotoLab **im Speicher entschlüsselten** ONNX-Modelle entgegen und gibt sie an einen separaten Linux-Prozess weiter (siehe 7). Das ist kein Bruch der Lizenzprüfung, aber ein Punkt, den das Projekt bewusst bewerten sollte.
6. **Lizenz:** DL = MIT (`LICENSE:1-21`). RS = **keine Lizenzdatei** im Repo (`ls`: nur `README.md`, `install-dxo-photolab.sh`), es ist ein Fork von Furlot/Dxo-Photolab-Wine mit Merges von chawkinsuf (RS README:8; Commit dbb9fb7). Die Lizenzlage von RS ist damit ungeklärt; Code daraus nicht übernehmen.
7. Beide Repos sind sehr jung (RS 14 Commits, 2026-10-17 bis 2026-12-24; DL 8 Commits, 2026-11-01 bis 2026-11-05) und erkennbar KI-unterstützt entstanden (RS README:281-285; DL: Stil, kein Hinweis). Alle Messwerte stammen von je einem System.

---

## 2. Repo-Metadaten

| | RS (DxO-PhotoLab-Wine) | DL (dxo-linux) |
|---|---|---|
| URL | github.com/rschr/DxO-PhotoLab-Wine | github.com/significantwear395/dxo-linux |
| HEAD | 9356449, 2026-12-24 | ccc5798, 2026-11-05 |
| Commits | 14 (Furlot 2026-10-17, Chris Hawkins 2026-10-30, rschr 2026-12-19..24) | 8 (alle significantwear395, 2026-11-01..05) |
| Dateien | `README.md` 285 Z., `install-dxo-photolab.sh` 1067 Z. | 6304 Z. gesamt; größte: `src/inferd/inferd.c` 1649, `src/winml-bridge/winml.c` 1730 |
| Lizenz | keine Lizenzdatei | MIT, (c) 2026 significantwear395 (`LICENSE:1-21`) |
| Ziel-DxO | PhotoLab 9.13.1 (Upstream-Test), 10.4 (Fork-Test) (README:5-6) | PhotoLab 8 (8.22 erwähnt) + FilmPack 7 (README:1, 175) |
| Wine | Staging **11.19** hart gepinnt, privat entpackt (README:80-86; RS-sh:28) | `wine` >= 10, getestet mit wine-staging 11.x, 11.21 in Benchmark (README:12, 63) |
| DXVK / vkd3d-proton | 3.1.1 / 3.0.1 (RS-sh:29-30) | 3.1.1 / 3.1 (`setup.sh:17-18`) |
| Weitere | .NET 4.8 (winetricks), vcrun2022, WebView2 | .NET 4.8, vcrun2022, d3dcompiler_47, corefonts; OpenVINO 2026.4.1, ONNX Runtime 1.29.0, CUDA 13.4 (README:63) |
| Plattform | Ubuntu 26.04 / Linux Mint 27 (apt-spezifisch) | CachyOS/Arch-Beispiele, distributionsneutraler |

Hinweis: RS pinnt Wine exakt auf 11.19, weil der dxcore-Binärpatch Original-Bytes prüft (README:80). DL baut dagegen den mscms-Proxy gegen die Exportliste der jeweils installierten Wine-`mscms.dll` (`src/mscms-proxy/build.sh:17-20`).

---

## 3. Tabelle der Bauteile

Kategorien: A allgemeine Windows-API-Implementierung, B allgemeiner Wine-Bugfix, C allgemeine Linux-Integration, D anwendungsspezifischer Workaround, E externe Ersatzimplementierung, F Installer/Deployment, G bereits upstream/überflüssig.

| # | Repo | Bauteil | Art | Problem / Ursache | Kat. | Upstream-Potenzial |
|---|---|---|---|---|---|---|
| 1 | DL | `src/winrt-streamref` -> `dxo-winrt-streamref.dll` | Ersatz-WinRT-DLL, per Registry `DllPath` für eine einzelne Klasse; leitet alles Übrige an Wines `windows.storage.dll` weiter | `RandomAccessStreamReference.CreateFromStream` = `E_NOTIMPL` (0x80004001) in Wine; WinML lädt Modelle darüber | **A** (Lücke) / Umsetzung E | **hoch, klein**: Funktion in `dlls/windows.storage` implementieren (Conformance-Test machbar). Lücke auf master **[geprüft]** noch offen |
| 2 | DL | `src/mscms-proxy` -> `mscms.dll` im PhotoLab-Ordner | Proxy-DLL, 3 Exporte überschrieben, 101 weitergeleitet an Wines `mscms.dll`; per-App-Override `native,builtin` | `WcsGetDefaultColorProfile`, `...Size`, `WcsGetUsePerUserProfiles` sind Wine-Stubs -> PhotoLab zeigt bei jedem Start "ICC profile is invalid" | **A** | **hoch, klein**, Lücke **[geprüft]** offen. Die Proxy-Logik liefert nur ein fest verdrahtetes sRGB; echte Implementierung bräuchte Profilverwaltung (Registry/Dateien) |
| 3 | DL | `src/d3d9-fullpresent` -> `d3d9.dll` im PhotoLab-Ordner | Proxy vor **DXVK**-`d3d9.dll`, patcht COM-vtables (`Present`, `PresentEx`, `CreateDevice*`, Swapchain) und verwirft Dirty-Rects | WPF (D3D9, `D3DSWAPEFFECT_COPY`, Teil-Present) + DXVK-Swapchain-Ring -> veraltete Bildinhalte, Flackern | **D** (und DXVK-Thema, nicht Wine) | **kein Wine-Upstream**. Allenfalls DXVK-Issue/-Patch; nicht Teil von Wine |
| 4 | DL | `src/winml-bridge` -> `Microsoft.AI.MachineLearning.dll` | Ersatz der anwendungseigenen WinML-DLL (1730 Z. C): implementiert die WinRT-Klassen und leitet über AF_UNIX-Socket an Daemon; sonst Durchreichung an `...orig.dll` | WinML -> DirectML -> vkd3d-proton ist auf Wine langsam (generische HLSL-Shader, keine Metacommands) | **E** (+ D) | **kein Upstream**. WinML ist keine Wine-DLL (siehe 4.4) |
| 5 | DL | `src/inferd` -> `dxo-inferd` | natives Linux-Daemon (ONNX Runtime CUDA/CPU, OpenVINO GPU/NPU) | Inferenz auf Linux-Treibern statt Windows-Pfad; schreibt `ConvTranspose`-`auto_pad=SAME` für CUDA-EP um | **E** / C | kein Upstream; als eigenständiges Projekt denkbar |
| 6 | DL | `bin/dxo-env.sh`, `bin/photolab`, `bin/filmpack`, `share/*.desktop` | Launcher | GPU-Auswahl (`DXVK_FILTER_DEVICE_NAME`), DPI-Sync, Wayland-Treiber (DISPLAY ausblenden), Exit-Watchdog (Prozess killen nach Log-Zeile), Pfadkonvertierung | **C** + **D** | gering. Exit-Hang-Ursache (WPF/WebView2-Teardown) unerforscht; wäre als Wine-Bug nur mit Reproduktion nutzbar |
| 7 | DL | `setup.sh` | Installer | Prefix, winetricks, DXVK/vkd3d-proton-Download, Shims bauen/installieren, Registry-Overrides | **F** | kein Upstream |
| 8 | DL | `tools/*` | Test/Bench | `dml_test.py`, `run-dml-test.sh` (Windows-Python + onnxruntime-directml im Prefix), `gpu-time.sh`, `make-bench-model.py` | Hilfsmittel | `dml_test.py` als Smoke-Test für DirectML-auf-vkd3d interessant (für vkd3d-proton, nicht Wine) |
| 9 | RS | `step_prefix`/`dotnet48`/`vcrun2022`/`winetricks-misc`/`webview2` | Installer | .NET 4.8, VC++ 2022 (direkter Download, da winetricks-Verb scheitert), Windows 11 24H2 in der Registry, WebView2 | **F** | kein Upstream |
| 10 | RS | `concrt140` auf `native,builtin` (RS-sh:267-269) | DLL-Override | Wines `concrt140` hat `_Concurrent_queue_iterator_base_v4` als Stub -> Bilder bleiben auf "Loading, please wait..." | **B/A** | **mittel**: Lücke **[geprüft]**: Spec markiert Symbol als `@ stub` (dlls/concrt140/concrt140.spec:21-23). Implementierung gehört in `msvcp`/`concrt`-Bereich; Aufwand höher |
| 11 | RS | MSI-Patch in `step_photolab` (RS-sh:284-324) | Installer-Eingriff | Zwei MSI-Aktionen (`CheckWindowsAppSDKRuntime`, `SetIsWebView2RuntimeRequired`) werden per `msidb` auf Bedingung 0 gesetzt | **D/F** | gering (Ursache der Fehler nicht untersucht) |
| 12 | RS | `gpu-dxcore` / `patch_dxcore.py` (RS-sh:355-481) | Byte-Patch an Kopie von Wines `dxcore.dll`; als native DLL im PhotoLab-Ordner | Wines DXCore-Stubs: PhotoLab erkennt keine GPU -> nur CPU, kein OpenCL | **A** (Lücke) | **hoch**, Lücke **[geprüft]** offen (siehe 4.5). Patch selbst (Maschinencode) nicht verwertbar; die gewünschte Semantik ist klar |
| 13 | RS | `winml`-Schritt: Registry `ActivatableClassId\...` (RS-sh:484-506) | Registry | Registriert WinRT-Klassen der **mitgelieferten** `Microsoft.AI.MachineLearning.dll` (Namen via `strings` extrahiert) | **D/F** | kein Upstream (Windows-App-SDK-Ersatz im Kleinen) |
| 14 | RS | `patch-bootstrap` (RS-sh:554-600) | Byte-Patch an DxO-DLL | `Microsoft.WindowsAppRuntime.Bootstrap.dll`: `MddBootstrap*` liefern `xor eax,eax; ret` (Erfolg) | **D** | kein Upstream. Zeigt aber Bedarf: Windows App SDK Bootstrap unter Wine |
| 15 | RS | `user-settings` / `fix-user-config.py` (RS-sh:864-935) | Konfigdatei-Edit | `UseWindowsMLAccelerationWhenAvailable=False`: PhotoLab nutzt ONNX Runtime-Engine statt WinML | **D** | kein Upstream; **vermeidet** die WinRT-Lücke aus Bauteil 1 |
| 16 | RS | `ui` (RS-sh:508-552) | Registry + Font | WPF-Software-Rendering (`DisableHWAcceleration=1`, "sonst schwarze Menüs"), Selawik als "Segoe UI" | **D** | gering. Die schwarzen Menüs sind als Wine-/wined3d- oder DXVK-Fehler untersucht werden werden (siehe Lücke L7) |
| 17 | RS | `patch-codepack` (RS-sh:604-655) | .NET-IL-Patch (Mono.Cecil) | PhotoLab ruft beim Beenden `kernel32!UnregisterApplicationRecoveryCallback` -> existiert in Wine nicht -> Absturz | **A** (Lücke) | **hoch, trivial**, **[geprüft]** offen (siehe 4.6) |
| 18 | RS | `patch-dpi` (RS-sh:657-691) | Byte-Patch an DxO-EXE-Manifest | Per-Monitor-DPI-Awareness -> "system", weil Wine 96 dpi je Monitor meldet | **D** (Ursache: Wine) | mittel als Wine-Thema "Per-Monitor-DPI unter Wine/Wayland"; Patch selbst nein |
| 19 | RS | `patch-mscms` (RS-sh:693-775) | Byte-Patch an **privater Kopie** von Wines `mscms.dll` | wie Bauteil 2; die drei Funktionen liefern festen Dateinamen `DxO Display.icm` | **A** | siehe Bauteil 2. Funktioniert nur mit privatem Wine (nicht `--system-wine`) |
| 20 | RS | `pin-disk.py` (RS-sh:777-862) | Launcher-Vorlauf (UDisks-Signal per `busctl`) | Wine vergibt der Platte von `C:` bei mehreren Platten unterschiedliche Seriennummern -> DxO-Host-ID ändert sich -> Neu-Aktivierung | **B** (Wine-Bug `mountmgr`) | **mittel-hoch**, wenn reproduzierbar: **[Repo-Behauptung]**, nicht geprüft (siehe 4.7) |
| 21 | RS | Launcher: `KRB5CCNAME`, `WEBVIEW2_ADDITIONAL_BROWSER_ARGUMENTS`, `VK_DRIVER_FILES` (RS-sh:936-1000) | Umgebung | Kerberos->NTLM-Fallback scheitert (`SEC_E_BUFFER_TOO_SMALL`) -> Export hängt; WebView2 ohne Sandbox/GPU; llvmpipe nicht als "WARP" | **B** (Kerberos) / **D** | Kerberos-Fall **mittel**: **[Repo-Behauptung]** (README:204) |
| 22 | RS | `step_system`/`install_local_wine` (RS-sh:153-238) | Installer | WineHQ-Repo, privates Wine-Staging-11.19 aus `.deb`, `winbind`/`ntlm_auth` | **F** | kein Upstream |
| 23 | RS | `step_dxvk_vkd3d` (RS-sh:336-353) | Installer | DXVK/vkd3d-proton kopieren; `msedgewebview2.exe` bekommt builtin-DLLs (DXVK kennt `CreateSwapChainForComposition` nicht) | **F/D** | gering; Hinweis auf DXVK-Lücke |

---

## 4. Detailabschnitte

### 4.1 DL: `winrt-streamref` (E, Lücke A)

- **Was:** 357 Z. freestanding C (`src/winrt-streamref/streamref.c`). Exportiert `DllGetActivationFactory`/`DllCanUnloadNow` (streamref.c:340-355). Für `Windows.Storage.Streams.RandomAccessStreamReference` liefert es eine eigene Fabrik; alle anderen Klassen und `ActivateInstance`/`CreateFromFile`/`CreateFromUri` werden an Wines `windows.storage.dll` durchgereicht (streamref.c:92-108, 292-328).
- **Registrierung:** `setup.sh:117-120` setzt `HKLM\Software\Microsoft\WindowsRuntime\ActivatableClassId\Windows.Storage.Streams.RandomAccessStreamReference\DllPath` auf `C:\windows\system32\dxo-winrt-streamref.dll`.
- **Funktion:** `CreateFromStream` fragt `IRandomAccessStream` ab und kapselt es; `OpenReadAsync` liefert eine bereits abgeschlossene `IAsyncOperation<IRandomAccessStreamWithContentType>` mit einem Klon des Streams (Position 0) und `IContentTypeProvider` ("application/octet-stream") (streamref.c:242-266, 315-326).
- **Problem laut Repo:** Wine 11 liefert `E_NOTIMPL`; jeder DeepPRIME-Render im Originalpfad schlägt mit "HResult error (0x80004001): Not implemented" in `DeepRaw2RGB` fehl (streamref.c:4-8; DL README:114). RS bestätigt unabhängig dieselbe Ursache (RS README:165; RS-sh `fix-user-config.py`-Docstring), und umgeht sie durch Abschalten von WinML.
- **Wine-Prüfung [geprüft, master]:** `dlls/windows.storage/streams.c:135-143`: `random_access_stream_reference_statics_CreateFromStream` loggt `FIXME(... stub!)`, setzt `*stream_reference = NULL`, gibt `E_POINTER` bei NULL-Stream, sonst `E_NOTIMPL`. `CreateFromFile`/`CreateFromUri` ebenfalls `E_NOTIMPL` (streams.c:121-133). `DllGetActivationFactory` kennt `RandomAccessStreamReference` und `InMemoryRandomAccessStream` (main.c). Die Klasse `InMemoryRandomAccessStream` wird aktiv weiterentwickelt: letzte Commits 2026-07-06 bis 2026-07-08 (`ReadAsync`, `Seek`, `get_Position`, `put_Size`) laut GitLab-API, `dlls/windows.storage/streams.c`. Damit ist die Voraussetzung (lesbarer In-Memory-Stream) vorhanden.
- **Allgemeine Formulierung der Lücke (L1):** `windows.storage.dll`: `IRandomAccessStreamReferenceStatics::CreateFromStream(IRandomAccessStream*, IRandomAccessStreamReference**)` und `IRandomAccessStreamReference::OpenReadAsync()` -> `IAsyncOperation<IRandomAccessStreamWithContentType>`. Erwartetes Windows-Verhalten: Referenz hält den Stream, `OpenReadAsync` liefert (asynchron abgeschlossen) einen lesbaren Stream, Position 0, der `IContentTypeProvider` (ContentType; für Stream-Quellen leer bzw. von der Quelle) bereitstellt.
- **Schwächen der Repo-Lösung (für Upstream nicht übernehmbar):** Content-Type fest "application/octet-stream" (streamref.c:214; unklar, was Windows für In-Memory-Streams liefert, **unverifiziert**); GUID `IID_IAsyncOpRASWithCT` (streamref.c:61) ist ein parametrisierter IID, der per Hash entsteht und hier hartkodiert ist (Quelle/Prüfung unklar); `Cancel`/`Close` ohne Funktion; `GetIids` leer; `fac_AddRef/Release` statisch. Wines eigener Code nutzt `DEFINE_IINSPECTABLE`-Makros, `async.c` und generierte IDL-Interfaces (`windows.storage/Makefile.in`: `async.c`, `async_private.idl`, `streams.c`); eine Upstream-Implementierung würde diese Infrastruktur nutzen, nicht den Code aus DL.
- **Upstream-Bewertung:** Klein (grob 50-150 Zeilen in vorhandener Infrastruktur), gut testbar (Conformance-Test in `dlls/windows.storage/tests`, falls vorhanden **[nicht geprüft]**). Beste Kandidatin für einen ersten Wine-Beitrag aus diesem Bestand. Die Methode stammt aber aus einem Reverse-Engineering von **WinML-Verhalten**; Referenzverhalten sollte unabhängig durch einen Windows-Test (oder MS-Doku) belegt werden.

### 4.2 DL: `mscms-proxy` (A)

- **Was:** `src/mscms-proxy/mscms_proxy.c` (115 Z.), `build.sh` erzeugt Trampoline für alle Exporte von Wines `mscms.dll` (Exportnamen per `winedump -j export`, build.sh:17-20), überschreibt drei (`OVERRIDES`, build.sh:15). Die Proxy-DLL liegt im PhotoLab-Ordner und lädt die echte `mscms.dll` per vollem Pfad aus `system32` (mscms_proxy.c:25-38).
- **Registrierung:** `setup.sh:122-125`: Kopie nach `$DXO_PL_DIR/mscms.dll` und `HKCU\Software\Wine\AppDefaults\DxO.PhotoLab.exe\DllOverrides mscms = native,builtin`.
- **Funktionen:** `WcsGetDefaultColorProfileSize` -> Größe des Pfads; `WcsGetDefaultColorProfile` -> `%SystemRoot%\system32\spool\drivers\color\sRGB Color Space Profile.icm` oder `$DXO_DISPLAY_ICC`; `WcsGetUsePerUserProfiles` -> `FALSE` (mscms_proxy.c:58-89, 97-104). Argumente `scope/device/type/subtype/id` werden ignoriert (mscms_proxy.c:64, 76).
- **Wine-Prüfung [geprüft, master]:** `dlls/mscms/profile.c:1451-1456` (`WcsGetUsePerUserProfiles`), `1471-1478` (`WcsGetDefaultColorProfile`), `1483-1490` (`WcsGetDefaultColorProfileSize`): jeweils `FIXME`, `SetLastError(ERROR_CALL_NOT_IMPLEMENTED)`, `return FALSE`. In `dlls/mscms/mscms.spec:94-97` sind sie als `stdcall` exportiert (also Stubs im Code, nicht in der Spec). Noch ganz offen sind u. a. `WcsSetDefaultColorProfile`, `WcsAssociateColorProfileWithDevice`, `WcsEnumColorProfiles` (`@ stub`, mscms.spec:87-105).
- **Allgemeine Lücke (L2):** `mscms.dll`: `WcsGetDefaultColorProfileSize/ WcsGetDefaultColorProfile (scope, device_name, type, subtype, profile_id, ...)` und `WcsGetUsePerUserProfiles(device, class, BOOL*)`. Erwartetes Windows-Verhalten: für ein Display-Gerät (`CPT_ICC`, `CPST_*`) liefert die Funktion den **Dateinamen** (nicht den vollen Pfad) des Standardprofils aus der Profilzuordnung; Größe in Bytes inkl. Terminator.
- **Beobachtung zur Korrektheit:** DL gibt den **vollen Pfad** zurück (mscms_proxy.c:341-356), RS nur den **Dateinamen** `DxO Display.icm` (RS-sh:693-775). Ob Windows Dateinamen oder Pfade liefert, habe ich nicht gegen die MS-Doku geprüft; welcher Wert PhotoLab tatsächlich akzeptiert, ist aus den Repos nicht ableitbar (RS README:248 erwähnt, PhotoLab akzeptiere ein ersetztes `DxO Display.icm` unter Umständen nicht). **Unverifiziert.**
- **Upstream-Bewertung:** Kleiner, realistischer Beitrag, aber sinnvoll nur mit Test/Windows-Referenz. Minimal: `WcsGetUsePerUserProfiles` -> TRUE/`FALSE` mit definiertem Wert; Default-Profil -> sRGB-Profilname aus `GetColorDirectory`. Tiefere Implementierung (Gerätezuordnung, Wayland/X11-Monitorprofile) wäre groß.

### 4.3 DL: `d3d9-fullpresent` (D, DXVK-Thema)

- **Was:** `src/d3d9-fullpresent/d3d9_proxy.c` (199 Z.). Lädt DXVKs `d3d9.dll` per vollem Pfad (d3d9_proxy.c:47-59), patcht die vtables der zurückgegebenen COM-Objekte per `VirtualProtect` (d3d9_proxy.c:64-73) und ruft `Present`/`PresentEx`/`IDirect3DSwapChain9::Present` mit `NULL`-Rechtecken auf (98-116). Slot-Nummern hartkodiert (76-80) und mit der Annahme, DXVK nutze **eine** C++-Klasse für `Device9`/`Device9Ex` (146-151, 178-181).
- **Problem laut Repo:** WPF nutzt `D3DSWAPEFFECT_COPY` und ruft `Present(rect, rect, hwnd, dirtyRegion)`; DXVK kopiert nur den Teil in das nächste Swapchain-Bild (Ring), der Rest zeigt Altinhalt -> Flackern/hängende Hover-Zustände (d3d9_proxy.c:3-9; DL README:118, dort zusätzlich "fällt auf GDI zurück ... StretchBlt").
- **Einordnung:** Die Ursache liegt in **DXVK** (Swapchain-Semantik), nicht in Wine. DL begründet auch, dass Wines eigener `d3d9`/wined3d "transparente Fenster schwarz zeichnet" (`setup.sh:86-88`) und deshalb DXVK genommen werden muss. **[Repo-Behauptung]**, nicht geprüft; RS schaltet WPF-HW-Beschleunigung stattdessen ab (RS-sh:508-512, "black menus"). Beide Repos beobachten also dasselbe Grundproblem ("schwarze Popups/Menüs" bei WPF-HW-Rendering), lösen es entgegengesetzt.
- **Allgemeine Frage (L7):** "WPF unter Wine: Layered-/Popup-Fenster mit D3D9-Swapchain werden schwarz" (Wine-wined3d) und "D3D9 `Present` mit Dirty-Rect und `D3DSWAPEFFECT_COPY` unter DXVK". Der erste Teil wäre prüfbar gegen Wine (Wine-eigener d3d9 + `WS_EX_LAYERED` + `UpdateLayeredWindow`/GDI-Kopie); in dieser Analyse **nicht geprüft**.
- **Upstream-Potenzial:** Wine: nur mit separater Reproduktion (Wine-Bugzilla/Test, ohne DxO). DXVK: eigenes Projekt; ein generischer Fix dort wäre sinnvoller als ein anwendungsbezogener Proxy.

### 4.4 DL: `winml-bridge` + `inferd` (E)

- **Was:** `src/winml-bridge/winml.c` (1730 Z.), `rt.c`/`rt.h` (COM-Framework), `client.c` (Socket-Client), `gen_iids.py`/`winml_iids.h` (generierte IIDs), `test/winml_test.c`. Ersetzt `Microsoft.AI.MachineLearning.dll` im PhotoLab-Ordner; Original wird in `Microsoft.AI.MachineLearning.orig.dll` verschoben (`bin/dxo-env.sh:317-325`, erkennt die Bridge per `grep -qa 'winml-bridge: '`). `DllGetActivationFactory` bedient `LearningModel`, `LearningModelDevice`, `LearningModelSession`, `LearningModelSessionOptions`, `LearningModelBinding` und zwölf Tensor-Typen (winml.c:1667-1699). Ohne erreichbaren Daemon (`DXO_INFERD_SOCKET`) -> Durchreichung an Original (winml.c:1655-1665, 1673-1678). `MLCreateOperatorRegistry`: "custom operators are not supported by the bridge" (winml.c:1709-1713).
- **Daemon:** `src/inferd/inferd.c` (1649 Z.), Protokoll in `protocol.h` (HELLO, LOAD_MODEL, CREATE_SESSION, RUN, FREE_*). Parst ONNX-Protobuf-Header selbst (inferd.c:84-140). Backends `cuda`, `cpu` (ONNX Runtime), `gpu`, `npu`, `ov-cpu` (OpenVINO C-API) (inferd.c:5-16). Schreibt `ConvTranspose`-Knoten mit `auto_pad=SAME_*` zu expliziten Pads um (inferd.c:426, 1158-1346), weil das CUDA-EP sie auf die CPU zurückfallen lässt (DL README:82).
- **Funktionsgrenze:** Nur CPU-Tensoren über die Grenze (`ITensorNative`/`IMemoryBufferByteAccess`); D3D12-Ressourcen werden nicht unterstützt (winml.c:6-8; DL README:122). `LearningModelDevice` aus D3D12-Queue wird akzeptiert, aber nicht genutzt.
- **Problem:** Laut README 2-4x schneller als DirectML auf vkd3d-proton (DL README:6, Benchmarks 61-96) - Messwerte **[Repo-Behauptung]**, ein System (Core Ultra 7 255H + RTX 5060).
- **Warum kein Wine-Upstream:**
  1. `Microsoft.AI.MachineLearning.dll` ist eine **Microsoft-Komponente, die die Anwendung mitliefert** (RS-sh:484-506 liest die Klassen aus der DxO-DLL). Wine liefert sie nicht und müsste sie nicht liefern; auf master existiert kein `dlls/windows.ai*`-Verzeichnis **[geprüft: Verzeichnisliste `dlls/` via GitLab-API, keine Treffer für `windows.ai`/`machinelearning`]**.
  2. Die eigentliche Arbeit (ONNX-Auswertung) ist Linux-seitig und nicht Wine-Aufgabe.
  3. Der Bridge-Teil ist eine geschlossene, DxO-spezifische API-Teilmenge (z. B. nur die in PhotoLab genutzten Methoden, andere `NOTIMPL`, winml.c:36-37).
- **Kleinster allgemeiner Teil (falls überhaupt):** Die WinRT-Streams (4.1) und generisch die korrekte Funktion von `RoGetActivationFactory`/Registrierung für App-eigene WinRT-Klassen (funktioniert laut RS bereits per Registry, RS-sh:484-506). Ein "WinML in Wine" wäre ein sehr großer Eigenaufwand, hängt von DirectML ab (nicht Teil von Wine; DirectML kommt als Windows-DLL) und wäre ohne Windows-Binärabhängigkeiten nicht prüfbar. **Als Upstream-Ziel nicht realistisch.** Realistischer wäre ein eigenes, von Wine unabhängiges Projekt oder ein Beitrag zu vkd3d-proton (fehlende Features, auf denen DirectML-Metacommands aufbauen).
- **Besonderheit (Vorsicht):** `read_stream_ref` liest das von PhotoLab bereitgestellte, im Speicher **entschlüsselte** Modell vollständig aus (winml.c:1041-1110) und sendet es per `LOAD_MODEL` an den Daemon (`protocol.h`: "u64 len, bytes (ONNX ModelProto)"). Siehe Abschnitt 7.

### 4.5 RS: `gpu-dxcore` (A)

- **Was:** `install_dxcore_patcher` (RS-sh:355-458) schreibt `patch_dxcore.py`, das eine **Kopie** von Wines `dxcore.dll` anhand der COFF-Symbole byte-patcht und als native DLL in den PhotoLab-Ordner legt (RS-sh:466-482). Jeder Patch prüft Original-Bytes und bricht bei Abweichung ab (RS-sh:392-400).
- **Patches laut Docstring (RS-sh:357-368):** `IsAttributeSupported` -> immer TRUE; `GetProperty` (unbekannte Property-IDs) -> 0/`S_OK` statt `DXGI_ERROR_INVALID_CALL` (IsIntegrated, IsDetachable); `IsQueryStateSupported` -> TRUE für `AdapterMemoryBudget`; `QueryState(MemoryBudget)` -> Budget = VRAM, Reservierung = VRAM/2; `IsSetStateSupported` -> TRUE für `AdapterMemoryReservation`; `SetState(Reservation)` -> `S_OK`. Außerdem Marker "Wine builtin DLL" im PE-Header gelöscht (RS-sh:454). Zusätzlich Registry `HKCU\Software\Wine\Direct3D\VideoMemorySize` aus `nvidia-smi` (RS-sh:476-481).
- **Folge ohne Patch:** PhotoLab bietet nur CPU für KI; OpenCL nicht verfügbar (RS README:162).
- **Wine-Prüfung [geprüft, master `dlls/dxcore/dxcore.c`]:**
  - `dxcore_adapter_IsAttributeSupported` -> `FIXME ... stub!`, `return FALSE` (dxcore.c:92-96).
  - `dxcore_adapter_IsPropertySupported` -> FALSE (99-103).
  - `get_property_size` kennt nur `InstanceLuid`, `DriverVersion`, `HardwareID`, `DedicatedAdapterMemory`, `DedicatedSystemMemory`, `SharedSystemMemory`, `IsHardware`, `DriverDescription`; alles andere `DXGI_ERROR_INVALID_CALL` (dxcore.c:105-136).
  - `IsQueryStateSupported`/`IsSetStateSupported` -> FALSE; `QueryState`/`SetState` -> `E_NOTIMPL` (dxcore.c:227-252).
  - `GetFactory` -> `E_NOTIMPL` (dxcore.c:255-258); weitere Stubs bei `RegisterEventNotification` etc.
- **Allgemeine Lücke (L3):** `dxcore.dll` `IDXCoreAdapter`: `IsAttributeSupported(DXCORE_ADAPTER_ATTRIBUTE_D3D12_GRAPHICS / _CORE_COMPUTE ...)` müsste TRUE liefern, wenn der Adapter D3D12 unterstützt; `IsPropertySupported`/`GetProperty` für `IsIntegrated`, `IsDetachable` ([Unterscheidung integrierte/dedizierte GPU]); `QueryState(AdapterMemoryBudget)` -> `DXCoreAdapterMemoryBudget {budget, currentUsage, availableForReservation, currentReservation}`; `SetState(AdapterMemoryReservation)`. Diese Semantik wird von WinML/DirectML-Anwendungen erwartet.
- **Wichtig:** Der **Befund** (welche DXCore-Aufrufe PhotoLab/WinML tatsächlich tätigt und was sie als Antwort brauchen) ist wertvoll und für einen echten Patch brauchbar; der **Code** (x86-64-Maschinencode für eine bestimmte Wine-Build) ist es nicht. "Immer TRUE" und "Property = 0" sind keine korrekten Implementierungen: ein Upstream-Patch müsste `IsAttributeSupported` anhand der Adapter-Fähigkeiten beantworten, `IsIntegrated` aus DXGI/Vulkan ableiten, und Speicherbudget aus `wined3d`/Vulkan (`VK_EXT_memory_budget`) beziehen.
- **Risiko:** dxcore ist nur ein Teil des WinML-Pfads; der Zusammenhang "ohne dxcore-Patch nur CPU" ist **[Repo-Behauptung]**.

### 4.6 RS: `patch-codepack` (A) - `UnregisterApplicationRecoveryCallback`

- **Was:** Mit Mono.Cecil (Download .NET 8 SDK + NuGet, RS-sh:604-655) wird in `Microsoft.WindowsAPICodePack.dll` die Methode `ApplicationRestartRecoveryManager.UnregisterApplicationRecovery` geleert. Grund: PhotoLab ruft beim Beenden `kernel32!UnregisterApplicationRecoveryCallback`, das Wine nicht hat -> Absturz (RS README:172).
- **Wine-Prüfung [geprüft, master]:** `dlls/kernel32/kernel32.spec:1594`: `# @ stub UnregisterApplicationRecoveryCallback` (auskommentiert), im Gegensatz zu `RegisterApplicationRecoveryCallback` (kernel32.spec:1288) und `UnregisterApplicationRestart` (1595). In `dlls/kernelbase/kernelbase.spec` gibt es keinen Eintrag zu `UnregisterApplicationRecoveryCallback`; dort nur das auskommentierte `GetApplicationRecoveryCallback` (Zeile 426).
- **Allgemeine Lücke (L4):** `kernel32!UnregisterApplicationRecoveryCallback(void)` (Windows Vista+; liefert `HRESULT`). Trivial implementierbar (analog `UnregisterApplicationRestart`). **Hoher Nutzen/Aufwand-Quotient**, auch weitere Anwendungen betroffen (Absturz beim Beenden nach .NET-P/Invoke). Hinweis: Es ist **nicht** geprüft, ob `RegisterApplicationRecoveryCallback` in Wine mehr als ein Stub ist.
- **Zusammenhang mit DL:** DL kennt dieses Problem nicht, beschreibt aber einen "Hang beim Beenden" (`bin/photolab:~16-40`, Exit-Watchdog), den es mit Prozess-Kill löst. **Ob beide dasselbe Symptom sind, ist unbekannt** (RS: Absturz; DL: Deadlock im WPF-Teardown nach "Closing service 'ServiceLocator'"). PhotoLab 8 (DL) vs. 9/10 (RS) kann die Ursache verschieben.

### 4.7 RS: Host-ID / `pin-disk.py` (B?)

- **Behauptung (RS README:212; RS-sh:781-785):** DxO-Lizenz-ID enthält die Seriennummer der Platte von `C:`. Wine 11.19 weist `C:` die Seriennummer "der zuletzt verarbeiteten festen Platte mit gemountetem Volume" zu, weil `mountmgr.sys` `st_rdev` von Mountpoints vergleicht, die für Verzeichnisse immer 0 sind. Bei mehreren Platten kann sich die Seriennummer ändern -> Lizenz-Neuaktivierung ("License does not belong to this device").
- **Maßnahme:** Vor jedem Start sendet `pin-disk.py` per `busctl` ein UDisks-`PropertiesChanged`-Signal ohne tatsächliche Änderung für die Partition des Prefix; danach prüft es per `wmic diskdrive get serialnumber`, ob Wine die richtige Platte meldet (RS-sh:777-862).
- **Bewertung:** **Nicht verifiziert.** Wenn die Beschreibung der Wine-Ursache (`mountmgr` `st_rdev`-Vergleich) zutrifft, ist das ein echter, anwendungsunabhängiger Wine-Bug (Laufwerk-C-Seriennummer instabil), der ohne Hack über einen Patch in `dlls/mountmgr.sys` lösbar wäre. Das wäre ein **hochwertiger Upstream-Kandidat**, sofern reproduzierbar (Test: Seriennummer von `C:` bei zwei gemounteten Platten, mehrere Prefix-Starts). Prüfauftrag für Folgearbeit, kein Befund.
- **Lizenz-Relevanz:** siehe 7. Der Mechanismus macht die Host-ID **stabil**, er fälscht keine fremde ID.

### 4.8 RS: sonstige Wine-nahe Befunde

- **concrt140 (B/A):** RS-sh:267-269 erzwingt `native,builtin` für `concrt140`, "Wine's concrt140 lacks `Concurrency::details::_Concurrent_queue_iterator_base_v4`". **[geprüft]** `dlls/concrt140/concrt140.spec:21-23` (arm/i386/win64) und 246-247: `@ stub`. Die Lücke ist real. Allgemeine Formulierung (L5): `concrt140.dll`/`msvcp`-Familie: `Concurrency::details::_Concurrent_queue_base_v4`/`_Concurrent_queue_iterator_base_v4` (TBB-abgeleitete Concurrent-Queue). Es ist **nicht geprüft**, ob `_Concurrent_queue_base_v4` selbst implementiert ist. Das spec enthält insgesamt 245 `@ stub`-Einträge.
- **Windows-Version (D):** RS setzt `win11` und trägt in `HKLM\...\CurrentVersion` Build 26100 / 24H2 / "Windows 11 Pro" ein (RS-sh:272-282). Begründung: PhotoLab 9 verweigert ältere Builds, PhotoLab 10 KI-Masken benötigen 24H2. Das ist ein Spoofing der Versionsangabe, kein Wine-Fix. DL setzt dagegen Windows 10 (`setup.sh:64`).
- **WebView2 (D):** RS startet `msedgewebview2.exe` mit `--no-sandbox --disable-gpu --disable-gpu-compositing` und gibt dem Prozess builtin-DXGI/D3D-DLLs, weil DXVK `CreateSwapChainForComposition` nicht kann (RS-sh:336-353, 959). DL setzt analog `QTWEBENGINE_CHROMIUM_FLAGS` für FilmPack (`dxo-env.sh:205`).
- **Kerberos/NTLM (B?):** `KRB5CCNAME` auf nicht existierende Datei (RS-sh:957). Behauptung: bei gültigem Kerberos-Ticket versucht Wine Kerberos für `host/localhost`, der Fallback auf NTLM scheitert mit `SEC_E_BUFFER_TOO_SMALL`, Export hängt (RS README:204; Commit 3cf48fa von chawkinsuf). Möglicher allgemeiner Wine-Bug in `secur32`/`kerberos`/`negotiate`. **Nicht geprüft.**
- **DPI (B/D):** Wine liefert pro Monitor 96 dpi (RS README:178). **[Repo-Behauptung]**; DL löst es dagegen mit `LogPixels`-Sync und dem Wayland-Treiber (`dxo-env.sh:257-287`).
- **WinAppSDK-Bootstrap (D):** `MddBootstrapInitialize*` wird als erfolgreich gepatcht (RS-sh:554-600), nur nötig weil WinML abgeschaltet und ONNX Runtime genutzt wird.

### 4.9 DL: Launcher und Setup (C/F/D)

- `bin/dxo-env.sh`: GPU-Filter (`DXVK_FILTER_DEVICE_NAME`, `VKD3D_FILTER_DEVICE_NAME`, Zeilen 207-231), `DXVK_CONFIG=d3d9.deferSurfaceCreation = True` ("ungepresentete Layered-Popups werden schwarz", 233-237), `winemenubuilder.exe=d` (240), Display-Auswahl (Wayland: `DISPLAY` unsetzen, 245-255), GNOME-DisplayConfig per `python3`/`gi` (263-272; hier wird `python3 -I -` mit Heredoc genutzt, also Code aus dem Repo im Interpreter, nur gelesen).
- `bin/photolab`: Exit-Watchdog (`tail -F` auf PhotoLab-Log, nach "Closing service 'ServiceLocator'" nach `DXO_EXIT_GRACE` Sekunden `kill`), Inferd-Start/-Stop (`dxo_start_inferd`, `dxo_stop_inferd`).
- `setup.sh`: Winetricks (`dotnet48 vcrun2022 d3dcompiler_47 corefonts`), DXVK 3.1.1 + vkd3d-proton 3.1 nach `system32`/`syswow64`, Registry-Overrides (`native`) für `d3d9 dxgi d3d11 d3d10core d3d12 d3d12core` (66-84), `Avalon.Graphics\DisableHWAcceleration=0` (91), Windows-Version 10 (65), WineDbg `ShowCrashDialog=0` (134), EdgeUpdate-Dienste deaktiviert (137-141), `ngen executeQueuedItems` (143-144), `.desktop`-Dateien.
- **Unterschied in der Bewertung WPF-HW-Rendering:** DL = an (mit `d3d9`-Proxy + `deferSurfaceCreation`), RS = aus (`DisableHWAcceleration=1`). Das ist die zentrale Meinungsverschiedenheit beider Repos (siehe 4.3).

---

## 5. Identifizierte allgemeine Wine-Lücken (zum Prüfen gegen Wine master)

Status "[geprüft]" = in dieser Analyse gegen master verifiziert (2026-12-30, WM); "[Behauptung]" = nur Repo-Aussage.

| ID | DLL / Funktion | Erwartetes Windows-Verhalten | Master-Stand | Quelle (Repo) | Aufwand | Anwendungsunabhängig prüfbar? |
|---|---|---|---|---|---|---|
| L1 | `windows.storage`: `IRandomAccessStreamReferenceStatics::CreateFromStream`, `IRandomAccessStreamReference::OpenReadAsync` | Referenz auf `IRandomAccessStream`, `OpenReadAsync` liefert lesbaren Stream (`IRandomAccessStreamWithContentType`) ab Position 0 | **[geprüft]** `E_NOTIMPL` + FIXME (`dlls/windows.storage/streams.c:135-143`); `CreateFromFile`/`CreateFromUri` ebenfalls `E_NOTIMPL` | DL `streamref.c`, RS README:165 | klein | ja (WinRT-Test mit `InMemoryRandomAccessStream`) |
| L2 | `mscms`: `WcsGetDefaultColorProfile`, `WcsGetDefaultColorProfileSize`, `WcsGetUsePerUserProfiles` | Standard-Profilname je Gerät/Scope; Größe inkl. Terminator; Per-User-Flag | **[geprüft]** alle drei Stubs, `ERROR_CALL_NOT_IMPLEMENTED` (`dlls/mscms/profile.c:1451-1490`) | DL `mscms_proxy.c`, RS-sh:693-775 | klein-mittel | ja (mit Windows-Referenzlauf) |
| L3 | `dxcore`: `IDXCoreAdapter::IsAttributeSupported`, `IsPropertySupported`/`GetProperty` (IsIntegrated, IsDetachable), `IsQueryStateSupported`/`QueryState`(AdapterMemoryBudget), `IsSetStateSupported`/`SetState`(AdapterMemoryReservation) | Capability-/Property-/Speicher-Auskunft entsprechend DXCore-Doku | **[geprüft]** Stubs (`dlls/dxcore/dxcore.c:92-103, 105-136, 227-252`) | RS-sh:355-481 | mittel | ja (DXCore-Test; Windows-Referenz nötig) |
| L4 | `kernel32!UnregisterApplicationRecoveryCallback` | existiert; setzt Callback zurück; `S_OK` | **[geprüft]** nur auskommentierter Stub (`kernel32.spec:1594`); in kernelbase nicht vorhanden | RS-sh:604-655, README:172 | trivial | ja |
| L5 | `concrt140` (`Concurrency::details::_Concurrent_queue_iterator_base_v4`) | Klasse implementiert (ctor/dtor/Methoden) | **[geprüft]** `@ stub` (`dlls/concrt140/concrt140.spec:21-23`) | RS-sh:267-269 | mittel | ja (C++-Test) |
| L6 | `mountmgr.sys`: Seriennummer/Volume-Zuordnung von `C:` bei mehreren Platten | stabile, zur Platte gehörige Seriennummer | **[Behauptung]** (RS README:212; "st_rdev ... 0 für jedes Verzeichnis") | RS-sh:777-862 | unbekannt | mit Zwei-Platten-System |
| L7 | WPF/D3D9: Layered-/Popup-Fenster (Wine-eigenes wined3d) werden schwarz; DXVK `Present` mit Dirty-Rect + `D3DSWAPEFFECT_COPY` | korrekte Darstellung | **[Behauptung]**, **nicht geprüft** | DL `setup.sh:86-88`, `dxo-env.sh:233-237`, `d3d9_proxy.c:3-9`; RS-sh:508-512 | unbekannt | ja (kleines D3D9-Testprogramm) |
| L8 | `secur32`/Kerberos->NTLM-Fallback (`host/localhost`, `SEC_E_BUFFER_TOO_SMALL`) | sauberer Fallback auf NTLM | **[Behauptung]** | RS README:204 | unbekannt | ja (Kerberos-Ticket vorhanden) |
| L9 | Per-Monitor-DPI: Wine meldet 96 dpi je Monitor | echte Monitor-DPI | **[Behauptung]** | RS README:178 | groß | ja |
| L10 | Windows-App-SDK-Bootstrap (`MddBootstrapInitialize*`) | Initialisierung | nicht Wine-Aufgabe (Microsoft-Komponente) | RS-sh:554-600 | - | nein (kein Wine-Bug) |
| L11 | App-Absturz/Hang beim Beenden (WPF/WebView2-Teardown) | sauberes Beenden | **[Behauptung]**, Ursache unbekannt | DL `bin/photolab` Watchdog, README:153 | unbekannt | nur mit Reproduktion |

Nicht-Wine-Themen: DXVK (L7 Teil 2), vkd3d-proton (DirectML-Metacommands), ONNX Runtime-CUDA-EP (`auto_pad`).

---

## 6. Vergleich mit der früheren, ungeprüften Einschätzung

Behauptung: "DxO-PhotoLab-Wine = Installation/.NET/Installer/Wine-Konfiguration/Grafik; dxo-linux = GPU-Beschleunigung, Vulkan, DXVK, WinML-Ersatz, ONNX Runtime, CUDA/OpenVINO".

| Aussage | Befund |
|---|---|
| RS = Installation, .NET, Installer | **stimmt** (RS-sh:153-353, 284-324). |
| RS = Wine-Konfiguration | **stimmt** (Registry, DLL-Overrides, privater Wine-Build, Launcher-Umgebung). |
| RS = Grafik | **teilweise**: DXVK/vkd3d-proton-Installation und Vulkan-ICD-Beschränkung ja; WPF-HW-Beschleunigung **abgeschaltet**. Der wichtigste "Grafik/GPU"-Teil in RS ist `gpu-dxcore` (Byte-Patch an Wines dxcore). |
| RS enthält nur Installer/Config | **falsch/unvollständig**: RS enthält 5 Binär-/IL-Patches (dxcore, mscms, Bootstrap, CodePack, DPI-Manifest) und einen Disk-/Lizenz-Pinner. Gerade hier liegen die meisten Wine-Lücken (L2-L6). |
| DL = GPU-Beschleunigung, DXVK, Vulkan | **stimmt**: DXVK/vkd3d-proton-Setup, GPU-Filter, WPF-HW-Rendering über DXVK. |
| DL = WinML-Ersatz, ONNX Runtime, CUDA/OpenVINO | **stimmt** (Bauteile 4-5; zusätzlich ein Ersatz für `RandomAccessStreamReference`). |
| DL = nur GPU/ML | **falsch/unvollständig**: DL enthält auch einen vollständigen Installer (`setup.sh`), Launcher, DPI-/Wayland-Integration sowie **zwei** reine Wine-API-Shims (streamref, mscms) und einen DXVK-Workaround (d3d9). DL's README nennt sie selbst "three compatibility shims" (README:111). |
| "Wine-Patches" beider Repos | **falsch**: kein Quelltextpatch an Wine. Beide wirken von außen (Proxy-DLLs, Binärpatches, Registry). |
| Überschneidung | beide lösen **dieselben** Wine-Lücken (mscms-WCS, WinRT-Streams, schwarze WPF-Popups) auf unterschiedliche Weise. |

---

## 7. Lizenzierung, Aktivierung, DeepPRIME, bekannte Einschränkungen

**Aktivierung/Lizenz (nur festgestellt, nicht bewertet über Fakten hinaus):**
- DL: "Enter your DxO license key (or start a 30-day trial) on first launch. Licensing goes through LicenseSpring (`api.licensespring.com`). The Wine prefix counts as one machine: rebuilding the prefix changes the Host ID and uses another activation slot." (DL README:43). Status "Online activation ✅" (README:50). `.gitignore:1` weist darauf hin, dass das Prefix Aktivierungsdaten enthält und nicht eingecheckt werden soll.
- RS: Lizenz ist an eine ID gebunden ("Host ID" in `DxO.PhotoLab.txt`), die die Seriennummer der Platte von `C:` enthält (RS README:212). `pin-disk.py` verhindert, dass sich die Host-ID durch Wines instabile Seriennummer ändert; sonst muss neu aktiviert werden. Ausdrücklicher Hinweis: "If you have no activation left, free the old one in your DxO account first." (README:229). "The trial version is fine." (README:55).
- **Keine Umgehung gefunden:** Bei Durchsicht beider Repos (Volltextsuche nach `licen`, `activat`, `crack`, `bypass`, `patch` in DL/RS-Code) gibt es keine Manipulation von Lizenzprüfung, Seriennummern, Keys, LicenseSpring-Aufrufen, Trial-Zähler oder Hostname/Registry-Lizenzwerten. Die Online-Aktivierung läuft unverändert. `pin-disk.py` macht die tatsächliche Platten-Seriennummer **korrekt**, es setzt keine falsche (RS-sh:777-862; Kommentar "make Wine report the disk C: is really on").
- **Zu beachten (nicht Kopierschutz-Umgehung, aber Randfälle):**
  1. DL `winml-bridge`: PhotoLab entschlüsselt DeepPRIME-Modelle im Speicher ("models are decrypted in memory", DL README:122) und übergibt sie als `IRandomAccessStreamReference` an WinML; die Bridge liest sie vollständig aus (winml.c:1041-1110) und überträgt die rohen ONNX-Bytes an `dxo-inferd` (protocol.h). Der Daemon hält die Modelle im Klartext im Speicher (`LOAD_MODEL`), und OpenVINO kann kompilierte Blobs in `~/.cache/dxo-photolab/inferd` cachen (DL README:84, 125). **Hier wird kein Schlüssel ausgelesen und keine Verschlüsselung gebrochen; aber die Schutzgrenze "Modell nur im PhotoLab-Prozess im Speicher" wird verlassen, und eine abgeleitete (kompilierte) Kopie der Modelle landet im Cache auf der Platte.** Prüfen, ob der Cache wirklich nur Blobs und nicht ONNX-Modelle enthält: **nicht geprüft** (Code in `inferd.c` nicht darauf durchsucht). Das Wine-Improvements-Projekt sollte diesen Teil nicht übernehmen oder empfehlen, ohne die DxO-Lizenzbedingungen (EULA) zu prüfen; die EULA liegt in den Repos nicht vor.
  2. RS `step_winetricks_misc`: Spoofing von Windows-Build/-Version (kein Kopierschutz, aber Produktprüfung "mindestens 24H2").
- **Unterstützung:** RS: "PhotoLab isn't supported by DxO under Linux. Don't report problems with this setup to DxO." (README:16).

**DeepPRIME / bekannte Funktionsstände:**
- DL: DeepPRIME / XD2s über native Inferenz (CUDA/OpenVINO GPU/NPU) ✅ (Ergebnis "matches DirectML output (>= 52 dB PSNR)", README:54); über DirectML -> vkd3d-proton ✅ auf Intel, NVIDIA, **AMD** (README:55). Benchmarks nur auf Intel Core Ultra + RTX 5060.
- RS: PhotoLab 10.4: "AI masks, DeepPRIME 3 and XD3 on the GPU ✅"; DeepPRIME 3 fast native Geschwindigkeit (12 s vs 10 s), XD3 etwa doppelt so lang (41 s vs 20 s) (README:30-41). **Messung eines Systems** (RTX 4060 Laptop).
- Bekannte Einschränkungen DL (README:173-176): OpenCL ausgegraut (by design bei D3D12-Engine; `OpenCLActivationForced`/`OpenCLLimitationD3D12`); "DeepPRIME acceleration"-Dropdown zeigt weiter D3D12-GPUs; "Use CPU only" erzwingt CPU. FilmPack-Webseiten (DxO Hub) leer ohne Chromium-Flags (dxo-env.sh:203-205).
- Bekannte Einschränkungen RS: "DxO Hub" kann leer bleiben (README:27); GPU erscheint als "ATI Radeon HD 5600 Series" (Wines OpenGL-Platzhalter, README:45); Hänger der Processing-Engine nach zwei Exporten, einmalig (README:49); "ICC profile invalid"-Dialog bei `--system-wine` (README:29); nur NVIDIA proprietär getestet (README:54).
- Ältere Unstimmigkeit: DL nennt DxO PhotoLab 8.22; RS 9.13.1/10.4; die Fixes sind zwischen Versionen nicht ohne Weiteres übertragbar (z. B. WinML-Pfad in 9/10 per `UseWindowsMLAccelerationWhenAvailable`-Schalter umgehbar, in 8 nicht dokumentiert).

---

## 8. Upstream-Bewertung (kritisch)

Reihenfolge nach Kosten-Nutzen für WineHQ-Beiträge (jeweils als **neu zu schreibender** Patch, nicht Übernahme von Repo-Code):

1. **L4 `UnregisterApplicationRecoveryCallback`**: trivial, klar, anwendungsunabhängig. Nutzen: beendet Abstürze bei .NET-Anwendungen, die `Microsoft.WindowsAPICodePack` nutzen. **Erste Wahl.**
2. **L1 `RandomAccessStreamReference::CreateFromStream/OpenReadAsync`**: klein, nutzt bestehende `InMemoryRandomAccessStream`-Arbeit (Commits Juli 2026). Nutzen: alles, was WinRT-Streams an WinML/Bildverarbeitung übergibt (nicht nur DxO). Erfordert sorgfältige Async-Implementierung (`async.c`) und Windows-Referenzverhalten für Content-Type. **Zweite Wahl.**
3. **L2 mscms `Wcs*`**: klein in minimaler Form (Dateiname des Standard-sRGB-Profils), aber Semantik (Scope, Gerät, Geräteklasse) sollte per Windows-Test belegt werden. **Dritte Wahl.**
4. **L3 dxcore**: Befund (was erwartet WinML/PhotoLab?) wertvoll, korrekte Implementierung mittelgroß; "immer TRUE" nicht einreichbar. Würde von Adapter-Fähigkeiten (D3D12-Unterstützung aus `wined3d`/vkd3d) abhängen. Eng gekoppelt an die Wine-vkd3d-Architektur. **Mittlerer Aufwand, nur nach Rücksprache mit Wine-Entwicklern.**
5. **L5 concrt140**: real, aber größerer Eingriff (Concurrent-Queue-Klassen). **Eher nicht für Einsteiger.**
6. **L6 mountmgr-Seriennummer**: potenziell wertvoll (Lizenz-/Dongle-ähnliche Anwendungen allgemein), aber **erst reproduzieren**.
7. **Nicht upstream-fähig:** `winml-bridge`, `inferd`, `d3d9-fullpresent`, Installer, Launcher, Windows-App-SDK-Bootstrap, DPI-Manifest-Patch, MSI-Patch.

"WinML in Wine implementieren?" -> **Nein.** Gründe: Microsoft-Komponente (Bestandteil der Anwendung bzw. Windows App SDK), keine Wine-DLL auf master **[geprüft]**; hängt an DirectML (Binärabhängigkeit aus Windows) und an vkd3d-proton/Treibern; Qualität/Performance sind keine Wine-Eigenschaft. Der kleinste allgemeine Teil sind die Streams (L1) und DXCore-Auskunft (L3).

---

## 9. Offene Unsicherheiten / nicht geprüft

- Wine-master-Prüfung betrifft nur: `windows.storage/streams.c`, `mscms/profile.c` + `.spec`, `dxcore/dxcore.c`, `kernel32.spec`, `kernelbase.spec`, `concrt140.spec` und die Verzeichnisliste `dlls/` (GitLab-API). **Nicht geprüft:** `mountmgr.sys`, `secur32`/Kerberos, wined3d/WPF-Verhalten, DPI-Pfad, `RoGetActivationFactory`-Registry-Pfad, Existenz von Tests (`dlls/*/tests`), offene Bugzilla-Einträge/Merge Requests zu L1-L5 (möglicherweise arbeitet bereits jemand daran).
- Die `VERSION`-Datei meldet "12.0-rc3" für master, die Repos testen mit Wine 11.19/11.21; ob Verhalten in 11.x und master in den jeweils geprüften Funktionen identisch ist, wurde nur für master geprüft.
- Windows-Referenzverhalten (Rückgabewerte, Content-Type, `WcsGetDefaultColorProfile`-Ausgabeformat) ist aus den Repos **nicht** ableitbar. Widerspruch: DL liefert vollen Pfad, RS nur Dateinamen.
- Hartkodierte IID für `IAsyncOperation<IRandomAccessStreamWithContentType>` (streamref.c:61) wurde nicht gegengerechnet; wine verwendet generierte parametrisierte IIDs.
- Ob PhotoLab 8 (DL) und 9/10 (RS) tatsächlich dieselben Windows-Aufrufe tätigen, ist offen; Ursachen aus RS-/DL-READMEs sind teils Vermutungen der (KI-unterstützten) Autoren.
- Alle Leistungsangaben sind Einzelmessungen auf je einem Gerät.
- Der DL-Cache-Inhalt von `dxo-inferd` (kompilierte Blobs vs. ONNX) und der Umgang mit DxO-EULA wurden nicht untersucht.
- Nicht ausgeführt/gebaut: Weder Skripte noch Binärpatches; Aussagen über Funktion beruhen auf Lesen von Code und README. Die Binärpatches (RS) und Maschinencode-Snippets wurden nicht disassembliert.
- Die Wine-Dokumentation der Windows-API (MS Learn) wurde nicht herangezogen.
