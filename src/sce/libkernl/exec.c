/* libkernl.a: leaving the program, for another or for the browser */
#include <eekernel.h>
#include <libkernl_internal.h>
#include <string.h>

/* the words of the argument area, the program's name first */
#define ARG_MAX 16

static SyscallEntry SysEntry[1] = {{90, exec_kCopy}};

/* copies the program's name and arguments to the kernel's argument area;
   answers the name's address there */
static char *SetArg(char *name, int argc, char **argv)
{
    char *str;
    char *ret;
    char **arg;
    int len;
    int i;

    arg = _kExecArg;
    str = (char *)(arg + ARG_MAX);
    ret = str;
    exec_setup(SysEntry[0].num, SysEntry[0].func);
    argc = argc < ARG_MAX ? argc : ARG_MAX - 1;
    exec_Copy(arg, &str, 4);
    arg++;
    len = strlen(name) + 1;
    exec_Copy(str, name, len);
    str += len;
    for (i = 0; i < argc; i++) {
        exec_Copy(arg, &str, 4);
        arg++;
        len = strlen(argv[i]) + 1;
        exec_Copy(str, argv[i], len);
        str += len;
    }
    return ret;
}

static void TerminateLibrary(void)
{
    InitTLB();
}

/* ExecPS2 with the arguments copied */
int ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    SetArg("", argc, argv);
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, _kExecArg + 1);
}

/* LoadExecPS2 with the arguments copied */
void LoadExecPS2(char *name, int argc, char **argv)
{
    name = SetArg(name, argc, argv);
    TerminateLibrary();
    _LoadExecPS2(name, argc, _kExecArg + 1);
}

void Exit(int status)
{
    TerminateLibrary();
    _Exit(status);
}

/* ExecOSD with the arguments copied */
void ExecOSD(int argc, char **argv)
{
    SetArg("", argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, _kExecArg + 1);
}
