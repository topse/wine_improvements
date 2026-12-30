# wine_improvements

Dieses Repository sammelt Vorarbeit, um **Wine durch qualifizierte Bugreports zu kleinen Verbesserungen zu verhelfen**. Ausgangspunkt sind Lücken, die Steinberg Cubase und DxO PhotoLab unter Linux betreffen. Das Ergebnis sind ein wiederholbarer Ablauf für solche Reports und eine priorisierte Liste der ersten Reports. Zuerst kommen die Lücken von DxO PhotoLab; danach ist zu entscheiden, ob Lücken aus dem Projekt vstenv folgen.

Alles ist auf Deutsch; die Reports selbst werden bei WineHQ eingereicht (Bugzilla), und zwar vom Eigentümer unter eigenem Namen mit Hinweis auf KI-Unterstützung beim Entwurf.

## Was dieses Repository nicht ist

- Kein Wine-Code und keine Patchsammlung. Wine nimmt keinen LLM-generierten Code an; vstenv und die DxO-Projekte pflegen ihre Patches selbst.
- Keine Anleitung, Cubase oder DxO PhotoLab unter Linux zum Laufen zu bringen. Dafür gibt es [vstenv](https://github.com/dguedry/vstenv), [DxO-PhotoLab-Wine](https://github.com/rschr/DxO-PhotoLab-Wine) und [dxo-linux](https://github.com/significantwear395/dxo-linux).
- Kein Werkzeug zur Umgehung von Lizenzen oder Kopierschutz. Die Online-Aktivierung der Hersteller bleibt unangetastet.
- Keine Ablage für Logs oder Installer. Logs können private Daten enthalten und werden außerhalb des Repos aufbewahrt.

## Wo liegt was

| Pfad | Inhalt |
|---|---|
| `docs/hintergrund.md` | Ursprungsidee, warum sich das Ziel geändert hat, geparkte Themen (Audio-Hardware, Phasenplan) |
| `docs/bestandsaufnahme/` | Sechs Berichte vom 2026-12-30 mit Befunden zu vstenv, DxO, Steinberg, Wine-Regeln, Bugzilla und KI-Praxis; Inhaltsverzeichnis in `docs/bestandsaufnahme/README.md` |
| `docs/bugreports/ablauf.md` | Der wiederholbare Ablauf für einen qualifizierten Bugreport |
| `docs/bugreports/kandidaten.md` | Priorisierte Liste der ersten Reports |
| `docs/bugreports/dxo-reproduktionslauf.md` | Checkliste für den ersten Reproduktionslauf mit DxO PhotoLab |
| `docs/bugreports/uebergabe-windows.md` | Offener Messauftrag für den Windows-Rechner |
| `testprogramme/` | Kleine Testprogramme, die je eine Lücke ohne die Anwendung belegen; KI-geschrieben, nicht Teil der Reports |
| `docs/agents/`, `docs/adr/`, `CLAUDE.md` | Arbeitsanweisungen für Coding-Agenten und Entscheidungen |

Stand: 2026-12-30. Die Befunde sind eine Momentaufnahme (Wine 12.0-rc3).
