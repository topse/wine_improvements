# Übergabe an den Windows-Rechner

Für den Agenten auf Tobias' Windows-Rechner. Auslöser sind Sätze wie „Mach den Test zu Ende" oder „Mach deinen Teil des Tests". Erledige dann den offenen Auftrag unten von Anfang bis Ende.

**Zurzeit ist kein Auftrag offen.** Der folgende ist abgeschlossen und bleibt als Vorlage stehen.

## Erledigt am 2026-12-31: L2, `mscms` `Wcs*` (angelegt 2026-12-30)

**Ergebnis:** Lauf A liegt in `testprogramme/l2-mscms-wcs/ergebnis-windows-a.md`. Lauf B entfiel, weil Lauf A beide Zustände enthält (systemweit Profil, auf Benutzerebene keins). Eingereicht als [Bug 61158](https://bugs.winehq.org/show_bug.cgi?id=61158) (L2a) und [Bug 61159](https://bugs.winehq.org/show_bug.cgi?id=61159) (L2b). Zwei Hinweise für den nächsten Lauf: In der Shell des Agenten braucht `cmd` den Aufruf `.\l2-wcs.exe`, und der Lauf dauert rund 10 Minuten.

### Was schon feststeht

Unter unverändertem Wine 12.0-rc3 geben alle drei Funktionen bei jedem Aufruf `FALSE` mit `GetLastError` 120 (`ERROR_CALL_NOT_IMPLEMENTED`) zurück und fassen die Ausgabeparameter nicht an. Volle Messung: `testprogramme/l2-mscms-wcs/ergebnis-wine-12.0-rc3.md`. Der Lauf ist abgeschlossen und muss nicht wiederholt werden.

Bugzilla-Suche vom 2026-12-30: kein offener Eintrag. 48541 und 45861 sind geschlossen, seit es die Stubs gibt.

### Was fehlt

Das Verhalten von echtem Windows. Offen sind drei Fragen:

1. Liefert `WcsGetDefaultColorProfile` nur den Dateinamen oder den vollen Pfad? Die Fremd-Repos widersprechen sich.
2. Welcher Gerätename funktioniert (`adapter…Name`, `monitor…ID`, `monitor…Key`, NULL)?
3. Was geben die Funktionen zurück, wenn dem Bildschirm **kein** Profil zugeordnet ist? Schlägt auch Windows dann fehl, ist nur der Fehlercode von Wine falsch und nicht das Fehlschlagen selbst. Der Report darf dann nicht behaupten, Windows liefere immer ein Profil.

### Schritte

1. `git pull`, dann `CLAUDE.md` und `docs/bugreports/ablauf.md` lesen. Die Clean-Room-Regeln gelten hier besonders: nur dokumentierte API aufrufen, keine Microsoft-DLL disassemblieren, keine Debug-Symbole.
2. Prüfsumme von `testprogramme/l2-mscms-wcs/l2-wcs.exe` mit `Get-FileHash` gegen die `README.md` daneben vergleichen. Blockiert Windows die Datei, umgehe die Warnung nicht: Quelltext selbst bauen (Befehl in der `README.md`) oder Tobias fragen.
3. Lauf A, Ist-Zustand, im Ordner des Testprogramms. Über `cmd` umleiten, damit die Ausgabe UTF-8 bleibt:

   ```bash
   cmd /c "l2-wcs.exe > ergebnis-windows-a.md"
   ```

4. Festhalten: Windows-Edition und Build (steht in der Ausgabe, mit `winver` abgleichen), Anzahl der Bildschirme, und ob in der Farbverwaltung (`colorcpl`, Reiter „Geräte") ein Profil zugeordnet und „Eigene Einstellungen für das Gerät verwenden" gesetzt ist.
5. Lauf B, der jeweils andere Zustand: War in Lauf A kein Profil zugeordnet, bitte Tobias, in `colorcpl` für einen Bildschirm „Eigene Einstellungen für das Gerät verwenden" anzuhaken und „sRGB IEC61966-2.1" als Standard hinzuzufügen; danach nach `ergebnis-windows-b.md` messen. War schon eins zugeordnet, ist Lauf B freiwillig, denn er müsste eine bestehende Kalibrierung entfernen. Diese Einstellungen ändert nur Tobias selbst, und er stellt sie danach zurück.
6. Ergebnisse vor dem Commit auf private Daten prüfen (das Repo ist öffentlich): Profilnamen und Gerätepfade können Benutzername, Monitormodell oder Seriennummer enthalten. Solche Stellen durch Platzhalter ersetzen und das in der Datei vermerken.

### Auswerten und Report schreiben

1. Zutreffendes Soll aus den Messungen ableiten und die drei Fragen oben in `docs/bugreports/kandidaten.md`, Kandidat 3, beantworten.
2. Bugzilla nach den drei Funktionsnamen erneut durchsuchen.
3. **Ein Fehler pro Report**, daher zwei Entwürfe unter `docs/bugreports/entwuerfe/`:
   - `l2a-default-color-profile.md`: `WcsGetDefaultColorProfileSize` und `WcsGetDefaultColorProfile` (gehören als Paar zusammen)
   - `l2b-use-per-user-profiles.md`: `WcsGetUsePerUserProfiles`
4. Aufbau und Ton wie `entwuerfe/l4-unregister-recovery-callback.md` (eingereicht als Bug 61157). Zusätzlich je Funktion der Prototyp aus der Microsoft-Dokumentation und eine **kurze** Vergleichstabelle Windows/Wine: nur die Aufrufe, die etwas aussagen (Erfolg, zu kleiner Puffer, kein Profil), nicht alle 140 Zeilen.
5. PhotoLab nur als Angabe Dritter nennen, ohne Link auf die Fremd-Repos: Der Dialog „ICC profile is invalid" beim Start wurde von uns nicht selbst gesehen. Der Satz zur KI-Unterstützung gehört hinein, einschließlich des Hinweises, dass die KI das Testprogramm geschrieben hat.
6. Zeigt Windows dasselbe Fehlschlagen wie Wine, entfällt der betreffende Report. Dann nur den Befund eintragen.

### Einreichen

Tobias reicht selbst ein. Bewährt hat sich bei L4: Bugzilla im integrierten Browser öffnen, Tobias meldet sich an, der Agent füllt das Formular aus, Tobias prüft und klickt selbst auf „Submit Bug". Felder: Product `Wine`, Component `mscms`, Version `12.0-rc3` (die gemessene Wine-Version), Hardware x86-64, OS Linux, Distribution Ubuntu.

### Fertig, wenn

- die Windows-Ergebnisse bereinigt im Repo liegen,
- die Bug-Nummern in `kandidaten.md` und in den Entwürfen stehen (oder begründet ist, warum ein Report entfällt),
- `CLAUDE.md`, Abschnitt „Stand", aktualisiert und dieser Auftrag hier als erledigt markiert ist,
- alles auf `main` committet und gepusht ist.
