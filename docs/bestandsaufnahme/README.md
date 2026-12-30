# Bestandsaufnahme: Inhaltsverzeichnis

Stand: 2026-12-30. Die sechs Berichte sind eine **Momentaufnahme** (Wine master 12.0-rc3, vstenv Commit `c216a936`). Sie beschreiben, was an diesem Tag gelesen und gegen Wine master geprüft wurde; nichts wurde ausgeführt oder gebaut. Spätere Wine-Versionen können die Befunde überholen.

| Bericht | Kernaussage |
|---|---|
| [`01-vstenv-patch-inventar.md`](01-vstenv-patch-inventar.md) | vstenv enthält 72 Wine-Patches gegen 11.17 mit Staging, 100 von 107 Commits tragen einen Claude-Trailer. Kein Patch hat einen Conformance-Test; die meisten Änderungen sind in master noch nicht enthalten, vier sind schon drin oder gegenstandslos. |
| [`02-dxo-analyse.md`](02-dxo-analyse.md) | Keines der beiden DxO-Projekte enthält einen Patch gegen den Wine-Quelltext. Fünf kleine Wine-Lücken (L1 bis L5) sind in master bestätigt offen; eine Umgehung der Lizenzprüfung wurde nicht gefunden. |
| [`03-steinberg-und-audio.md`](03-steinberg-und-audio.md) | Activation Manager und Download Assistant sind getrennt untersucht; kein Lizenz-Bypass, der Wine-Eingriff betrifft nur Credential-Attribute. Cubase-Tests laufen fast alle auf 14.0.41; WineASIO ist auf 16/16 voreingestellt, 32/32 wurde nirgends getestet. |
| [`04-externe-fakten.md`](04-externe-fakten.md) | Wine nimmt seit 2026-04-14 ausdrücklich keinen LLM-Code an. DirectComposition ist in master nur ein Stub, Echtzeit-Scheduling fehlt, WinML fehlt; SQ-5, RME Fireface UC, WineASIO und eLicenser sind geprüft. |
| [`05-bugzilla-suche-dxo.md`](05-bugzilla-suche-dxo.md) | Für vier der fünf DxO-Lücken gibt es keinen offenen Bugzilla-Eintrag; für `dxcore` existiert Bug 58192, an den Belege angehängt werden können. |
| [`06-ki-in-bugreports.md`](06-ki-in-bugreports.md) | KI-gestützte Bugreports sind erlaubt und gängige Praxis, die LLM-Regel betrifft nur Code. Knappe, belegte Reports führen zu Fixes; lange KI-Analysen werden von einzelnen Kernentwicklern abgelehnt. |

Einordnung der Berichte in das Projekt: [`../hintergrund.md`](../hintergrund.md).
