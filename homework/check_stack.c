#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void check_stack() {
    FILE *f = fopen("/proc/self/maps", "r");
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, "[stack]")) {
            unsigned long start, end;
            sscanf(line, "%lx-%lx", &start, &end);
            printf("Stack VMA: 0x%lx - 0x%lx, size=%lu KB\n", start, end, (end-start)/1024);
        }
    }
    fclose(f);
}
int main() {
    unsigned long rsp;
    asm volatile("mov %%rsp, %0" : "=r"(rsp));
    printf("RSP: 0x%lx\n", rsp);
    check_stack();
    return 0;
}
