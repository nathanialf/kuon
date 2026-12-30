/* libkernl.a: leaving the program, for another or for the browser */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <string.h>

/* the words of the argument area, the program's name first */
#define ARG_MAX 16

static SyscallEntry copyEntry[1] = {{90, FUN_00116e30}}; /* derived name */

/* copies the program's name and arguments to the kernel's argument area;
   answers the name's address there */
char *FUN_00116e70(char *name, int argc, char **argv)
{
    char *str;
    char *ret;
    char **arg;
    int len;
    int i;

    arg = D_00225120;
    str = (char *)(arg + ARG_MAX);
    ret = str;
    FUN_00116e60(copyEntry[0].num, copyEntry[0].func);
    argc = argc < ARG_MAX ? argc : ARG_MAX - 1;
    FUN_00116e20(arg, &str, 4);
    arg++;
    len = strlen(name) + 1;
    FUN_00116e20(str, name, len);
    str += len;
    for (i = 0; i < argc; i++) {
        FUN_00116e20(arg, &str, 4);
        arg++;
        len = strlen(argv[i]) + 1;
        FUN_00116e20(str, argv[i], len);
        str += len;
    }
    return ret;
}

void FUN_00116f88(void)
{
    FUN_001163d0();
}

/* ExecPS2 with the arguments copied */
int FUN_00116f90(void *entry, void *gp, int argc, char **argv)
{
    FUN_00116e70("", argc, argv);
    FUN_00116f88();
    return FUN_0010d5b0(entry, gp, argc, D_00225120 + 1);
}

/* LoadExecPS2 with the arguments copied */
void FUN_00117000(char *name, int argc, char **argv)
{
    name = FUN_00116e70(name, argc, argv);
    FUN_00116f88();
    FUN_0010d5a0(name, argc, D_00225120 + 1);
}

void Exit(int status)
{
    FUN_00116f88();
    FUN_0010d580(status);
}

/* ExecOSD with the arguments copied */
void FUN_00117070(int argc, char **argv)
{
    FUN_00116e70("", argc, argv);
    FUN_00116f88();
    FUN_0010dd80(argc, D_00225120 + 1);
}
