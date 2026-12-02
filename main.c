#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
  #define LIB_ARRAY  "array.dll"
  #define LIB_MATRIX "matrix.dll"
#else
  #include <dlfcn.h>
  #ifdef __APPLE__
    #define LIB_ARRAY  "./libarray.dylib"
    #define LIB_MATRIX "./libmatrix.dylib"
  #else
    #define LIB_ARRAY  "./libarray.so"
    #define LIB_MATRIX "./libmatrix.so"
  #endif
#endif

/* загрузить библиотеку, найти в ней run() и вызвать */
void load_run(const char *name)
{
    void (*fun)(void);
#ifdef _WIN32
    HINSTANCE lib = LoadLibrary(name);
    if (!lib) { printf("cannot open library '%s'\n", name); return; }
    fun = (void (*)(void))GetProcAddress(lib, "run");
#else
    void *lib = dlopen(name, RTLD_LAZY);
    if (!lib) { printf("cannot open library '%s': %s\n", name, dlerror()); return; }
    fun = (void (*)(void))dlsym(lib, "run");
#endif
    if (fun) fun(); else printf("cannot load function run\n");
#ifdef _WIN32
    FreeLibrary(lib);
#else
    dlclose(lib);
#endif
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
