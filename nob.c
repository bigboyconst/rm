#define NOB_IMPLEMENTATION
#define NOB_STRIP_PREFIX
#include "nob.h"

#define SRC_DIR "src/"

Cmd cmd = {0};

int main(int argc, char** argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    
    cmd_append(&cmd, "gcc", "-o", "rsrcmgr");
    cmd_append(&cmd, "-Wall", "-Wextra", "-ggdb");

    // Sources
    cmd_append(&cmd, SRC_DIR"rm.c");

    #ifdef _WIN32
    cmd_append(&cmd, SRC_DIR"platform_win.c");
    #endif // _WIN32

    // == Libraries ==

    /*Windows*/
    #ifdef _WIN32
    cmd_append(&cmd, "-lpdh", "-lpsapi");
    #endif // _WIN32

    if (!cmd_run(&cmd)) return 1;

    return 0;
}