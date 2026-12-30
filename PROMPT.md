Linux Music & Photo Production – Wine Upstream Initiative

Projektbriefing für zukünftige Coding-Agenten

Erstellt: 30.12.2026
Status: Recherche- und Konzeptionsphase
Ziel: Cubase und DxO PhotoLab unter Linux zuverlässig betreiben und möglichst viele notwendige Verbesserungen upstream in Wine integrieren.
Leitprinzip: Keine dauerhafte Sammlung anwendungsspezifischer Hacks, sondern nachhaltige Verbesserungen der Windows-Kompatibilität unter Linux.
1. Motivation und Projektziel

Der Nutzer möchte perspektivisch vollständig oder weitgehend auf Linux wechseln.

Zwei Windows-Anwendungen verhindern diesen Wechsel derzeit:

Steinberg Cubase – professionelle Musikproduktion.
DxO PhotoLab – RAW-Entwicklung und Fotobearbeitung.

Es geht ausdrücklich nicht nur darum, diese Programme mit irgendwelchen Workarounds zum Laufen zu bringen.

Das übergeordnete Ziel lautet:

Bestehende Wine-Verbesserungen untersuchen.
Anwendungsspezifische Workarounds von allgemeinen Windows-Kompatibilitätsproblemen unterscheiden.
Allgemein nützliche Änderungen identifizieren.
Diese Änderungen technisch verbessern, testen und möglichst an WineHQ zurückgeben.
Langfristig den Bedarf an speziellen Wine-Forks und proprietären Sonderlösungen reduzieren.

Die beiden Anwendungen dienen dabei als praktische Testfälle für Verbesserungen an Wine.

Motivation für Upstream-Entwicklung

Eine Anwendung kann heute nur mit 20 zusätzlichen Patches funktionieren. Wenn davon 15 allgemeine Windows-API-Probleme beheben, sollten diese idealerweise in Wine selbst landen.

Dadurch profitieren auch andere Anwendungen, beispielsweise:

Andere DAWs und Audioanwendungen.
Windows-VST-Hosts und Plug-in-Manager.
Grafik- und RAW-Bildbearbeitungsprogramme.
Anwendungen auf Basis von Direct2D, DirectWrite, DirectComposition und WPF.
Windows-Programme mit komplexen Lizenzierungs- und Installationssystemen.
2. Die beiden Ausgangsprojekte
2.1 vstenv – Musiksoftware unter Wine

Repository:

https://github.com/dguedry/vstenv

Besonders wichtige Dokumentation:

https://github.com/dguedry/vstenv/blob/main/patches/wine/README.md

https://github.com/dguedry/vstenv/blob/main/docs/how-it-works.md

Das Projekt stellt eine Umgebung für Windows-Audioanwendungen und Hersteller-Software unter Linux bereit.

Es enthält unter anderem:

Angepasste Wine-DLLs.
Wine-Staging-Patches.
DirectComposition- und Direct2D-Erweiterungen.
Audio-Integration über WineASIO.
Anpassungen für Steinberg-Software.
Installer- und Lizenzierungs-Workarounds.
Unterstützung verschiedener Plug-in- und Hersteller-Ökosysteme.

Besonders wichtig: Das Projekt dokumentiert die Herkunft, Funktion und den Upstream-Status seiner Patches.

Die Wine-Patches werden auf eine definierte Wine-Staging-Basis angewendet und als zusätzliche DLLs bereitgestellt.

Das ist eine Übergangslösung und ausdrücklich kein Ziel, dauerhaft einen eigenen Wine-Fork zu pflegen.

Besonders interessante Bereiche
Bereich	Möglicher allgemeiner Nutzen
DirectComposition	Sehr hoch
Direct2D	Sehr hoch
DirectWrite	Sehr hoch
DXGI Composition Swapchains	Sehr hoch
Audio-Thread-Priorisierung	Sehr hoch
HID-Parser	Hoch
OLE Drag & Drop	Hoch
Netzwerkadapter-Erkennung	Hoch
Windows-Globalization-APIs	Hoch
Steinberg-Lizenzierung	Teilweise allgemein
Hersteller-Installer	Eher gering
Konkrete Patch-Kandidaten

DirectComposition

Wine besitzt noch keine vollständige Implementierung von DirectComposition. Wine-Staging enthält bereits umfangreiche Arbeiten von CodeWeavers.

Die vstenv-Patches ergänzen diese Entwicklung für Steinberg-Anwendungen.

Prüfen:

