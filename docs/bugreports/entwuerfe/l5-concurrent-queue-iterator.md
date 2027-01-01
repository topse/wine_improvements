# Report L5: `_Concurrent_queue_iterator_base_v4`

Status: am 2027-01-01 von Tobias eingereicht als [Bug 61172](https://bugs.winehq.org/show_bug.cgi?id=61172), mit Terminalausgabe als Anhang. Messung: `testprogramme/l5-concrt-queue-iterator/`; Stand in `docs/bugreports/kandidaten.md`, Kandidat 4.

Felder in Bugzilla: Product `Wine`, Component `msvcp` (wie die früheren Reports zur selben Queue-Klasse, z. B. 43538), Version `12.0-rc3`, Hardware x86-64, OS Linux, Distribution Ubuntu.

Anhang: vollständige Terminalausgabe des Konstruktor-Laufs (`~/wine-repro-logs/2027-01-01-l5-02/ctor.log`), Beschreibung `Terminal output (Wine 12.0-rc3)`, Typ `text/plain`.

## Titel

```text
concrt140: _Concurrent_queue_iterator_base_v4 functions are not implemented
```

## Text

```text
All four functions of the iterator base class of concurrency::concurrent_queue are unimplemented in concrt140.dll: constructor, destructor, _Advance and _Assign. A program that calls one of them is aborted. Creating a queue and calling _Internal_empty() and _Internal_size() on it works.

Wine: 12.0-rc3 (winehq-devel package), Ubuntu 26.10, clean 64-bit prefix, no overrides, no native DLLs

Steps to reproduce:
1. In a 64-bit program, create an empty queue with the _Concurrent_queue_base_v4 constructor from concrt140.dll.
2. Call the _Concurrent_queue_iterator_base_v4 constructor with that queue.

Result:
Wine aborts the program in step 2 and reports the constructor as an unimplemented function. The terminal output is attached.

The other three functions fail the same way. Programs that iterate over a concurrent_queue with unsafe_begin() / unsafe_end() are probably affected, but I have not tested one.

Affected application: a third-party compatibility project reports that images in DxO PhotoLab stay at "Loading, please wait..." with the builtin concrt140. I have not tested PhotoLab myself; I only used a small test program that calls the exported functions directly.

This report was drafted with the help of an AI assistant, which also wrote the test program. The test was run on my own machine.
```
