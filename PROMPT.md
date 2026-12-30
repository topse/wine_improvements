Nimm aus dem folgenden Text vor allem die Ziele und Ideen als Arbeitsgrundlage. Stelle recherchierte Ergebnisse und vorgeschlagene Planungen zunächst in Frage.


# Linux Music & Photo Production – Wine Upstream Initiative

## Projektbriefing für zukünftige Coding-Agenten

- Erstellt: 30.12.2026
- Status: Recherche- und Konzeptionsphase
- Ziel: Cubase und DxO PhotoLab unter Linux zuverlässig betreiben und notwendige Verbesserungen möglichst upstream in Wine integrieren.

---

## 1. Motivation und Projektziel

Der Nutzer möchte perspektivisch vollständig oder weitgehend auf Linux wechseln.

Zwei Windows-Anwendungen verhindern diesen Wechsel derzeit:

1. Steinberg Cubase – professionelle Musikproduktion.
2. DxO PhotoLab – RAW-Entwicklung und Fotobearbeitung.

Es geht nicht nur darum, diese Programme mit Workarounds zum Laufen zu bringen.

Das übergeordnete Ziel:

- Bestehende Wine-Verbesserungen untersuchen.
- Anwendungsspezifische Workarounds von allgemeinen Windows-Kompatibilitätsproblemen unterscheiden.
- Allgemein nützliche Änderungen identifizieren.
- Diese Änderungen verbessern, testen und an WineHQ zurückgeben.
- Langfristig den Bedarf an speziellen Wine-Forks reduzieren.

Cubase und DxO dienen als praktische Testfälle für Verbesserungen an Wine.

---

## 2. Die Ausgangsprojekte

### 2.1 vstenv – Musiksoftware unter Wine

Repository:

https://github.com/dguedry/vstenv

Wichtige Dokumentation:

https://github.com/dguedry/vstenv/blob/main/patches/wine/README.md

https://github.com/dguedry/vstenv/blob/main/docs/how-it-works.md

Das Projekt stellt eine Umgebung für Windows-Audioanwendungen unter Linux bereit.

Es enthält unter anderem:

- Angepasste Wine-DLLs.
- Wine-Staging-Patches.
- DirectComposition- und Direct2D-Erweiterungen.
- Audio-Integration über WineASIO.
- Anpassungen für Steinberg-Software.
- Installer- und Lizenzierungs-Workarounds.

Besonders wichtig: Das Projekt dokumentiert die Herkunft, Funktion und den Upstream-Status seiner Patches.

#### Interessante Patch-Bereiche

| Bereich | Möglicher allgemeiner Nutzen |
|---|---|
| DirectComposition | Sehr hoch |
| Direct2D | Sehr hoch |
| DirectWrite | Sehr hoch |
| DXGI Composition Swapchains | Sehr hoch |
| Audio-Thread-Priorisierung | Sehr hoch |
| HID-Parser | Hoch |
| OLE Drag & Drop | Hoch |
| Netzwerkadapter-Erkennung | Hoch |
| Windows-Globalization-APIs | Hoch |
| Steinberg-Lizenzierung | Teilweise allgemein |
| Hersteller-Installer | Eher gering |

#### Besonders interessante Kandidaten

**DirectComposition**

Wine besitzt noch keine vollständige Implementierung von DirectComposition. Wine-Staging enthält bereits umfangreiche Arbeiten.

Zu prüfen:

- Welche Funktionen sind bereits in Wine-Staging enthalten?
- Welche Änderungen fehlen noch?
- Welche Ergänzungen sind tatsächlich Steinberg-spezifisch?
- Welche Implementierungen können allgemein genutzt werden?

**Audio-Thread-Priorisierung**

Verbesserungen bei der Abbildung von Windows-Thread-Prioritäten auf Linux-Echtzeit-Prioritäten könnten auch anderen DAWs helfen.

Untersuchen:

