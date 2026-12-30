/*
 * L2: Misst WcsGetDefaultColorProfileSize, WcsGetDefaultColorProfile und
 * WcsGetUsePerUserProfiles aus mscms.dll. Läuft unverändert unter Wine und Windows
 * und gibt Markdown-Tabellen aus. Das Programm liest nur; es ändert keine Einstellung.
 *
 * KI-geschrieben (Claude). Grundlage ist nur die öffentliche Microsoft-Dokumentation.
 */
#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <icm.h>
#include <stdio.h>
#include <string.h>

#define MARK 0xdeadbeef
#define MAX_DEV 16

typedef BOOL (WINAPI *size_fn)(WCS_PROFILE_MANAGEMENT_SCOPE, PCWSTR, COLORPROFILETYPE,
                               COLORPROFILESUBTYPE, DWORD, PDWORD);
typedef BOOL (WINAPI *get_fn)(WCS_PROFILE_MANAGEMENT_SCOPE, PCWSTR, COLORPROFILETYPE,
                              COLORPROFILESUBTYPE, DWORD, DWORD, LPWSTR);
typedef BOOL (WINAPI *peruser_fn)(LPCWSTR, DWORD, PBOOL);

static size_fn pSize;
static get_fn pGet;
static peruser_fn pPerUser;

struct device { char label[32]; WCHAR name[256]; BOOL null; };
static struct device devs[MAX_DEV];
static int ndevs;

static const struct { COLORPROFILETYPE type; COLORPROFILESUBTYPE sub; DWORD id; const char *label; } kinds[] =
{
    { CPT_ICC,  CPST_NONE,              0,        "CPT_ICC, CPST_NONE, 0" },
    { CPT_ICC,  CPST_PERCEPTUAL,        0,        "CPT_ICC, CPST_PERCEPTUAL, 0" },
    { CPT_ICC,  CPST_RGB_WORKING_SPACE, 0,        "CPT_ICC, CPST_RGB_WORKING_SPACE, 0" },
    { CPT_ICC,  CPST_RGB_WORKING_SPACE, LCS_sRGB, "CPT_ICC, CPST_RGB_WORKING_SPACE, LCS_sRGB" },
    { CPT_DMP,  CPST_NONE,              0,        "CPT_DMP, CPST_NONE, 0" },
    { CPT_CAMP, CPST_NONE,              0,        "CPT_CAMP, CPST_NONE, 0" },
    { CPT_GMMP, CPST_NONE,              0,        "CPT_GMMP, CPST_NONE, 0" },
};

static const char *utf8(const WCHAR *s)
{
    static char buf[4][1024];
    static int i;
    char *p = buf[i++ % 4];
    if (!WideCharToMultiByte(CP_UTF8, 0, s, -1, p, 1024, NULL, NULL)) strcpy(p, "<nicht darstellbar>");
    return p;
}

static void add_device(const char *label, const WCHAR *name)
{
    if (ndevs == MAX_DEV || (name && !*name)) return;
    snprintf(devs[ndevs].label, sizeof(devs[ndevs].label), "%s", label);
    devs[ndevs].null = !name;
    if (name) lstrcpynW(devs[ndevs].name, name, 256);
    ndevs++;
}

static void collect_devices(void)
{
    DISPLAY_DEVICEW ad, mon;
    DWORD i, j;
    char label[32];

    add_device("NULL", NULL);
    add_device("unbekannt", L"L2 no such device");
    for (i = 0; ; i++)
    {
        ad.cb = sizeof(ad);
        if (!EnumDisplayDevicesW(NULL, i, &ad, 0)) break;
        if (!(ad.StateFlags & DISPLAY_DEVICE_ATTACHED_TO_DESKTOP)) continue;
        snprintf(label, sizeof(label), "adapter%lu.Name", (unsigned long)i);
        add_device(label, ad.DeviceName);
        for (j = 0; ; j++)
        {
            mon.cb = sizeof(mon);
            if (!EnumDisplayDevicesW(ad.DeviceName, j, &mon, 0)) break;
            snprintf(label, sizeof(label), "monitor%lu.%lu.ID", (unsigned long)i, (unsigned long)j);
            add_device(label, mon.DeviceID);
            snprintf(label, sizeof(label), "monitor%lu.%lu.Key", (unsigned long)i, (unsigned long)j);
            add_device(label, mon.DeviceKey);
        }
    }
}

