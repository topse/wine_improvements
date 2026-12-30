# Report L2b: `WcsGetUsePerUserProfiles`

Status: am 2026-12-31 von Tobias eingereicht als [Bug 61159](https://bugs.winehq.org/show_bug.cgi?id=61159), Text unverändert übernommen. Messungen: `testprogramme/l2-mscms-wcs/`; Stand in `docs/bugreports/kandidaten.md`, Kandidat 3.

Felder in Bugzilla: Product `Wine`, Component `mscms`, Version `12.0-rc3`, Hardware x86-64, OS Linux, Distribution Ubuntu. Bug 61158 (L2a) unter „See Also" eintragen.

## Titel

```text
mscms: WcsGetUsePerUserProfiles is a stub that always fails
```

## Text

```text
WcsGetUsePerUserProfiles() always returns FALSE with ERROR_CALL_NOT_IMPLEMENTED. On Windows it succeeds for every non-NULL device name I tried and reports FALSE in the output parameter unless the user enabled per-user profiles for that device.

Wine: 12.0-rc3 (winehq-devel package), Ubuntu 26.10, clean 64-bit prefix, no overrides, no native DLLs
Windows: Windows 11 Pro 26H2, build 26300.10251

BOOL WcsGetUsePerUserProfiles(LPCWSTR pDeviceName, DWORD dwDeviceClass, PBOOL pUsePerUserProfiles);

Results are the return value, then GetLastError() on failure or the output on success. On failure the output parameter is unchanged on both systems. The device class is CLASS_MONITOR in all calls. "monitor" is the DeviceID or the DeviceKey from EnumDisplayDevicesW(), same result for both.

Device name                            | Windows        | Wine
---------------------------------------+----------------+-----------
monitor, per-user profiles enabled     | TRUE, output 1 | FALSE, 120
monitor, per-user profiles not enabled | TRUE, output 0 | FALSE, 120
\\.\DISPLAY1                           | TRUE, output 0 | FALSE, 120
name of a device that does not exist   | TRUE, output 0 | FALSE, 120
NULL                                   | FALSE, 87      | FALSE, 120

Steps to reproduce:
1. Run a 64-bit program that makes the calls above.

I found this with a small test program, not with an application.

This report was drafted with the help of an AI assistant, which also wrote the test program. The tests were run on my own machines.
```
