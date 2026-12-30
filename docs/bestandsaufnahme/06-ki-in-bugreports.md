# KI-gestützte Bugreports bei WineHQ: Was die Praxis zeigt

Stand: 2026-12-30. Frage: Ist geklärt, ob KI-gestützte Bugreports und KI-geschriebene Reproduktionsbeispiele
bei WineHQ akzeptiert werden?

Quellen: WineHQ-Bugzilla-REST (Suche `ALL comment:"LLM"`, 97 Einträge, alle Kommentare mit „LLM" oder „AI"
gelesen, soweit sie nicht vom Melder selbst stammen), der wine-devel-Thread vom 2026-04-09 und GitLab-MR 12315.
Zitate sind wörtlich und auf die relevante Stelle gekürzt; Fundstelle ist jeweils
`https://bugs.winehq.org/show_bug.cgi?id=<Nr>#c<Kommentar>`.

## Kurzantwort

- **Eine offizielle Antwort zu KI-geschriebenen Reproduktionsbeispielen gibt es nicht.** Weder im Wiki noch
  auf wine-devel noch in Bugzilla wurde die Frage ausdrücklich gestellt und von einem Maintainer beantwortet.
- **KI-gestützte Bugreports sind erlaubt und gängige Praxis.** Die Regel gilt nur für Code, der in Wine landet.
- **Sie werden unterschiedlich aufgenommen.** Der Projektleiter verteidigt sie als nützlich; einzelne
  Kernentwickler lehnen sie ab und reagieren gereizt auf lange, KI-formulierte Analysen.
- **Belegte, knappe Reports führen zu Fixes.** Wine-Entwickler schreiben den Fix dann selbst neu.

## 1. Die Regel gilt nur für Code im Wine-Quellbaum

Zeb (Elizabeth) Figura, Wine-Kernentwicklerin, Bug 60241 Kommentar 33 (2026-09-03):

> „the LLM policy only covers actual code that goes into Wine and it's based only on copyright and licensing law."

Austin English, Bug 60978 Kommentar 3 (2026-12-10), zu einem KI-Patch als Anhang an einem Bugreport:

> „They won't be accepted for merge, but also patches aren't picked up for merge from bugzilla, so it's a moot point.."