- SCHED_FIFO.
- RLIMIT_RTPRIO.
- Echtzeit-Drosselung.
- CPU-Starvation.
- Verhalten bei mehreren DAWs.

**HID-Parser**

Ein Patch erweitert die Verarbeitung großer HID-Report-Deskriptoren.

Ursprünglicher Anwendungsfall: Native Instruments Komplete Kontrol S88 MK1.

Das zugrunde liegende Problem ist allgemein: Wine sollte gültige Windows-HID-Gerätebeschreibungen korrekt verarbeiten.

Ein guter Kandidat für einen eigenständigen WineHQ-Beitrag.

---

### 2.2 DxO PhotoLab unter Linux

Im Gespräch wurden zwei Projekte genannt:

- https://github.com/rschr/DxO-PhotoLab-Wine
- https://github.com/significantwear395/dxo-linux

Diese URLs und ihre aktuelle Verfügbarkeit müssen zunächst verifiziert werden.

Die bisherige Einschätzung:

**DxO-PhotoLab-Wine**

Schwerpunkt:

- Installation.
- Laufzeitumgebungen.
- .NET.
- Installer.
- Wine-Konfiguration.
- Grafikkompatibilität.

**dxo-linux**

Schwerpunkt laut bisheriger Beschreibung:

- GPU-Beschleunigung.
- Vulkan.
- DXVK.
- WinML-Ersatz.
- ONNX Runtime.
- CUDA/OpenVINO-Integration.

Diese Einschätzung ist noch keine vollständige Quellcodeanalyse.

#### Technische Unterscheidung

| Technik | Upstream-Potenzial |
|---|---|
| Fehlende Windows-API implementieren | Hoch |
| Fehlerhafte Windows-API korrigieren | Hoch |
| DXGI-/Direct2D-Kompatibilität | Hoch |
| Allgemeine WPF-Verbesserungen | Hoch |
| .NET-Laufzeit installieren | Kein eigentlicher Wine-Patch |
| Installer-Workaround | Meist gering |
| Eigene WinML-Ersatz-DLL | Eher gering |
| DxO-spezifische ONNX-Brücke | Eher gering |

Eine fehlende Windows-Funktion sollte möglichst in Wine selbst implementiert werden, statt nur für DxO eine Ersatz-DLL bereitzustellen.

Die native DeepPRIME-Ersatzimplementierung ist zunächst als eigenständige Linux-Integration zu behandeln.

---

## 3. Steinberg-Lizenzierung

Die frühere Aussage, die Steinberg-Lizenzierung funktioniere unter Wine grundsätzlich nicht, war zu pauschal.

Die aktuelle vstenv-Dokumentation beschreibt bereits funktionierende Anpassungen.

Dokumentation:

https://github.com/dguedry/vstenv/blob/main/docs/how-it-works.md

Auch Steinberg verwendet letztlich Windows-Programme und Windows-APIs. Es gibt keinen grundsätzlichen Grund, warum die Lizenzierung unter Wine unmöglich sein müsste.

Mögliche Problemursachen:

- Windows-spezifische Credential- und Token-Speicherung.
- .NET- und Java-Laufzeitumgebungen.
- PowerShell-Skripte.
- Signatur- und Zertifikatsprüfungen.
- Installer-Verhalten.
- Windows-Dienste und Hintergrundprozesse.
- Unterschiede bei Registry und Dateisystem.
- Netzwerk- und TLS-Verhalten.

### Bereits dokumentierte Lösungen

**Activation Manager**

Ein Sign-in-Token wird mit einem Credential-Attribut gespeichert, das Wine zuvor nicht korrekt behandelt hat.

Ein angepasster `advapi32.dll`-Bereich sorgt dafür, dass die Anmeldung über Neustarts hinweg erhalten bleibt.

Das ist ein interessanter Kandidat zur Untersuchung auf allgemeine Windows-Kompatibilität.

**Download Assistant**

