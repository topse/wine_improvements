# Report L4: `UnregisterApplicationRecoveryCallback`

Status: am 2026-12-30 von Tobias eingereicht als [Bug 61157](https://bugs.winehq.org/show_bug.cgi?id=61157), Text unverändert übernommen. Belegläufe und Status stehen in `docs/bugreports/kandidaten.md`, Kandidat 1.

Felder in Bugzilla: Product `Wine`, Component `kernel32`, Version `12.0-rc3`. Bug 60082 unter „See Also" eintragen.

## Titel

```text
kernel32: UnregisterApplicationRecoveryCallback is not implemented
```

## Text

```text
Programs that call UnregisterApplicationRecoveryCallback() abort, because kernel32.dll does not export it. RegisterApplicationRecoveryCallback() and UnregisterApplicationRestart() are both present.

Wine: 12.0-rc3 (winehq-devel package), Ubuntu 26.10, clean 64-bit prefix, no overrides, no native DLLs

Steps to reproduce:
1. Run a 64-bit program that imports UnregisterApplicationRecoveryCallback from kernel32.dll and calls it.

Result:
wine: Unimplemented function KERNEL32.dll.UnregisterApplicationRecoveryCallback called at address 00006F89C539758A (thread 00f0), starting debugger...

GetProcAddress() for the same name returns NULL with GetLastError() = 127 (ERROR_PROC_NOT_FOUND).

Expected: the function is exported and returns S_OK, as documented by Microsoft:
HRESULT UnregisterApplicationRecoveryCallback(void);

Affected applications: bug 60082 mentions this export for Adobe Elements 2023. A third-party compatibility project also reports a crash on exit in DxO PhotoLab for the same reason. I have not tested either application myself; I only used a small test program.

This report was drafted with the help of an AI assistant, which also wrote the test program. The test was run on my own machine.
```
