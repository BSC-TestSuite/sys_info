#include <stdio.h>
#include <stdlib.h>

#if defined(__linux__)
    #define PLATFORM "Linux Kernel Deployment"
#elif defined(_WIN32)
    #define PLATFORM "Windows Runtime Architecture"
#elif defined(__APPLE__) && defined(__MACH__)
    #define PLATFORM "macOS POSIX Environment"
#else
    #define PLATFORM "Unidentified POSIX Compliant Target"
#endif

typedef struct {
    const char* build_target;
    int pointer_size_bits;
    long cache_alignment;
} SystemMetadata;

void display_environment_profile(const SystemMetadata* meta) {
    printf("==========================================\n");
    printf("         SYSTEM ARCHITECTURE REPORT        \n");
    printf("==========================================\n");
    printf("[+] Target Platform    : %s\n", meta->build_target);
    printf("[+] Architecture Class : %d-bit Execution Mode\n", meta->pointer_size_bits);
    printf("[+] Memory Boundary    : %ld-byte Boundary Alignment\n", meta->cache_alignment);
    printf("==========================================\n");
}

int main(int argc, char* argv[]) {
    SystemMetadata local_machine;
    
    local_machine.build_target = PLATFORM;
    local_machine.pointer_size_bits = (int)(sizeof(void*) * 8);
    local_machine.cache_alignment = __alignof__(max_align_t);
    
    display_environment_profile(&local_machine);
    
    return EXIT_SUCCESS;
}