Die Installationskette verwendet Java/JavaFX und .NET.

Signierte PowerShell-Schritte scheitern teilweise an Windows-Vertrauensprüfungen.

vstenv umgeht dies durch eigene Paketextraktion und Installation.

Zu prüfen ist, ob eine allgemeine Wine-Verbesserung bei PowerShell, Zertifikaten oder Windows-Trust-APIs möglich wäre.

Wichtig: Die aktuelle Steinberg-Lizenzierung ist von der alten eLicenser-Technologie zu unterscheiden. Der eLicenser-Dienst wurde am 20. Mai 2025 eingestellt.

---

## 4. Audiohardware: Allen & Heath SQ-5

Hardware:

Allen & Heath SQ-5

https://www.allen-heath.com/hardware/sq/sq-5/

Die SQ-5 verfügt über ein USB-Class-Compliant-Audiointerface.

Laut Hersteller:

- 32 USB-Audioeingänge.
- 32 USB-Audioausgänge.
- 24 Bit.
- 48 beziehungsweise 96 kHz.

### Gewünschte Funktion

- 32 getrennte Audiokanäle von der SQ-5 nach Cubase.
- 32 getrennte Audiokanäle von Cubase zurück zur SQ-5.
- Cubase als Mehrspur-Recorder.
- SQ-5 als Mischpult.
- Gleichzeitige Aufnahme und Wiedergabe.
- Niedrige Latenz.
- Zuverlässiger Dauerbetrieb.

Das Routing selbst ist für die erste technische Machbarkeitsprüfung nicht relevant.

### Geplante Architektur

```text
Cubase unter Wine
       |
       | ASIO
       |
    WineASIO
       |
       | JACK API
       |
  PipeWire-JACK
       |
       | ALSA
       |
 Allen & Heath SQ-5
       |
    USB 32x32
```

WineASIO:

https://github.com/wineasio/wineasio

Wichtige Punkte:

- WineASIO ist eine ASIO-zu-JACK-Brücke.
- PipeWire kann über pipewire-jack als JACK-Server dienen.
- Die SQ-5 sollte über den Linux-USB-Audiotreiber angesprochen werden.
- Ein Windows-ASIO-Treiber von Allen & Heath wird nicht benötigt.

### Testplan

1. SQ-5 unter Linux erkennen.
2. USB-Audio-Geräteparameter prüfen.
3. 32 Eingänge und 32 Ausgänge verifizieren.
4. Native Linux-Audioanwendung zum Kanaltest verwenden.
5. WineASIO einrichten.
6. ASIO-Kanalzahl überprüfen.
7. Cubase testen.
8. Gleichzeitige Aufnahme und Wiedergabe prüfen.
9. Latenztests mit 64, 128, 256 und 512 Samples durchführen.
10. Langzeittest mit realistischen Audio-Lasten.

Class Compliance garantiert nicht automatisch eine vollständige 32×32-Funktionalität unter WineASIO.

---

## 5. RME Fireface UC

Vorhandene alternative Hardware:

RME Fireface UC

https://rme-audio.de/de_fireface-uc.html

Das Gerät lässt sich zwischen PC- und Mac-Firmware umschalten.

Die Mac-Firmware macht das Audiointerface jedoch nicht Class Compliant.

RME Support hat im Februar 2025 ausdrücklich bestätigt, dass das Fireface UC keinen Class-Compliant-Audio-Modus unterstützt.

Quelle:

https://forum.rme-audio.de/viewtopic.php?id=41206

Allerdings ist MIDI Class Compliant.

Ein gewöhnlicher Linux-USB-Audiotreiber reicht daher nicht aus.

WineASIO kann das fehlende Linux-Hardwareprotokoll nicht ersetzen.

Ein möglicher nativer Linux-Treiber wäre ein eigenständiges Forschungsprojekt.

Priorität: niedrig gegenüber der SQ-5.

---

