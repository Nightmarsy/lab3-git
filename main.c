#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <dlfcn.h>
#ifdef __APPLE__
  #define LIB_ARRAY  "./libarray.dylib"
  #define LIB_MATRIX "./libmatrix.dylib"
#else
  #define LIB_ARRAY  "./libarray.so"
  #define LIB_MATRIX "./libmatrix.so"
#endif

/* загрузить библиотеку, найти в ней run() и вызвать */
void load_run(const char *name)
{
    void (*fun)(void);
    void *lib = dlopen(name, RTLD_LAZY);
    if (!lib) { printf("cannot open library '%s': %s\n", name, dlerror()); return; }
    fun = (void (*)(void))dlsym(lib, "run");
    if (fun) fun(); else printf("cannot load function run\n");
    dlclose(lib);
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
