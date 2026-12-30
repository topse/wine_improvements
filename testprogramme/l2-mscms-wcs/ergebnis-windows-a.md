# L2-Messung unter Windows

Gemessen in der Nacht vom 2026-12-30 auf den 2026-12-31 auf Tobias' Windows-Rechner (Windows 11 Pro 26H2), zwei Bildschirme. Bildschirm 0 nutzt eigene Benutzereinstellungen, Bildschirm 1 nicht; beide haben systemweit ein Profil und auf Benutzerebene keins. Der Lauf dauerte rund 10 Minuten, weil viele Aufrufe mehrere Sekunden brauchen.

Für das öffentliche Repo bereinigt: Die Monitorkennungen (`AAA0000`, `BBB0000`) und die Profilnamen (`Monitor.icm`, `MonitorB.icm`) sind Platzhalter gleicher Länge. Sonst ist die Ausgabe unverändert.

- System: Windows 10.0.26300.10251
- Farbverzeichnis: `C:\WINDOWS\system32\spool\drivers\color`
- GetStandardColorSpaceProfileW(LCS_sRGB): `C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm`
- Scope 0 = SYSTEM_WIDE, 1 = CURRENT_USER
- Vor jedem Aufruf: SetLastError(0xdeadbeef), Ausgabepuffer vorbelegt; "unveraendert" = Vorbelegung noch da

Geraete:

- NULL: `NULL`
- unbekannt: `L2 no such device`
- adapter0.Name: `\\.\DISPLAY1`
- monitor0.0.ID: `MONITOR\AAA0000\{4d36e96e-e325-11ce-bfc1-08002be10318}\0003`
- monitor0.0.Key: `\Registry\Machine\System\CurrentControlSet\Control\Class\{4d36e96e-e325-11ce-bfc1-08002be10318}\0003`
- adapter1.Name: `\\.\DISPLAY2`
- monitor1.0.ID: `MONITOR\BBB0000\{4d36e96e-e325-11ce-bfc1-08002be10318}\0002`
- monitor1.0.Key: `\Registry\Machine\System\CurrentControlSet\Control\Class\{4d36e96e-e325-11ce-bfc1-08002be10318}\0002`

## WcsGetUsePerUserProfiles(device, CLASS_MONITOR, &use)

| Geraet | Rueckgabe | GetLastError | use |
|---|---|---|---|
| NULL | 0 | 87 | unveraendert |
| unbekannt | 1 | 2 | 0 |
| adapter0.Name | 1 | 2 | 0 |
| monitor0.0.ID | 1 | 0 | 1 |
| monitor0.0.Key | 1 | 0 | 1 |
| adapter1.Name | 1 | 2 | 0 |
| monitor1.0.ID | 1 | 2 | 0 |
| monitor1.0.Key | 1 | 2 | 0 |

## WcsGetDefaultColorProfileSize

| Scope | Geraet | Typ, Subtyp, ID | Rueckgabe | GetLastError | Groesse |
|---|---|---|---|---|---|
| 0 | NULL | CPT_ICC, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 87 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | unveraendert | 138 |
| 0 | NULL | CPT_DMP, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | 1 | 0 | 18 |
| 0 | NULL | CPT_GMMP, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | unbekannt | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | 5 | 24 |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | 5 | 24 |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | 1 | 5 | 24 |
| 0 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | adapter1.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | 5 | 26 |
| 0 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor1.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | 5 | 26 |
| 0 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | 1 | 5 | 26 |
| 0 | monitor1.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 0 | monitor1.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 87 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 1 | unveraendert | 138 |
| 1 | NULL | CPT_DMP, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | 1 | 0 | 18 |
| 1 | NULL | CPT_GMMP, CPST_NONE, 0 | 0 | 87 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | unbekannt | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | adapter1.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 2 | unveraendert |
| 1 | monitor1.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 2 | unveraendert |

## WcsGetDefaultColorProfile

Puffer: "gross" = 2048 Byte. "exakt" und "zu klein" (exakt minus 2 Byte) nur, wenn der grosse Puffer Erfolg hatte.
Letzte Spalte: Laenge des Namens in Byte mit Terminator, zum Vergleich mit der gemeldeten Groesse.

| Scope | Geraet | Typ, Subtyp, ID | Puffer (Byte) | Rueckgabe | GetLastError | Name | Byte |
|---|---|---|---|---|---|---|---|
| 0 | NULL | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | unveraendert | `C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm` | 138 |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (138) | 1 | unveraendert | `C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm` | 138 |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (136) | 0 | 122 | unveraendert | |
| 0 | NULL | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 1 | 0 | `D65.camp` | 18 |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | exakt (18) | 1 | 0 | `D65.camp` | 18 |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | zu klein (16) | 0 | 122 | unveraendert | |
| 0 | NULL | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | unbekannt | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | exakt (24) | 1 | 5 | `Monitor.icm` | 24 |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | zu klein (22) | 0 | 122 | unveraendert | |
| 0 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | adapter1.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor1.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | exakt (26) | 1 | 5 | `MonitorB.icm` | 26 |
| 0 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | zu klein (24) | 0 | 122 | unveraendert | |
| 0 | monitor1.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 0 | monitor1.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 1 | unveraendert | `C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm` | 138 |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | exakt (138) | 1 | unveraendert | `C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm` | 138 |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | zu klein (136) | 0 | 122 | unveraendert | |
| 1 | NULL | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 1 | 0 | `D65.camp` | 18 |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | exakt (18) | 1 | 0 | `D65.camp` | 18 |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | zu klein (16) | 0 | 122 | unveraendert | |
| 1 | NULL | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 87 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | unbekannt | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | adapter1.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
| 1 | monitor1.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 2 | unveraendert | |