## 6. Beiträge zu WineHQ

Wine ist ein offenes Projekt. Externe Entwickler können Änderungen einreichen.

Offizielle Projektseite:

https://gitlab.winehq.org/wine/wine

Wine-Staging:

https://github.com/wine-staging/wine-staging

### Grundsätzlicher Entwicklungsprozess

1. Problem reproduzieren.
2. Betroffene Windows-API identifizieren.
3. Wine-Implementierung untersuchen.
4. Fehlerursache feststellen.
5. Allgemeine Lösung entwickeln.
6. Regressionstests schreiben.
7. Patch auf sauberer Wine-Basis testen.
8. Code-Review durchführen.
9. Patch über den vorgesehenen Wine-Entwicklungsprozess einreichen.
10. Rückmeldungen der Wine-Entwickler einarbeiten.

### Qualitätskriterien

Ein Patch hat gute Chancen, wenn:

- Er das Verhalten der dokumentierten Windows-API korrekt implementiert.
- Er nicht nur einen bestimmten Programmnamen behandelt.
- Er keine anderen Anwendungen beschädigt.
- Er automatisierte Tests enthält.
- Er wartbar ist.
- Er möglichst wenige Sonderfälle enthält.

Ein Patch wird nicht allein deshalb abgelehnt, weil er ursprünglich durch Cubase oder DxO notwendig wurde.

### Wine-Staging

Wine-Staging ist eine Zwischenstation für experimentelle Änderungen.

Es ist nicht mit einer automatischen Upstream-Aufnahme gleichzusetzen.

Ein Patch kann dort lange verbleiben oder wieder entfernt werden.

---

## 7. Empfohlene Arbeitsweise für zukünftige Coding-Agenten

### Phase A – Bestandsaufnahme

Zunächst keine neuen Patches schreiben.

Für beide Projekte:

- Repositories vollständig klonen.
- Aktuelle Commits dokumentieren.
- Patch-Dateien erfassen.
- Abhängigkeiten und Build-Skripte untersuchen.
- Bereits upstream befindliche Änderungen identifizieren.
- Wine- und Wine-Staging-Versionen feststellen.

Ergebnis: Eine vollständige Patch-Inventarliste.

### Phase B – Klassifizierung

Jeden Patch einer Kategorie zuordnen:

| Kategorie | Beschreibung |
|---|---|
| A | Allgemeine Windows-API-Implementierung |
| B | Allgemeiner Wine-Bugfix |
| C | Allgemeine Linux-Integration |
| D | Anwendungsspezifischer Workaround |
| E | Externe Ersatzimplementierung |
| F | Installer-/Deployment-Anpassung |
| G | Bereits upstream oder inzwischen überflüssig |

Zusätzlich dokumentieren:

- Quelldatei.
- Geänderte Wine-Komponente.
- Ursprünglicher Fehler.
- Reproduzierbarkeit.
- Testabdeckung.
- Abhängigkeiten.
- Upstream-Status.
- Risiken und Regressionen.

### Phase C – Priorisierung

Empfohlene Reihenfolge:

1. Kleine, klar abgegrenzte Wine-Bugfixes.
2. HID-Parser.
3. DirectComposition und Direct2D.
4. DXGI-Verbesserungen.
5. OLE und Drag & Drop.
6. Audio-Thread-Priorisierung.
7. Steinberg Activation Manager und Credential-Speicherung.
8. DxO-spezifische Windows-API-Lücken.

### Phase D – Upstream-Vorbereitung

Für jeden geeigneten Patch:

- Neueste Wine-Version als Basis verwenden.
- Bereits vorhandene Änderungen entfernen.
- Patch möglichst klein halten.
- Tests ergänzen.
- Lizenz und Urheberschaft überprüfen.
- Dokumentation erstellen.
- Einreichung vorbereiten.

Keine fremden Patches ohne Prüfung übernehmen.

### Phase E – Integrationstest

