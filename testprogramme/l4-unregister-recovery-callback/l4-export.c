/*
 * L4: Prüft, ob kernel32.dll UnregisterApplicationRecoveryCallback exportiert,
 * und ruft die Funktion auf, falls sie vorhanden ist.
 *
 * KI-geschrieben (Claude). Grundlage ist nur die öffentliche Microsoft-Dokumentation:
 *   HRESULT RegisterApplicationRecoveryCallback(APPLICATION_RECOVERY_CALLBACK, PVOID, DWORD, DWORD);
 *   HRESULT UnregisterApplicationRecoveryCallback(void);
 *   HRESULT UnregisterApplicationRestart(void);
 */
#include <windows.h>
#include <stdio.h>

typedef DWORD (WINAPI *recovery_cb)(PVOID);
typedef HRESULT (WINAPI *register_fn)(recovery_cb, PVOID, DWORD, DWORD);
typedef HRESULT (WINAPI *unregister_fn)(void);

static DWORD WINAPI dummy_callback(PVOID param)
{
    (void)param;
    return 0;
}

static FARPROC lookup(HMODULE mod, const char *dll, const char *name)
{
    FARPROC proc;
    DWORD err;

    SetLastError(0xdeadbeef);
    proc = GetProcAddress(mod, name);
    err = GetLastError();
    if (proc) printf("%s!%s: vorhanden\n", dll, name);
    else printf("%s!%s: FEHLT (GetLastError=%lu)\n", dll, name, (unsigned long)err);
    return proc;
}

int main(void)
{
    HMODULE kernel32 = GetModuleHandleA("kernel32.dll");
    register_fn reg;
    unregister_fn unreg;

    reg = (register_fn)lookup(kernel32, "kernel32", "RegisterApplicationRecoveryCallback");
    unreg = (unregister_fn)lookup(kernel32, "kernel32", "UnregisterApplicationRecoveryCallback");
    lookup(kernel32, "kernel32", "UnregisterApplicationRestart");

    if (!unreg)
    {
        printf("Ergebnis: Export fehlt, kein Aufruf moeglich.\n");
        return 1;
    }

    printf("Unregister ohne vorheriges Register:   hr=0x%08lx\n", (unsigned long)unreg());
    if (reg)
    {
        printf("Register(callback, NULL, 5000, 0):     hr=0x%08lx\n",
               (unsigned long)reg(dummy_callback, NULL, 5000, 0));
        printf("Unregister nach Register:              hr=0x%08lx\n", (unsigned long)unreg());
        printf("Unregister ein zweites Mal:            hr=0x%08lx\n", (unsigned long)unreg());
    }
    return 0;
}
