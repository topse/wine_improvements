# L2-Messung

- System: Wine 12.0-rc3 (meldet sich als Windows 10.0.19045)
- Farbverzeichnis: `C:\windows\system32\spool\drivers\color`
- GetStandardColorSpaceProfileW(LCS_sRGB): `C:\windows\system32\spool\drivers\color\srgb color space profile.icm`
- Scope 0 = SYSTEM_WIDE, 1 = CURRENT_USER
- Vor jedem Aufruf: SetLastError(0xdeadbeef), Ausgabepuffer vorbelegt; "unveraendert" = Vorbelegung noch da

Geraete:

- NULL: `NULL`
- unbekannt: `L2 no such device`
- adapter0.Name: `\\.\DISPLAY1`
- monitor0.0.ID: `MONITOR\Default_Monitor\{4D36E96E-E325-11CE-BFC1-08002BE10318}\0000`
- monitor0.0.Key: `\Registry\Machine\System\CurrentControlSet\Control\Class\{4D36E96E-E325-11CE-BFC1-08002BE10318}\0000`

## WcsGetUsePerUserProfiles(device, CLASS_MONITOR, &use)

| Geraet | Rueckgabe | GetLastError | use |
|---|---|---|---|
| NULL | 0 | 120 | unveraendert |
| unbekannt | 0 | 120 | unveraendert |
| adapter0.Name | 0 | 120 | unveraendert |
| monitor0.0.ID | 0 | 120 | unveraendert |
| monitor0.0.Key | 0 | 120 | unveraendert |

## WcsGetDefaultColorProfileSize

| Scope | Geraet | Typ, Subtyp, ID | Rueckgabe | GetLastError | Groesse |
|---|---|---|---|---|---|
| 0 | NULL | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 0 | NULL | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | NULL | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | unbekannt | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 0 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 1 | NULL | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | NULL | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | unbekannt | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | 0 | 120 | unveraendert |
| 1 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | 0 | 120 | unveraendert |

## WcsGetDefaultColorProfile

Puffer: "gross" = 2048 Byte. "exakt" und "zu klein" (exakt minus 2 Byte) nur, wenn der grosse Puffer Erfolg hatte.
Letzte Spalte: Laenge des Namens in Byte mit Terminator, zum Vergleich mit der gemeldeten Groesse.

| Scope | Geraet | Typ, Subtyp, ID | Puffer (Byte) | Rueckgabe | GetLastError | Name | Byte |
|---|---|---|---|---|---|---|---|
| 0 | NULL | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | NULL | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | unbekannt | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 0 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | NULL | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | unbekannt | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | adapter0.Name | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.ID | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_PERCEPTUAL, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_DMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_CAMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
| 1 | monitor0.0.Key | CPT_GMMP, CPST_NONE, 0 | gross (2048) | 0 | 120 | unveraendert | |