Langfristig soll eine möglichst normale Wine-Installation ausreichen.

**Cubase**

- Installation.
- Lizenzierung.
- GUI.
- MIDI.
- Audio.
- SQ-5 32×32.
- Niedrige Latenz.
- Langzeitstabilität.

**DxO PhotoLab**

- Installation.
- Lizenzierung.
- RAW-Import.
- RAW-Entwicklung.
- DeepPRIME.
- GPU-Beschleunigung.
- KI-Funktionen.
- Stapelverarbeitung.
- Export.

---

## 8. Grundsätze

1. Keine Anwendungssonderbehandlung in Wine einbauen, wenn eine allgemeine API-Implementierung möglich ist.
2. Keine funktionierenden Upstream-Änderungen duplizieren.
3. Nicht davon ausgehen, dass ein funktionierender Patch automatisch korrekt implementiert ist.
4. Workarounds und echte Windows-API-Implementierungen getrennt behandeln.
5. Wine, Wine-Staging und externe Forks getrennt betrachten.
6. Bei jeder Wine-Version erneut prüfen, ob lokale Patches noch notwendig sind.
7. Alle wichtigen Erkenntnisse reproduzierbar dokumentieren.
8. Keine proprietären Lizenzmechanismen umgehen.
9. Keine unnötigen Änderungen an bestehenden Windows-Installationen vornehmen.
10. Das langfristige Ziel ist eine möglichst normale Linux-Distribution mit offiziellem Wine.

---

## 9. Erste Aufgabenstellung für den nächsten Agenten

Bitte beginne mit einer technischen Bestandsaufnahme und noch nicht mit der Implementierung neuer Patches.

### A. vstenv

- Vollständige Liste aller Wine-Patches.
- Zuordnung zu den betroffenen Wine-DLLs und Komponenten.
- Aktueller Upstream-Status.
- Bereits upstream überflüssige Patches.
- Priorisierung geeigneter WineHQ-Beiträge.

### B. DxO

- Existenz und Aktualität der genannten Repositories verifizieren.
- Vollständige Quellcodeanalyse.
- Wine-Patches von externen DLLs und Linux-Hilfsprogrammen unterscheiden.
- Allgemeine Windows-API-Probleme identifizieren.
- Upstream-Potenzial bewerten.

### C. Steinberg

- Activation Manager und Download Assistant getrennt untersuchen.
- Bereits bestehende vstenv-Lösungen dokumentieren.
- Allgemeine Windows-API-Probleme identifizieren.
- Möglichkeiten zur Reduzierung anwendungsspezifischer Workarounds prüfen.

### D. Audio

- SQ-5 Class-Compliant-Funktion unter Linux verifizieren.
- 32×32-Kanalbetrieb nachweisen.
- WineASIO-Integration untersuchen.
- Echtzeit-Scheduling und Latenzprobleme dokumentieren.

### E. Gesamtstrategie

- Priorisierte Roadmap erstellen.
- Aufwand pro Patch abschätzen.
- Abhängigkeiten darstellen.
- Teststrategie entwickeln.
- Konkrete erste Upstream-Beiträge vorschlagen.

**Wichtig:** Jede technische Aussage muss auf den tatsächlichen Quellcode, eine reproduzierbare Messung oder belastbare Dokumentation zurückgeführt werden. Frühere Gesprächsaussagen sind keine technische Evidenz.

---

## 10. Projektvision

Das Ziel ist nicht, ein spezielles Linux-System für zwei Windows-Anwendungen zu bauen.

Das Ziel ist, Wine so weit zu verbessern, dass professionelle Audio- und Fotoproduktionssoftware unter Linux zuverlässig funktioniert.

Cubase und DxO sind die Ausgangspunkte.

Die eigentliche Leistung wäre eine Reihe sauberer, allgemeiner Verbesserungen, die langfristig allen Wine-Anwendern zugutekommen.