static void print_system(void)
{
    typedef LONG (WINAPI *ver_fn)(OSVERSIONINFOW *);
    typedef const char *(CDECL *wine_fn)(void);
    HMODULE ntdll = GetModuleHandleA("ntdll.dll");
    ver_fn get_ver = (ver_fn)(void *)GetProcAddress(ntdll, "RtlGetVersion");
    wine_fn wine = (wine_fn)(void *)GetProcAddress(ntdll, "wine_get_version");
    OSVERSIONINFOW vi;
    DWORD ubr = 0, cb = sizeof(ubr);

    memset(&vi, 0, sizeof(vi));
    vi.dwOSVersionInfoSize = sizeof(vi);
    if (get_ver) get_ver(&vi);
    RegGetValueA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion", "UBR",
                 RRF_RT_REG_DWORD, NULL, &ubr, &cb);
    if (wine) printf("- System: Wine %s (meldet sich als Windows %lu.%lu.%lu)\n", wine(),
                     vi.dwMajorVersion, vi.dwMinorVersion, vi.dwBuildNumber);
    else printf("- System: Windows %lu.%lu.%lu.%lu\n", vi.dwMajorVersion, vi.dwMinorVersion,
                vi.dwBuildNumber, ubr);
}

static void print_references(void)
{
    WCHAR buf[MAX_PATH];
    DWORD size = sizeof(buf);

    if (GetColorDirectoryW(NULL, buf, &size)) printf("- Farbverzeichnis: `%s`\n", utf8(buf));
    size = sizeof(buf);
    if (GetStandardColorSpaceProfileW(NULL, LCS_sRGB, buf, &size))
        printf("- GetStandardColorSpaceProfileW(LCS_sRGB): `%s`\n", utf8(buf));
    else printf("- GetStandardColorSpaceProfileW(LCS_sRGB): FALSE, GetLastError %lu\n", GetLastError());
}

/* 0xdeadbeef heisst: Wert wurde nicht veraendert. */
static void print_err(DWORD err)
{
    if (err == MARK) printf("unveraendert");
    else printf("%lu", err);
}

static void test_get(int scope, const struct device *d, int k, DWORD cb, const char *label)
{
    WCHAR buf[1024];
    BOOL ret;
    DWORD err;

    memset(buf, 0xcc, sizeof(buf));
    SetLastError(MARK);
    ret = pGet(scope, d->null ? NULL : d->name, kinds[k].type, kinds[k].sub, kinds[k].id, cb, buf);
    err = GetLastError();
    printf("| %d | %s | %s | %s (%lu) | %d | ", scope, d->label, kinds[k].label, label, cb, ret);
    print_err(err);
    buf[1023] = 0;
    if (buf[0] == 0xcccc) printf(" | unveraendert | |\n");
    else if (ret) printf(" | `%s` | %lu |\n", utf8(buf), (DWORD)((lstrlenW(buf) + 1) * sizeof(WCHAR)));
    else printf(" | beschrieben, erstes Zeichen 0x%04x | |\n", buf[0]);
}

