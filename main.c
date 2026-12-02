#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <windows.h>
#define LIB_ARRAY  "array.dll"
#define LIB_MATRIX "matrix.dll"

/* загрузить библиотеку, найти в ней run() и вызвать */
void load_run(const char *name)
{
    void (*fun)(void);
    HINSTANCE lib = LoadLibrary(name);
    if (!lib) { printf("cannot open library '%s'\n", name); return; }
    fun = (void (*)(void))GetProcAddress(lib, "run");
    if (fun) fun(); else printf("cannot load function run\n");
    FreeLibrary(lib);
}

int main(void)
{
    int choice = 0;
    srand((unsigned)time(NULL));
    while (choice != 3) {
        printf("\n1 - массив\n2 - матрица\n3 - выход\n> ");
        if (scanf("%d", &choice) != 1) break;
        if (choice == 1)      load_run(LIB_ARRAY);
        else if (choice == 2) load_run(LIB_MATRIX);
    }
    return 0;
}