Der wine-devel-Thread (Kyle Cascade, 2026-04-09) fragt nur nach KI-generierten *Patches*; die Antwort war die
Wiki-Änderung. Zu Bugreports oder Testprogrammen steht dort nichts.
(https://list.winehq.org/hyperkitty/list/wine-devel@list.winehq.org/thread/J4QOBLDNWU6XRIZ6BJ46VZ2WAZIBLO6O/)

## 2. Der Projektleiter hält KI-gestützte Reports für nützlich

Bug 60241 („Claude Core review report", ein Sammelreport mit rund 1900 möglichen Fehlern aus einer KI-Codeanalyse)
wurde von Triagern angegriffen. Alexandre Julliard dazu:

> „If someone did the work already, it's useful to have the report. […] Please stop being a jerk to people who are trying to help." (Kommentar 12, 2026-08-28)

> „Actually they did point out 3 issues that are very much real bugs. There are many more real bugs in that report. Even if you are not a fan of AI, you have to admit that it is useful data." (Kommentar 14)

> „I have no love for AI, but I'm still able to recognize that this report is useful." (Kommentar 29)

> „Thank you for doing that work, it's definitely useful, and very much appreciated. As you noted, it has resulted in a significant number of bug fixes already." (Kommentar 37, 2026-09-12)

## 3. Einzelne Kernentwickler lehnen KI-Inhalte ab

Zeb Figura, Bug 60241 Kommentar 33:

> „Personally, I'd prefer to extend the policy to forbid any LLM content anywhere […] The worst human-written bug, containing nothing other than ‚it doesn't work', is better than an AI bug"

Zeb Figura, Bug 60316 Kommentar 5 (2026-09-10):

> „Please don't use AI to file bug reports; it usually gets things wrong and makes the report way too verbose and hard to read. This one is valid but really didn't need to be more than a single sentence."

Zeb Figura, Bug 60820 Kommentar 1 (2026-11-19):

> „Unfortunately the LLM analysis is not helpful; better to just report the bug symptoms and reproduction instructions."

Nikolay Sivov, Bug 59837 Kommentar 4 (2026-06-07), fasst die Regel weiter als der Wiki-Wortlaut:

> „LLM-assisted contributions are not going to be accepted."

Ken Sharp (Triager), Bug 59609 Kommentar 6:

> „You need to provide console logs, and a download URL. Just because you're using AI does not mean it's correct."

## 4. Was mit solchen Reports tatsächlich passiert

- **Zahlen:** Von den 97 Einträgen, in denen „LLM" vorkommt, sind 12 als FIXED geschlossen, 3 als INVALID,
  4 als Duplikat; 74 stehen auf UNCONFIRMED. (Die Suche erfasst jede Erwähnung, nicht nur KI-gestützte Reports;
  die Quote ist deshalb nur ein grober Anhalt.)
- **Entwickler schreibt den Fix selbst neu:** Henri Verbeet, Bug 60544 Kommentar 1 (2026-10-28): „Unfortunately
  Wine can't accept LLM generated/assisted patches, and that includes vkd3d. Fortunately the functionality in
  question isn't too complicated, so I'll just implement this independently."
- **Fallbeispiel Bug 60397** (ntdll, `RtlWaitOnAddress`): Der KI-gestützte Report wurde zunächst abgewiesen
  („The LLM has, as usual, misdiagnosed.", Figura, Kommentar 1). Der Melder lieferte daraufhin Messungen
  desselben Testprogramms unter Windows 11 und unter Wine nach (Kommentar 2) und teilte den Report in
  Einzelfehler auf. Für den ersten Teilfehler wurde ein Fix von Paul Gofman gemergt (MR 12315, 2026-10-14);
  die drei Nachfolge-Bugs 60417, 60523 und 60524 stehen auf UNCONFIRMED.
- **Gegenmeinung im selben Projekt:** Henri Verbeet widerspricht in Bug 60820 Kommentar 2 der Abweisung einer
  KI-Analyse („I don't think it's necessarily wrong though").

## 5. KI-geschriebene Reproduktionsbeispiele

Nicht offiziell geklärt. Zwei Beobachtungen:

- Ein Melder hält sein KI-generiertes Minimalbeispiel von sich aus zurück (Bug 60171 Kommentar 18, 2026-10-10):
  „the minimal code to reproduce this without Loxone was also LLM generated so I'm not allowed to share it here."
  Das ist die Auslegung des Melders; ein Maintainer hat es weder verlangt noch korrigiert.
- Bug 60082 (Adobe Elements) verlinkt ein externes Repository mit C-Quelltext und fertigen Testprogrammen.
  Der Eintrag hat einen einzigen Kommentar und steht auf UNCONFIRMED; eine Reaktion gibt es nicht.

Für Conformance-Tests, die in den Wine-Quellbaum sollen, gilt die Regel ohnehin: Sie sind Code, der in Wine landet.

## Folgerungen für dieses Projekt

1. Bugreports sind der zulässige Weg, auch wenn die Analyse KI-gestützt entstanden ist.
2. Knapp schreiben: Symptom, betroffene Anwendung, Schritte, eigenes Konsolenlog, Wine-Version. Keine langen
   Ursachenanalysen; die werden als „verbose" und „probably subtly wrong" gelesen.
3. Ein Fehler pro Report, mit unverändertem Wine reproduziert (keine fremden DLLs, keine Overrides).
4. Messungen des echten Windows-Verhaltens überzeugen (Fallbeispiel 60397).
5. KI-geschriebenen Code weder anhängen noch verlinken. Stattdessen die Schritte in Worten beschreiben.
6. Wer die Frage zu Reproduktionsbeispielen verbindlich klären will, muss sie auf wine-devel stellen;
   bisher hat das niemand getan.

## Nicht geprüft

- forum.winehq.org und die AppDB (für automatische Abrufe gesperrt).
- Die Volltextsuche des wine-devel-Archivs lieferte keine auswertbaren Ergebnisse; gelesen wurde nur der oben
  genannte Thread.
- Kommentare der 97 Einträge, in denen weder „LLM" noch „AI" vorkommt.