Welche Funktionen sind bereits in Wine-Staging enthalten?
Welche Änderungen fehlen noch?
Welche Ergänzungen sind tatsächlich Steinberg-spezifisch?
Welche Implementierungen können allgemein für andere Anwendungen genutzt werden?

Audio-Thread-Priorisierung

Ein besonders interessanter Patch betrifft die Abbildung von Windows-Thread-Prioritäten auf Linux-Echtzeit-Prioritäten.

Hintergrund: DAWs benötigen zuverlässige Audio-Threads mit sehr niedriger Latenz.

Die Verbesserung könnte grundsätzlich auch anderen Windows-Audioanwendungen helfen.

Unbedingt untersuchen:

Linux-Scheduling-Policy.
SCHED_FIFO.
RLIMIT_RTPRIO.
Echtzeit-Drosselung.
Schutz vor CPU-Starvation.
Verhalten bei mehreren DAWs.
Auswirkungen auf normale Windows-Anwendungen.

HID-Parser

Ein Patch erweitert die Verarbeitung großer HID-Report-Deskriptoren.

Ursprünglicher Anwendungsfall: Native Instruments Komplete Kontrol S88 MK1.

Das zugrunde liegende Problem ist jedoch allgemein: Wine sollte gültige Windows-HID-Gerätebeschreibungen korrekt verarbeiten.

Das ist ein sehr guter Kandidat für einen eigenständigen WineHQ-Beitrag.

Weitere Kandidaten

iphlpapi: korrekte Auflistung von Netzwerkadaptern.
winsock: korrekte Behandlung von WSAStartup und WSACleanup.
user32: konfigurierbare DPI-Awareness.
OLE: Drag & Drop und Fensterinteraktion.
DXGI: WaitForVBlank und Composition Swapchains.
Windows.Globalization: fehlende Runtime-Klassen.

Nicht alle diese Patches sind bereits upstream eingereicht oder angenommen. Den aktuellen Status jeweils anhand der tatsächlichen Wine- und Wine-Staging-Quelltexte überprüfen.

2.2 DxO PhotoLab unter Linux

Im Gespräch wurden zwei Projekte genannt:

https://github.com/rschr/DxO-PhotoLab-Wine
https://github.com/significantwear395/dxo-linux

Diese URLs und ihre aktuelle Verfügbarkeit müssen vom nächsten Agenten zunächst verifiziert werden.

Die frühere Einschätzung des Gesprächs war, dass sich hier zwei grundsätzlich unterschiedliche Lösungsansätze befinden:

DxO-PhotoLab-Wine

Schwerpunkt:

Installation.
Laufzeitumgebungen.
.NET.
Installer.
Wine-Konfiguration.
Grafikkompatibilität.

dxo-linux

Schwerpunkt laut bisheriger Beschreibung:

GPU-Beschleunigung.
Vulkan.
DXVK.
WinML-Ersatz.
ONNX Runtime.
CUDA/OpenVINO-Integration.

Diese Einschätzung ist noch keine vollständige Quellcodeanalyse.

Technische Unterscheidung

Es muss genau zwischen folgenden Kategorien unterschieden werden:

Technik	Upstream-Potenzial
Fehlende Windows-API implementieren	Hoch
Fehlerhafte vorhandene Windows-API korrigieren	Hoch
DXGI-/Direct2D-Kompatibilität	Hoch
Allgemeine WPF-Verbesserungen	Hoch
.NET-Laufzeit installieren	Kein eigentlicher Wine-Patch
Installer-Workaround	Meist gering
Eigene WinML-Ersatz-DLL	Eher gering
DxO-spezifische ONNX-Brücke	Eher gering
Besonders wichtige Fragestellung

Eine fehlende Windows-Funktion sollte möglichst in Wine selbst implementiert werden, statt nur für DxO eine Ersatz-DLL bereitzustellen.

Beispiel:

Wenn PhotoLab eine Windows-API aufruft, die Wine noch nicht implementiert, sollte geprüft werden:

Ist die API dokumentiert?
Gibt es eine Microsoft-Referenzimplementierung oder Tests?
Wird sie von anderen Windows-Anwendungen verwendet?
Kann Wine sie nativ implementieren?
Welche Tests sind für einen Upstream-Beitrag notwendig?

Eine native DeepPRIME-Ersatzimplementierung ist hingegen zunächst als eigenständige Linux-Integration zu behandeln.

Sie ist keine allgemeine Wine-Verbesserung.

3. Steinberg-Lizenzierung: wichtiger Forschungsbereich

Eine frühere Gesprächsaussage, die Steinberg-Lizenzierung funktioniere unter Wine grundsätzlich nicht, war zu pauschal.

