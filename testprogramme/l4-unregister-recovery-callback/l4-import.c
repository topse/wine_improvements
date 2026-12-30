/*
 * L4: Ruft UnregisterApplicationRecoveryCallback über die Importtabelle auf,
 * so wie es ein gewöhnliches Windows-Programm tut. Zeigt die Meldung, die Wine
 * ausgibt, wenn ein Programm die Funktion wirklich benutzt.
 *
 * KI-geschrieben (Claude). Grundlage ist nur die öffentliche Microsoft-Dokumentation.
 */
#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <stdio.h>

int main(void)
{
    HRESULT hr;

    printf("Rufe UnregisterApplicationRecoveryCallback auf ...\n");
    fflush(stdout);
    hr = UnregisterApplicationRecoveryCallback();
    printf("hr=0x%08lx\n", (unsigned long)hr);
    return 0;
}
