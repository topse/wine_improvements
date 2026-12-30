# Report L2a: `WcsGetDefaultColorProfileSize` und `WcsGetDefaultColorProfile`

Status: am 2026-12-31 von Tobias eingereicht als [Bug 61158](https://bugs.winehq.org/show_bug.cgi?id=61158), Text unverändert übernommen. Messungen: `testprogramme/l2-mscms-wcs/`; Stand in `docs/bugreports/kandidaten.md`, Kandidat 3.

Felder in Bugzilla: Product `Wine`, Component `mscms`, Version `12.0-rc3`, Hardware x86-64, OS Linux, Distribution Ubuntu. Bug 58617 unter „See Also" eintragen.

## Titel

```text
mscms: WcsGetDefaultColorProfile and WcsGetDefaultColorProfileSize are stubs that always fail
```

## Text

```text
WcsGetDefaultColorProfileSize() and WcsGetDefaultColorProfile() always return FALSE with ERROR_CALL_NOT_IMPLEMENTED. On Windows they return the default profile name, or ERROR_FILE_NOT_FOUND if no profile is associated.

Wine: 12.0-rc3 (winehq-devel package), Ubuntu 26.10, clean 64-bit prefix, no overrides, no native DLLs
Windows: Windows 11 Pro 26H2, build 26300.10251

BOOL WcsGetDefaultColorProfileSize(
    WCS_PROFILE_MANAGEMENT_SCOPE scope, PCWSTR pDeviceName,
    COLORPROFILETYPE cptColorProfileType,
    COLORPROFILESUBTYPE cpstColorProfileSubType,
    DWORD dwProfileID, PDWORD pcbProfileName);
BOOL WcsGetDefaultColorProfile(
    WCS_PROFILE_MANAGEMENT_SCOPE scope, PCWSTR pDeviceName,
    COLORPROFILETYPE cptColorProfileType,
    COLORPROFILESUBTYPE cpstColorProfileSubType,
    DWORD dwProfileID, DWORD cbProfileName, LPWSTR pProfileName);

Results are the return value, then GetLastError() on failure or the output on success. On failure the output parameter is unchanged on both systems. The last error was set to 0xdeadbeef before each call.

Func:    Size = WcsGetDefaultColorProfileSize()
         Get  = WcsGetDefaultColorProfile()
Scope:   SYS  = WCS_PROFILE_MANAGEMENT_SCOPE_SYSTEM_WIDE
         USER = WCS_PROFILE_MANAGEMENT_SCOPE_CURRENT_USER
Device:  monitor = DeviceID or DeviceKey from EnumDisplayDevicesW(), same
         result for both. It has a system-wide profile, but no per-user one.
Type:    NONE = CPST_NONE, ID 0
         sRGB = CPST_RGB_WORKING_SPACE, ID LCS_sRGB
Buffer:  size in bytes, only used by Get
The color profile type is always CPT_ICC.

Func | Scope | Device       | Type | Buffer | Windows             | Wine
-----+-------+--------------+------+--------+---------------------+-----------
Size | SYS   | monitor      | NONE | -      | TRUE, size 24       | FALSE, 120
Get  | SYS   | monitor      | NONE | 24     | TRUE, "Monitor.icm" | FALSE, 120
Get  | SYS   | monitor      | NONE | 22     | FALSE, 122          | FALSE, 120
both | USER  | monitor      | NONE | 2048   | FALSE, 2            | FALSE, 120
both | SYS   | \\.\DISPLAY1 | NONE | 2048   | FALSE, 2            | FALSE, 120
both | SYS   | NULL         | NONE | 2048   | FALSE, 87           | FALSE, 120
Get  | SYS   | NULL         | sRGB | 2048   | TRUE, full path (*) | FALSE, 120

(*) C:\WINDOWS\system32\spool\drivers\color\sRGB Color Space Profile.icm
    For a monitor, only the file name is returned.

The monitor profile name is replaced by a placeholder of the same length.

Steps to reproduce:
1. Run a 64-bit program that makes the calls above.

Affected applications: the log in bug 58617 shows ON1 Photo 2025 calling WcsGetDefaultColorProfile() with a monitor DeviceKey. A third-party compatibility project reports an "ICC profile is invalid" dialog at startup of DxO PhotoLab for this reason. I have not tested either application myself; I only used a small test program.

This report was drafted with the help of an AI assistant, which also wrote the test program. The tests were run on my own machines.
```