Die aktuelle vstenv-Dokumentation beschreibt bereits funktionierende Anpassungen.

Dokumentation:

https://github.com/dguedry/vstenv/blob/main/docs/how-it-works.md

Warum die Lizenzierung trotzdem Schwierigkeiten machen kann

Auch Steinberg verwendet letztlich Windows-Programme und Windows-APIs.

Wine kann viele dieser APIs bereits implementieren.

Allerdings bedeutet Windows-API-Kompatibilität nicht automatisch, dass jede Anwendung funktioniert.

Die Probleme können beispielsweise entstehen durch:

Windows-spezifische Credential- und Token-Speicherung.
.NET- und Java-Laufzeitumgebungen.
PowerShell-Skripte.
Signatur- und Zertifikatsprüfungen.
Installer-Verhalten.
Windows-Dienste und Hintergrundprozesse.
Unterschiede bei Registry und Dateisystem.
Netzwerk- und TLS-Verhalten.
Bereits dokumentierte Lösungen

Die vstenv-Dokumentation beschreibt insbesondere:

Activation Manager

Der Activation Manager speichert einen Sign-in-Token mit einem Credential-Attribut, das Wine zuvor nicht korrekt erhalten hat.

Ein angepasster advapi32.dll-Bereich sorgt dafür, dass die Anmeldung über Neustarts hinweg erhalten bleibt.

Das ist ein interessanter Kandidat zur Untersuchung auf allgemeine Windows-Kompatibilität.

Download Assistant

Die Installationskette verwendet Java/JavaFX und .NET.

PowerShell-Schritte sind signiert und scheitern bei einer Windows-Vertrauensprüfung unter Wine.

vstenv umgeht dies, indem es die Pakete selbst extrahiert und installiert.

Hier ist zu prüfen, ob das Problem durch eine allgemeine Wine-Verbesserung bei PowerShell, Zertifikaten oder Windows-Trust-APIs gelöst werden könnte.

Forschungsauftrag

Nicht vorschnell davon ausgehen, dass der gesamte Steinberg Activation Manager eine anwendungsspezifische Sonderlösung benötigt.

Stattdessen:

Alle benötigten Windows-APIs identifizieren.
Wine-Implementierungsstand feststellen.
Fehler mit Wine-Debug-Ausgaben reproduzieren.
Prüfen, ob ein allgemeiner API-Fix möglich ist.
Die bereits funktionierenden vstenv-Anpassungen als Referenz nutzen.

Wichtig: Die aktuelle Steinberg-Lizenzierung ist von der alten eLicenser-Technologie zu unterscheiden. Der eLicenser-Dienst wurde am 20. Mai 2025 eingestellt.

Referenzen:

https://o.steinberg.net/index.php?L=0&id=15263

https://forums.steinberg.net/t/elicenser-service-closed-down-on-may-20-2025/909172

4. Audiohardware: Allen & Heath SQ-5

Die vorhandene bzw. vorgesehene Hardware ist eine:

Allen & Heath SQ-5

Produktinformationen:

https://www.allen-heath.com/hardware/sq/sq-5/

Die SQ-5 verfügt über ein USB-Class-Compliant-Audiointerface.

Laut Hersteller:

32 USB-Audioeingänge.
32 USB-Audioausgänge.
24 Bit.
48 beziehungsweise 96 kHz.

Die Absicht ist eine vollständige bidirektionale Integration mit Cubase.

Gewünschte Funktion
32 getrennte Audiokanäle von der SQ-5 nach Cubase.
32 getrennte Audiokanäle von Cubase zurück zur SQ-5.
Cubase als Mehrspur-Recorder.
SQ-5 als Mischpult.
Gleichzeitige Aufnahme und Wiedergabe.
Niedrige Latenz.
Zuverlässiger Dauerbetrieb.

Das Routing selbst ist für die erste technische Machbarkeitsprüfung nicht relevant.

Zunächst muss lediglich bewiesen werden, dass die gesamte Audioverbindung funktioniert.

Geplante Architektur
text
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


WineASIO:

https://github.com/wineasio/wineasio

Wichtige technische Punkte:

WineASIO ist eine ASIO-zu-JACK-Brücke.
PipeWire kann über pipewire-jack als JACK-Server dienen.
Die SQ-5 sollte über den Linux-USB-Audiotreiber angesprochen werden.
Es wird kein Windows-ASIO-Treiber von Allen & Heath benötigt.
Testplan
SQ-5 unter Linux erkennen.
USB-Audio-Geräteparameter prüfen.
32 Eingänge und 32 Ausgänge verifizieren.
Native Linux-Audioanwendung zum Kanaltest verwenden.
WineASIO einrichten.
ASIO-Kanalzahl überprüfen.
Cubase testen.
Gleichzeitige Aufnahme und Wiedergabe prüfen.
Latenztests mit 64, 128, 256 und 512 Samples durchführen.
Langzeittest mit realistischen Audio-Lasten.

