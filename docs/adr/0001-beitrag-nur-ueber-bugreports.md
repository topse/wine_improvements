---
status: accepted
---

# Beitrag zu Wine nur über Bugreports

Das Projekt begann mit der Idee, Coding-Agenten Wine-Patches schreiben zu lassen, damit Cubase und DxO PhotoLab unter Linux laufen. Wine nimmt seit April 2026 keinen LLM-generierten Code an, und für den Betrieb der Programme existieren mit vstenv, dxo-linux und DxO-PhotoLab-Wine bereits gepflegte Lösungen. Entschieden am 2026-12-30: Dieses Repository trägt zu Wine ausschließlich qualifizierte Bugreports bei, mit eigenen Reproduktionsläufen und Messungen als Beleg; es enthält keinen Code für Wine und keine eigene Patchsammlung.

## Considered Options

- **KI-geschriebene Patches bei WineHQ einreichen.** Verworfen: verstößt gegen Wines Developer FAQ und Clean Room Guidelines (`docs/bestandsaufnahme/04-externe-fakten.md`, Abschnitt 1).
- **Patches von Hand schreiben.** Verworfen: Der Eigentümer war professioneller C-Entwickler, hat dafür aber keine Zeit; der Aufwand entspricht einer Vollzeitstelle.
- **Eigene Patchsammlung, die vstenv, die DxO-Projekte und das jeweils neueste Wine zusammenführt.** Verworfen: vstenv pflegt rund 20.000 Zeilen gegen eine gepinnte Wine-Version selbst, und die DxO-Projekte ändern das Präfix, nicht den Wine-Build (`docs/bestandsaufnahme/01-vstenv-patch-inventar.md`, `02-dxo-analyse.md`).
- **Entwicklung bezahlen.** Vorerst verworfen: Es gibt nichts Konkretes zu beauftragen.

## Consequences

- Dass Cubase und PhotoLab beim Eigentümer laufen, ist kein Ziel dieses Repositorys; dafür nutzt er die genannten Fremdprojekte direkt.
- Testprogramme dürfen hier KI-geschrieben entstehen, werden aber weder eingereicht noch in Reports verlinkt. Ein Verhaltensreport nennt stattdessen den Funktionsprototyp und eine Tabelle der Aufrufe: Eingabewerte und Vorbedingungen, Ergebnis unter Windows, Ergebnis unter Wine. Den Quelltext gibt es nur, wenn ein Wine-Entwickler danach fragt, dann mit dem Hinweis auf seine KI-Herkunft. Kein Wine-Maintainer hat diese Lesart bestätigt (`docs/bestandsaufnahme/06-ki-in-bugreports.md`, Abschnitt 5).
- Nach der ersten Runde DxO-Reports liegt ein Haltepunkt: Erst die Reaktion der Wine-Entwickler entscheidet, ob weitere folgen.
- Fällt Wines LLM-Regel, ist diese Entscheidung neu zu prüfen.