int main(void)
{
    HMODULE mscms = LoadLibraryA("mscms.dll");
    int s, d, k;

    setvbuf(stdout, NULL, _IONBF, 0); /* bei einem Absturz bleibt die Ausgabe bis dahin erhalten */
    if (!mscms) { printf("mscms.dll nicht ladbar\n"); return 1; }
    pSize = (size_fn)(void *)GetProcAddress(mscms, "WcsGetDefaultColorProfileSize");
    pGet = (get_fn)(void *)GetProcAddress(mscms, "WcsGetDefaultColorProfile");
    pPerUser = (peruser_fn)(void *)GetProcAddress(mscms, "WcsGetUsePerUserProfiles");
    if (!pSize || !pGet || !pPerUser) { printf("Export fehlt\n"); return 1; }

    collect_devices();
    printf("# L2-Messung\n\n");
    print_system();
    print_references();
    printf("- Scope 0 = SYSTEM_WIDE, 1 = CURRENT_USER\n");
    printf("- Vor jedem Aufruf: SetLastError(0xdeadbeef), Ausgabepuffer vorbelegt; \"unveraendert\" = Vorbelegung noch da\n");
    printf("\nGeraete:\n\n");
    for (d = 0; d < ndevs; d++)
        printf("- %s: `%s`\n", devs[d].label, devs[d].null ? "NULL" : utf8(devs[d].name));

    printf("\n## WcsGetUsePerUserProfiles(device, CLASS_MONITOR, &use)\n\n");
    printf("| Geraet | Rueckgabe | GetLastError | use |\n|---|---|---|---|\n");
    for (d = 0; d < ndevs; d++)
    {
        BOOL use = MARK, ret;
        DWORD err;
        SetLastError(MARK);
        ret = pPerUser(devs[d].null ? NULL : devs[d].name, CLASS_MONITOR, &use);
        err = GetLastError();
        printf("| %s | %d | ", devs[d].label, ret);
        print_err(err);
        if ((DWORD)use == MARK) printf(" | unveraendert |\n");
        else printf(" | %d |\n", use);
    }

    printf("\n## WcsGetDefaultColorProfileSize\n\n");
    printf("| Scope | Geraet | Typ, Subtyp, ID | Rueckgabe | GetLastError | Groesse |\n|---|---|---|---|---|---|\n");
    for (s = 0; s < 2; s++) for (d = 0; d < ndevs; d++) for (k = 0; k < (int)ARRAYSIZE(kinds); k++)
    {
        DWORD size = MARK, err;
        BOOL ret;
        SetLastError(MARK);
        ret = pSize(s, devs[d].null ? NULL : devs[d].name, kinds[k].type, kinds[k].sub, kinds[k].id, &size);
        err = GetLastError();
        printf("| %d | %s | %s | %d | ", s, devs[d].label, kinds[k].label, ret);
        print_err(err);
        if (size == MARK) printf(" | unveraendert |\n");
        else printf(" | %lu |\n", size);
    }

    printf("\n## WcsGetDefaultColorProfile\n\n");
    printf("Puffer: \"gross\" = 2048 Byte. \"exakt\" und \"zu klein\" (exakt minus 2 Byte) nur, wenn der grosse Puffer Erfolg hatte.\n");
    printf("Letzte Spalte: Laenge des Namens in Byte mit Terminator, zum Vergleich mit der gemeldeten Groesse.\n\n");
    printf("| Scope | Geraet | Typ, Subtyp, ID | Puffer (Byte) | Rueckgabe | GetLastError | Name | Byte |\n|---|---|---|---|---|---|---|---|\n");
    for (s = 0; s < 2; s++) for (d = 0; d < ndevs; d++) for (k = 0; k < (int)ARRAYSIZE(kinds); k++)
    {
        const WCHAR *name = devs[d].null ? NULL : devs[d].name;
        WCHAR buf[1024];

        test_get(s, &devs[d], k, sizeof(buf), "gross");
        if (pGet(s, name, kinds[k].type, kinds[k].sub, kinds[k].id, sizeof(buf), buf))
        {
            DWORD exact = (lstrlenW(buf) + 1) * sizeof(WCHAR);
            test_get(s, &devs[d], k, exact, "exakt");
            test_get(s, &devs[d], k, exact - sizeof(WCHAR), "zu klein");
        }
    }
    return 0;
}