Nicht voraussetzen, dass Class Compliance automatisch eine vollständige 32×32-Funktionalität unter WineASIO garantiert.

5. RME Fireface UC

Vorhandene alternative Hardware:

RME Fireface UC

Produktinformationen:

https://rme-audio.de/de_fireface-uc.html

Wichtig ist die Unterscheidung zwischen PC- und Mac-Firmware.

Das Gerät lässt sich zwischen zwei Übertragungsmodi umschalten.

Die Mac-Firmware macht das Audiointerface jedoch nicht Class Compliant.

RME Support hat im Februar 2025 ausdrücklich bestätigt, dass das Fireface UC keinen Class-Compliant-Audio-Modus unterstützt.

Quelle:

https://forum.rme-audio.de/viewtopic.php?id=41206

Allerdings ist MIDI Class Compliant.

Das bedeutet:

Ein gewöhnlicher Linux-USB-Audiotreiber reicht nicht aus.
WineASIO kann das fehlende Linux-Hardwareprotokoll nicht ersetzen.
Ein möglicher nativer Linux-Treiber wäre ein eigenständiges Forschungsprojekt.

Priorität: niedrig gegenüber der SQ-5.

6. Wie man zu WineHQ beiträgt

Wine ist ein offenes Projekt. Externe Entwickler können Änderungen einreichen.

Offizielle Projektseite:

https://gitlab.winehq.org/wine/wine

Wine-Staging:

https://github.com/wine-staging/wine-staging

Grundsätzlicher Entwicklungsprozess
Problem reproduzieren.
Betroffene Windows-API identifizieren.
Wine-Implementierung untersuchen.
Fehlerursache feststellen.
Allgemeine Lösung entwickeln.
Regressionstests schreiben.
Patch auf einer sauberen Wine-Basis testen.
Code-Review durchführen.
Patch über den vorgesehenen Wine-Entwicklungsprozess einreichen.
Rückmeldungen der Wine-Entwickler einarbeiten.
Qualitätskriterien

WineHQ wird einen Patch eher akzeptieren, wenn:

Er das Verhalten der dokumentierten Windows-API korrekt implementiert.
Er nicht nur einen bestimmten Programmnamen behandelt.
Er keine anderen Anwendungen beschädigt.
Er automatisierte Tests enthält.
Er wartbar ist.
Er möglichst wenige Sonderfälle enthält.

Ein Patch wird nicht allein deshalb abgelehnt, weil er ursprünglich durch Cubase oder DxO notwendig wurde.

Entscheidend ist die technische Allgemeingültigkeit.

Rolle von Wine-Staging

Wine-Staging ist eine wichtige Zwischenstation für experimentelle Änderungen.

Es ist jedoch nicht mit einer automatischen Upstream-Aufnahme gleichzusetzen.

Ein Patch kann dort lange verbleiben oder wieder entfernt werden.

Das Projekt sollte daher nicht einfach Patches sammeln, sondern aktiv prüfen, welche Änderungen für WineHQ geeignet sind.

7. Empfohlene Arbeitsweise für zukünftige Coding-Agenten
Phase A – Bestandsaufnahme

Zunächst keine neuen Patches schreiben.

Für beide Projekte:

Repositories vollständig klonen.
Aktuelle Commits dokumentieren.
Patch-Dateien erfassen.
Abhängigkeiten und Build-Skripte untersuchen.
Bereits upstream befindliche Änderungen identifizieren.
Wine- und Wine-Staging-Versionen feststellen.

Ergebnis: Eine vollständige Patch-Inventarliste.

Phase B – Klassifizierung

Jeden Patch einer Kategorie zuordnen:

Kategorie	Beschreibung
A	Allgemeine Windows-API-Implementierung
B	Allgemeiner Wine-Bugfix
C	Allgemeine Linux-Integration
D	Anwendungsspezifischer Workaround
E	Externe Ersatzimplementierung
F	Installer-/Deployment-Anpassung
G	Bereits upstream oder inzwischen überflüssig

Zusätzlich für jeden Patch dokumentieren:

Quelldatei.
Geänderte Wine-Komponente.
Ursprünglicher Fehler.
Reproduzierbarkeit.
Testabdeckung.
Abhängigkeiten.
Upstream-Status.
Risiken und Regressionen.
Phase C – Priorisierung

