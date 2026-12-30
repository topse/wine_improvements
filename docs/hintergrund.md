# Hintergrund: Ursprungsidee, Zielwechsel, Geparktes

Stand: 2026-12-30. Fundstellen: `01` bis `06` bezeichnen die Berichte unter `docs/bestandsaufnahme/`, `§` den Abschnitt darin.

## Ursprungsidee

Der Eigentümer will perspektivisch weitgehend auf Linux wechseln. Zwei Windows-Programme verhindern das: Steinberg Cubase (Musikproduktion) und DxO PhotoLab (RAW-Entwicklung). Das ursprüngliche Briefing (inzwischen aus dem Repo entfernt) wollte nicht nur Workarounds sammeln, sondern Wine so verbessern, dass beide Programme ohne Spezialforks laufen. Cubase und DxO sollten als Testfälle dienen; die Ergebnisse sollten als Patches an WineHQ zurückgehen.

Drei Ausgangsprojekte sollten ausgewertet werden:

| Projekt | URL | Schwerpunkt laut Briefing |
|---|---|---|
| vstenv | https://github.com/dguedry/vstenv | Windows-Audioprogramme unter Linux: angepasste Wine-Patches, WineASIO, Steinberg-Anpassungen |
| DxO-PhotoLab-Wine | https://github.com/rschr/DxO-PhotoLab-Wine | Installation, .NET, Wine-Konfiguration |
| dxo-linux | https://github.com/significantwear395/dxo-linux | GPU-Beschleunigung, DXVK, WinML-Ersatz, ONNX Runtime |

## Warum sich das Ziel geändert hat

Die Bestandsaufnahme hat die Annahmen des Briefings geprüft. Drei Befunde haben den Kurs bestimmt:

1. **Wine nimmt keinen LLM-generierten Code an.** Seit dem Wiki-Commit `245e599` (2026-04-14) steht das in der Developer-FAQ und in den Clean-Room-Richtlinien; der Grund ist die ungeklärte Urheberrechts- und Lizenzlage, nicht die Qualität (`04` §1). Eigene Wine-Patches, die mit einem KI-Agenten entstehen, sind damit kein gangbarer Weg. Die vstenv-Patches sind selbst KI-unterstützt entstanden (100 von 107 Commits tragen einen `Co-Authored-By: Claude`-Trailer, `01` §5.3), und das vstenv-Projekt sagt selbst, sie dürften weder eingereicht noch zitiert oder verlinkt werden (`01` §5.1).
2. **Die Ausgangsprojekte leisten das Patchen schon.** vstenv enthält 72 Wine-Patches gegen Wine 11.17 mit vollem wine-staging-Satz (`01` §1). Die beiden DxO-Projekte enthalten dagegen keinen einzigen Patch gegen den Wine-Quelltext; sie wirken von außen (Proxy-DLLs, Binärpatches, Registry, Installer) (`02` §1). Eine eigene Patchsammlung wäre eine Dublette.
3. **Bugreports sind der zulässige Weg, auch KI-gestützt.** Die Regel gilt laut Praxis nur für Code, der in Wine landet. Knappe, belegte Reports führen zu Fixes, die Wine-Entwickler selbst schreiben; lange KI-Analysen werden dagegen abgelehnt (`06`, Kurzantwort und §1 bis §4).

Neues Ziel: Wine durch qualifizierte Bugreports zu kleinen Verbesserungen verhelfen, ausgehend von den Lücken, die Cubase und DxO PhotoLab betreffen. Am Ende stehen ein wiederholbarer Ablauf (`docs/bugreports/ablauf.md`) und eine priorisierte Liste der ersten Reports (`docs/bugreports/kandidaten.md`).

Weitere Festlegungen:

- Kein eigener Wine-Code, keine eigene Patchsammlung, keine bezahlte Entwicklung, keine handgeschriebenen Patches.
- Dass die Programme beim Eigentümer laufen, ist nicht Ziel dieses Repos. Dafür dienen vstenv bzw. die DxO-Projekte direkt.
- Reihenfolge: zuerst die DxO-Lücken, weil sie niemand sonst meldet (`05`). Bei Lücken aus vstenv wird vorab geprüft, ob der vstenv-Autor sie selbst bei WineHQ meldet.
- Lizenzen: Cubase bis Version 15 (16 folgt), DxO PhotoLab in der aktuellen Version.
- Haltepunkt: erst die erste Runde DxO-Reports einreichen, einige Wochen die Reaktion abwarten, dann über weitere Reports entscheiden.

## Was das Briefing richtig und was es falsch eingeschätzt hat

Nur die Punkte, die für die weitere Arbeit zählen:

| Aussage im Briefing | Geprüfter Stand | Fundstelle |
|---|---|---|
| Die DxO-Projekte seien Installer und GPU-Ersatz | Grob richtig, aber unvollständig: beide enthalten auch kleine Wine-Lücken-Workarounds (WinRT-Stream, `mscms`, `dxcore`, `concrt140`, `kernel32`-Export) | `02` §1, §6 |
| Wine-Patches in den DxO-Projekten | Falsch: kein Quelltextpatch an Wine | `02` §1 |
| WinML-Ersatz sei ein denkbares Wine-Thema | Nein: in Wine master gibt es kein `windows.ai.*`, `directml` oder `winml`; `Microsoft.AI.MachineLearning.dll` ist eine Anwendungs-DLL | `02` §4.4, §8; `04` §9 |
| Steinberg-Lizenzierung funktioniere nicht grundsätzlich unter Wine: zu pauschal | Bestätigt. Der einzige Wine-Eingriff für den Activation Manager ist ein Patch für Credential-Attribute in `advapi32`; ein Lizenz- oder Kopierschutz-Bypass wurde nicht gefunden | `03` §A.1, §B |
| eLicenser-Dienst am 20. Mai 2025 eingestellt | Bestätigt (Steinberg-Forum, 2025-03-10). Aktuelle Cubase-Versionen laufen über Steinberg Licensing; Cubase 16 erschien am 2026-11-04 | `04` §7 |
| DirectComposition fehle in Wine; Staging habe viel | Bestätigt: master hat nur Stubs (`E_NOTIMPL`); Staging hat eine 67-Patch-Serie, die nicht als Merge Request eingereicht ist | `04` §3 |
| Audio-Thread-Priorisierung: Staging habe sie entfernt, weil upstream | Irreführend: upstream gibt es nur `nice` über `setpriority`; `SCHED_FIFO` oder `SCHED_RR` gibt es weder in Staging noch in master (`FIXME` in `server/thread.c`) | `04` §4 |
| HID-Parser für große Deskriptoren als guter Kandidat | Der Patch `hidparse-large-descriptors` ist laut Inventar ein kleiner, allgemeiner Kandidat mit unverändertem master-Kontext; der genannte Anlass (Komplete Kontrol S88 MK1) wurde nicht geprüft | `01` §1 |

## Geparkt / nicht Teil dieses Repos

Alles hier ist weiter interessant, aber kein Ziel mehr. Es wird nicht gepflegt. Wo die Bestandsaufnahme etwas geprüft hat, steht der Befund mit Fundstelle; die übrigen Aussagen stammen unverändert aus dem Briefing und sind **ungeprüft**.

### Audio-Hardware: Allen & Heath SQ-5 (32×32)

Wunsch: Cubase als Mehrspur-Recorder mit 32 getrennten Kanälen von und zur SQ-5 (Mischpult), gleichzeitige Aufnahme und Wiedergabe, niedrige Latenz, Dauerbetrieb. Geplante Architektur:

```text
Cubase unter Wine -> ASIO -> WineASIO -> JACK-API -> PipeWire-JACK -> ALSA -> SQ-5 (USB 32x32)
```

Geprüfter Stand:

