#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD 4096

int main(int argc, char *argv[])
{
    if (argc == 1) {
        printf(
            "apt 2.8.3 (amd64)\n"
            "Usage: apt [options] command\n\n"
            "Command-line package manager apt provides package search,\n"
            "management and information query functions.\n"
            "It works like apt-get and apt-cache, but is more interactive.\n\n"
            "Common commands:\n"
            "  install      Install packages\n"
            "  reinstall    Reinstall packages\n"
            "  remove       Remove packages\n"
            "  autoremove   Remove unused packages\n"
            "  update       Update package lists\n"
            "  upgrade      Upgrade the system\n"
            "  full-upgrade Upgrade the system (remove/install/upgrade)\n"
            "  search       Search package descriptions\n"
            "  show         Show package details\n"
            "  list         List installed packages\n"
            "  edit-sources Edit software sources\n"
            "  satisfy      Satisfy dependency strings\n\n"
            "See apt(8), apt.conf(5), sources.list(5),\n"
            "apt_preferences(5) and apt-secure(8).\n"
            "                                          This APT has super cow powers.\n"
        );
        return 0;
    }

    char cmdline[MAX_CMD] = {0};

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "remove") == 0) {
            strcat_s(cmdline, MAX_CMD, "uninstall ");
            continue;
        }

        if (strcmp(argv[i], "reinstall") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "apt: missing package name\n");
                return 1;
            }
            strcat_s(cmdline, MAX_CMD, "uninstall ");
            strcat_s(cmdline, MAX_CMD, argv[i + 1]);
            strcat_s(cmdline, MAX_CMD, " && scoop install ");
            strcat_s(cmdline, MAX_CMD, argv[i + 1]);
            ++i;
            continue;
        }

        if (strcmp(argv[i], "autoremove") == 0) {
            strcat_s(cmdline, MAX_CMD, "cleanup * ");
            continue;
        }

        if (strcmp(argv[i], "update") == 0 ||
            strcmp(argv[i], "upgrade") == 0 ||
            strcmp(argv[i], "full-upgrade") == 0) {
            strcat_s(cmdline, MAX_CMD, "update * ");
            continue;
        }

        strcat_s(cmdline, MAX_CMD, argv[i]);
        strcat_s(cmdline, MAX_CMD, " ");
    }

    char ps[MAX_CMD + 256];
    sprintf_s(ps, sizeof(ps),
        "C:\\Windows\\System32\\WindowsPowerShell\\v1.0\\powershell.exe "
        "-NoProfile -ExecutionPolicy Bypass -Command \"scoop %s\"",
        cmdline);

    STARTUPINFOA si = {0};
    PROCESS_INFORMATION pi = {0};
    si.cb = sizeof(si);

    CreateProcessA(NULL, ps, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    WaitForSingleObject(pi.hProcess, INFINITE);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    return 0;
}