Empfohlene Reihenfolge:

Kleine, klar abgegrenzte Wine-Bugfixes.
HID-Parser.
DirectComposition und Direct2D.
DXGI-Verbesserungen.
OLE und Drag & Drop.
Audio-Thread-Priorisierung.
Steinberg Activation Manager und Credential-Speicherung.
DxO-spezifische Windows-API-Lücken.
Phase D – Upstream-Vorbereitung

Für jeden geeigneten Patch:

Neueste Wine-Version als Basis verwenden.
Bereits vorhandene Änderungen entfernen.
Patch möglichst klein halten.
Tests ergänzen.
Lizenz und Urheberschaft überprüfen.
Dokumentation erstellen.
Einreichung vorbereiten.

Keine fremden Patches ohne Prüfung übernehmen.

Phase E – Integrationstest

Langfristig soll eine möglichst normale Wine-Installation ausreichen.

Anwendungstests:

Cubase

Installation.
Lizenzierung.
GUI.
MIDI.
Audio.
SQ-5 32×32.
Niedrige Latenz.
Langzeitstabilität.

DxO PhotoLab

Installation.
Lizenzierung.
RAW-Import.
RAW-Entwicklung.
DeepPRIME.
GPU-Beschleunigung.
KI-Funktionen.
Stapelverarbeitung.
Export.
8. Wichtige Grundsätze
Keine Anwendungssonderbehandlung in Wine einbauen, wenn eine allgemeine API-Implementierung möglich ist.
Keine funktionierenden Upstream-Änderungen duplizieren.
Nicht davon ausgehen, dass ein funktionierender Patch automatisch korrekt implementiert ist.
Workarounds und echte Windows-API-Implementierungen getrennt behandeln.
Wine, Wine-Staging und externe Forks getrennt betrachten.
Bei jeder Wine-Version erneut prüfen, ob lokale Patches noch notwendig sind.
Alle wichtigen Erkenntnisse reproduzierbar dokumentieren.
Keine proprietären Lizenzmechanismen umgehen.
Keine unnötigen Änderungen an bestehenden Windows-Installationen des Nutzers vornehmen.
Das langfristige Ziel ist eine möglichst normale Linux-Distribution mit offiziellem Wine.
9. Erste Aufgabenstellung für den nächsten Agenten

Bitte beginne mit einer technischen Bestandsaufnahme und noch nicht mit der Implementierung neuer Patches.

Erstelle folgende Ergebnisse:

A. vstenv

Vollständige Liste aller Wine-Patches.
Zuordnung zu den betroffenen Wine-DLLs und Komponenten.
Aktueller Upstream-Status.
Bereits upstream überflüssige Patches.
Priorisierung geeigneter WineHQ-Beiträge.

B. DxO

Existenz und Aktualität der genannten Repositories verifizieren.
Vollständige Quellcodeanalyse.
Wine-Patches von externen DLLs und Linux-Hilfsprogrammen unterscheiden.
Allgemeine Windows-API-Probleme identifizieren.
Upstream-Potenzial bewerten.

C. Steinberg

Activation Manager und Download Assistant getrennt untersuchen.
Bereits bestehende vstenv-Lösungen dokumentieren.
Allgemeine Windows-API-Probleme identifizieren.
Möglichkeiten zur Reduzierung anwendungsspezifischer Workarounds prüfen.

D. Audio

SQ-5 Class-Compliant-Funktion unter Linux verifizieren.
32×32-Kanalbetrieb nachweisen.
WineASIO-Integration untersuchen.
Echtzeit-Scheduling und Latenzprobleme dokumentieren.

E. Gesamtstrategie

Priorisierte Roadmap erstellen.
Aufwand pro Patch abschätzen.
Abhängigkeiten darstellen.
Teststrategie entwickeln.
Konkrete erste Upstream-Beiträge vorschlagen.

Wichtig: Jede technische Aussage muss auf den tatsächlichen Quellcode, eine reproduzierbare Messung oder eine belastbare Dokumentation zurückgeführt werden. Frühere Gesprächsaussagen sind keine technische Evidenz.

10. Projektvision

Das Ziel ist nicht, ein spezielles Linux-System für zwei Windows-Anwendungen zu bauen.

Das Ziel ist, Wine so weit zu verbessern, dass professionelle Audio- und Fotoproduktionssoftware unter Linux zuverlässig funktioniert.

Cubase und DxO sind die Ausgangspunkte.

Die eigentliche Leistung wäre eine Reihe sauberer, allgemeiner Verbesserungen, die langfristig allen Wine-Anwendern zugutekommen.