- Class compliant und 32 Ein- plus 32 Ausgänge bei 48 oder 96 kHz laut Herstellerseiten (nur Suchauszüge, die Seiten lieferten HTTP 403). Dass die SQ-5 UAC2 spricht, ist nicht ausdrücklich belegt. Ein SQ-spezifischer Quirk im Linux-Kernel (`sound/usb`) existiert nicht; ob das Gerät ohne ihn sauber läuft, ist offen. Ein belastbarer Linux-Bericht mit allen 32 Kanälen wurde nicht gefunden (`04` §5).
- WineASIO: letzte Version 1.3.0 (2025-07-24), Voreinstellung 16 Ein und 16 Aus. Im Upstream-Code `asio.c` gibt es keine Obergrenze für die Kanalzahl; der Rückgabewert von `jackbridge_port_register` wird nicht geprüft. vstenv erlaubt 0 bis 128 Kanäle pro Richtung. **32/32 wurde nirgends getestet**, weder in vstenv noch in der Bestandsaufnahme (`03` §D.1, §D.2; `04` §8).
- Alternative PipeASIO (https://github.com/M0n7y5/pipeasio, https://m0n7y5.github.io/pipeasio/): nativer PipeWire-ASIO-Treiber, Version 1.10.1, Standard 2 Ein/2 Aus, Cubase wird nicht erwähnt; alles Selbstangaben der Projektseite. Ein Anwender hat laut vstenv-Issue #45 WineASIO und PipeASIO 1.10.0 getestet, aber nur zur GUI (`04` §8; `03` §D.1).
- Echtzeit: vstenv misst Cubase mit 64 Samples über 30 Sekunden auf PipeWire-Null-Senken; ntsync war entscheidend. Keine Roundtrip-Latenz, keine echte Hardware, keine 32 Kanäle (`03` §D.5).

Testplan aus dem Briefing (unverändert, ungeprüft):

1. SQ-5 unter Linux erkennen.
2. USB-Audio-Geräteparameter prüfen.
3. 32 Eingänge und 32 Ausgänge verifizieren.
4. Native Linux-Audioanwendung zum Kanaltest verwenden.
5. WineASIO einrichten.
6. ASIO-Kanalzahl überprüfen.
7. Cubase testen.
8. Gleichzeitige Aufnahme und Wiedergabe prüfen.
9. Latenztests mit 64, 128, 256 und 512 Samples.
10. Langzeittest mit realistischen Audio-Lasten.

Das Briefing hielt zusätzlich fest: Class Compliance garantiert nicht automatisch volle 32×32-Funktion unter WineASIO. Das bleibt eine offene Frage (siehe oben).

### Audio-Hardware: RME Fireface UC

Laut RME-Support (Februar 2025) hat das Fireface UC keinen Class-Compliant-Modus; Linux-Nutzung sei nicht möglich. Im Kernel (`sound/usb`) gibt es keinen Eintrag, ein Reverse-Engineering-Projekt wurde nicht gefunden (`04` §6; Forum: https://forum.rme-audio.de/viewtopic.php?id=41206). Ein nativer Treiber wäre ein eigenständiges Forschungsprojekt, Priorität niedrig gegenüber der SQ-5. Die Aussagen des Briefings zur PC-/Mac-Firmware-Umschaltung und zu Class-Compliant-MIDI wurden nicht geprüft.

### Patch-Klassifizierung und Phasen A bis E

Das Briefing sah vor: Phase A Bestandsaufnahme, B Klassifizierung (Kategorien A allgemeine API-Implementierung, B allgemeiner Wine-Bugfix, C allgemeine Linux-Integration, D anwendungsspezifischer Workaround, E externe Ersatzimplementierung, F Installer/Deployment, G bereits upstream oder überflüssig), C Priorisierung, D Upstream-Vorbereitung (Patch auf aktueller Wine-Basis, klein, mit Tests, Lizenz geprüft), E Integrationstest von Cubase und PhotoLab auf normalem Wine.

- Phase A und B sind mit `01` bis `03` erledigt; dort stehen die Kategorien A bis G.
- Phase D in dieser Form entfällt: Wine nimmt keinen LLM-Code an (`04` §1), und Einreichungen laufen ohnehin nur als Merge Request auf gitlab.winehq.org mit echtem Namen (`04` §1).
- Phase E (Cubase und PhotoLab laufen auf normalem Wine) ist das ferne Fernziel der Wine-Verbesserungen, aber nicht Aufgabe dieses Repos.
- Die Priorisierungsreihenfolge des Briefings (kleine Bugfixes, HID-Parser, DirectComposition und Direct2D, DXGI, OLE/Drag & Drop, Audio-Thread-Priorisierung, Steinberg Activation Manager, DxO-Lücken) ist durch die neue Reihenfolge ersetzt: zuerst DxO, dann vstenv-Lücken.

Die Qualitätskriterien des Briefings für Patches (korrekte Umsetzung der dokumentierten API, keine Sonderbehandlung nach Programmname, Tests, wenige Sonderfälle) sind für künftige Reports als Maßstab nützlich: Sie beschreiben, was Wine-Entwickler aus einem Report ableiten.

### Projektvision

Das Briefing formulierte als Vision, Wine so zu verbessern, dass professionelle Audio- und Fotosoftware auf einer normalen Linux-Distribution mit offiziellem Wine zuverlässig läuft, durch allgemeine statt programmspezifische Verbesserungen. Dieses Repo trägt dazu nur den Teil bei, den ein Außenstehender ohne eigenen Wine-Code leisten kann: qualifizierte Bugreports.

### Grundsätze aus dem Briefing, die weiter gelten

- Keine proprietären Lizenzmechanismen umgehen. Die Bestandsaufnahme fand in den untersuchten Projekten keine Umgehung (`02` §7, `03` §B); die Grenze bleibt: Die Online-Aktivierung von DxO und Steinberg bleibt unangetastet.
- Aussagen müssen auf Quellcode, reproduzierbare Messung oder belastbare Dokumentation zurückgehen; Gesprächsaussagen sind keine Evidenz.
- Bei jeder neuen Wine-Version erneut prüfen, ob eine Lücke noch besteht.
