/*
 * L5: Prüft Concurrency::details::_Concurrent_queue_iterator_base_v4 in concrt140.dll.
 * Diese Funktionen stecken hinter concurrent_queue<T>::unsafe_begin() und den Iteratoren.
 *
 * Aufruf: l5-iterator.exe [ctor|dtor|advance|assign]   (Vorgabe: ctor)
 * Je Lauf nur eine Funktion, weil Wine das Programm beim Aufruf eines Stubs beendet.
 * dtor, advance und assign bekommen einen genullten Iterator und sind nur fuer Wine gedacht;
 * unter Windows lehnt das Programm sie ab. Nur 64 Bit.
 *
 * KI-geschrieben (Claude). Grundlage: exportierte Namen aus Wines concrt140.spec.
 */
#include <windows.h>
#include <stdio.h>
#include <string.h>

#define Q "_Concurrent_queue_base_v4@details@Concurrency@@"
#define I "_Concurrent_queue_iterator_base_v4@details@Concurrency@@"

typedef void *(*ctor_size_fn)(void *, size_t);
typedef unsigned char (*empty_fn)(const void *);
typedef size_t (*size_fn)(const void *);
typedef void *(*ctor_ref_fn)(void *, const void *);
typedef void (*void_fn)(void *);
typedef void (*assign_fn)(void *, const void *);

static void *get(HMODULE mod, const char *name)
{
    void *p = (void *)GetProcAddress(mod, name);
    printf("%s: %s\n", name, p ? "Adresse vorhanden" : "FEHLT");
    return p;
}

int main(int argc, char **argv)
{
    /* Reichlich bemessen, die genaue Groesse ist fuer den Test unwichtig. */
    static unsigned char __attribute__((aligned(16))) queue[1024], iter[1024], iter2[1024];
    const char *mode = argc > 1 ? argv[1] : "ctor";
    BOOL wine = GetProcAddress(GetModuleHandleA("ntdll.dll"), "wine_get_version") != NULL;
    HMODULE mod = LoadLibraryA("concrt140.dll");
    ctor_size_fn q_ctor;
    empty_fn q_empty;
    size_fn q_size;
    void *ctor, *dtor, *advance, *assign;

    setvbuf(stdout, NULL, _IONBF, 0);
    if (!mod) { printf("concrt140.dll nicht ladbar: %lu\n", GetLastError()); return 2; }

    q_ctor = (ctor_size_fn)get(mod, "??0" Q "IEAA@_K@Z");
    q_empty = (empty_fn)get(mod, "?_Internal_empty@" Q "IEBA_NXZ");
    q_size = (size_fn)get(mod, "?_Internal_size@" Q "IEBA_KXZ");
    ctor = get(mod, "??0" I "IEAA@AEBV_Concurrent_queue_base_v4@12@@Z");
    dtor = get(mod, "??1" I "IEAA@XZ");
    advance = get(mod, "?_Advance@" I "IEAAXXZ");
    assign = get(mod, "?_Assign@" I "IEAAXAEBV123@@Z");
    if (!q_ctor || !q_empty || !q_size || !ctor || !dtor || !advance || !assign) return 2;

    /* Gegenprobe: Die Queue selbst funktioniert. */
    q_ctor(queue, sizeof(int));
    printf("Queue angelegt: empty=%d size=%lu\n", q_empty(queue), (unsigned long)q_size(queue));

    if (strcmp(mode, "ctor") && !wine) { printf("Modus %s nur unter Wine\n", mode); return 2; }
    printf("Rufe Iterator-%s auf ...\n", mode);
    if (!strcmp(mode, "ctor")) ((ctor_ref_fn)ctor)(iter, queue);
    else if (!strcmp(mode, "dtor")) ((void_fn)dtor)(iter);
    else if (!strcmp(mode, "advance")) ((void_fn)advance)(iter);
    else if (!strcmp(mode, "assign")) ((assign_fn)assign)(iter, iter2);
    else { printf("unbekannter Modus\n"); return 2; }
    printf("zurueckgekehrt\n");
    return 0;
}
