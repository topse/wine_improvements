# Bugzilla-Suche zu den DxO-Lücken

Stand: 2026-12-30. Quelle: WineHQ-Bugzilla-REST (`https://bugs.winehq.org/rest/bug?quicksearch=ALL <Begriff>`),
je Lücke aus `02-dxo-analyse.md` ein oder zwei Suchbegriffe. Gelesen wurden die Trefferlisten sowie der
erste Kommentar der Bugs 60082 und 58192; die übrigen Einträge nur als Titel und Status.

## Ergebnis je Lücke

| Lücke | Suchbegriffe | Treffer | Folgerung |
|---|---|---|---|
| L4 `kernel32!UnregisterApplicationRecoveryCallback` fehlt | `UnregisterApplicationRecoveryCallback`, `RegisterApplicationRecoveryCallback` | 60082 (UNCONFIRMED, 2026-07-28), 43817 (CLOSED FIXED) | Kein eigener Eintrag. 60082 nennt den fehlenden Export als ersten Blocker für Adobe Elements 2023, ist aber unter `mshtml` einsortiert und behandelt danach andere Fehler. |
| L1 `RandomAccessStreamReference::CreateFromStream` gibt `E_NOTIMPL` | `CreateFromStream`, `RandomAccessStreamReference` | 56106 (CLOSED FIXED) | Kein offener Eintrag. 56106 hat nur die Klasse eingeführt (Roon). |
| L2 `mscms` `WcsGetDefaultColorProfile[Size]`, `WcsGetUsePerUserProfiles` als Stubs | beide Funktionsnamen | 48541, 45861 (beide CLOSED FIXED) | Kein offener Eintrag. Beide alten Bugs wurden geschlossen, als die Stubs hinzukamen; dass die Stubs fehlschlagen, ist nirgends gemeldet. |
| L3 `dxcore` `IsAttributeSupported`, `QueryState`, `SetState` als Stubs | `dxcore` | 58192 (UNCONFIRMED, zuletzt 2026-09-11), 58133 (CLOSED FIXED), 58858 (UNCONFIRMED) | 58192 fordert eine erweiterte `dxcore`-Implementierung (Mesa Dozen). Passender Ort, um Belege zu ergänzen statt neu zu melden. |
| L5 `concrt140` `_Concurrent_queue_iterator_base_v4` | Name, `Concurrent_queue_iterator` | keine | Kein Eintrag. |

## Einträge mit DxO-Bezug

- **43817** (CLOSED FIXED, kernel32, 2017–2020): „Multiple .NET applications (Chime, DxO Photolab 2 trial) crash,
  need RegisterApplicationRecoveryCallback to return S_OK". Das Gegenstück zu L4 wurde also schon einmal wegen
  PhotoLab behoben.
- **45277** (NEW, winevulkan, 2018, zuletzt 2026-02-13): Vulkan-Rendering in Kindfenstern, nennt DxO PhotoLab.
- **47078** (UNCONFIRMED, 2019): DxO Nik Collection, Installation ohne Internetverbindung. Nicht PhotoLab.

Alle weiteren Treffer zu „DxO" sind Teilwort-Treffer auf `d3dxof` und haben keinen Bezug.

## Nicht geprüft

- Offene Merge Requests auf gitlab.winehq.org zu denselben Funktionen.
- Ob die Lücken in einem echten PhotoLab-Lauf auf unverändertem aktuellem Wine auftreten (eigene Logs fehlen).
- Die AppDB (per Anubis gesperrt).
