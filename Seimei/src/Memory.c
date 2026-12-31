#include "Memory.h"
#include "Main.h"
#include "sce/stddef.h"
#include "sce/stdlib.h"
#include "sce/string.h"

/* One block of the heap.  AllocMng[0] is the free space above every block. */
struct _allocmng {
    unsigned char bUse;
    unsigned char bFree;
    unsigned short no;
    unsigned int addr;
    unsigned int addrB;
    unsigned int size;
    struct _allocmng *prev;
    struct _allocmng *next;
    const char *lpfuncname;
};

/* The linker command file's symbols: the stack's size and the end of the program. */
extern const int _stack_size;
extern const int _end;

unsigned int UseMemSize;
unsigned int MaxHeapSize;
unsigned int LastAddr;
static int FixMemEndIndex = 0;
static struct _allocmng AllocMng[2048];

static unsigned int GetHeapSize(void);
static struct _allocmng *GetFreeAllocMng(void);
static struct _allocmng *SetAllocMng(unsigned int addr, unsigned int size);
static struct _allocmng *SearchFreeMemory(unsigned int size, unsigned int align);
static void *AllocateMemory(unsigned int size, unsigned int align, const char *lpFuncName,
                            const char *lpUseName);
static unsigned int FreeMemory(void *lpMem);



















void MemInit(void)
{
    void *lp;
    struct _allocmng *lpAllocMng;


    memset(AllocMng, 0, sizeof(AllocMng));



























    lp = malloc(GetHeapSize());















    LastAddr = (unsigned int)lp + GetHeapSize();


    lpAllocMng = SetAllocMng((unsigned int)lp, GetHeapSize());
    lpAllocMng->addrB = lpAllocMng->addr;




    UseMemSize = 0;
    MaxHeapSize = GetHeapSize();
}
/* What the program and its stack leave of the 32 MB.  Derived name: the image has no copy of
   this function. */ static unsigned int GetHeapSize(void)
{
    unsigned int StackSize = (unsigned int)&_stack_size + 0x1000;
    unsigned int HeapSize = 0x2000000 - ((unsigned int)&_end + StackSize + 0x14000);
    return HeapSize - 16;
}
void *MemAllocReal(unsigned int size, const char *lpFuncName, const char *lpUseName) {
    void *lpAddr;

    if (!size) return NULL;


    lpAddr = AllocateMemory(size, 16, lpFuncName, lpUseName);









    UseMemSize += size;
    return lpAddr;
}





void *MemAllocAlignReal(unsigned int size, unsigned int align, const char *lpFuncName,
                        const char *lpUseName)
{
    void *lpAddr;

    if (!size) return NULL;


    lpAddr = AllocateMemory(size, align, lpFuncName, lpUseName);









    UseMemSize += size;
    return lpAddr;
}






void MemFree(void *lpMem)
{
    unsigned int size;
    if (lpMem) {

        size = FreeMemory(lpMem);
        UseMemSize -= size;
    }




}

/* Derived name: the image has no copy of this function. */
static struct _allocmng *GetFreeAllocMng(void)
{
    struct _allocmng *lpAllocMng;

    for (lpAllocMng = AllocMng; lpAllocMng != &AllocMng[2048]; lpAllocMng++) {
        if (!lpAllocMng->bUse) {
            lpAllocMng->bUse = 1;
            return lpAllocMng;
        }
    }
    return NULL;
}

/* Derived name: the image has no copy of this function. */
static struct _allocmng *SetAllocMng(unsigned int addr, unsigned int size)
{
    struct _allocmng *lpAllocMng;

    if (!addr)
        return NULL;

    for (lpAllocMng = AllocMng; lpAllocMng != &AllocMng[2048]; lpAllocMng++) {
        if (!lpAllocMng->bUse) {
            lpAllocMng->bUse = 1;
            lpAllocMng->addr = addr;
            lpAllocMng->size = size;
            return lpAllocMng;
        }
    }
    return NULL;
}

/* Derived name: the image has no copy of this function. */
static struct _allocmng *SearchFreeMemory(unsigned int size, unsigned int align)
{
    struct _allocmng *lpAllocMng;
    unsigned int AlignAddr;

    for (lpAllocMng = AllocMng; lpAllocMng != &AllocMng[2048]; lpAllocMng++) {
        if (lpAllocMng->bUse && lpAllocMng->bFree) {
            AlignAddr = ~(align - 1) & (lpAllocMng->addrB + align - 1);
            if (AlignAddr + size <= lpAllocMng->addr + lpAllocMng->size)
                return lpAllocMng;
        }
    }
    return NULL;
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   LastAddr, GameSt, UseMemSize and MaxHeapSize here.  Name, member and the form of the statements are
   derived; the rest of its text is not known. */
void ResetMemorySize(void) /* derived name */
{
    MaxHeapSize = 0;
    UseMemSize = 0;
    GameSt.DebugMode = 0;
    LastAddr = 0;
}






































































void SetFixMemoryEndIndex(void)
{
    FixMemEndIndex = AllocMng[0].prev->no;







}

static void *AllocateMemory(unsigned int size, unsigned int align, const char *lpFuncName,
                            const char *lpUseName)
{
    struct _allocmng *lpBaseMng;
    struct _allocmng *lpAllocMng;
    unsigned int AlignAddr;
    unsigned int AlignSize;
    unsigned int OldEndAddr;






































    if ((lpBaseMng = SearchFreeMemory(size, align)) != NULL) {



        lpBaseMng->bFree = 0;

        AlignAddr = ~(align - 1) & (lpBaseMng->addrB + align - 1);
        OldEndAddr = lpBaseMng->addr + lpBaseMng->size;

        if ((void *)(AlignAddr + size) == (void *)OldEndAddr) {

            lpBaseMng->addr = AlignAddr;
            lpBaseMng->size = size;
            lpBaseMng->lpfuncname = lpFuncName;




            return (void *)lpBaseMng->addr;
        }


        lpAllocMng = GetFreeAllocMng();
        lpAllocMng->addr = AlignAddr + size;
        lpAllocMng->addrB = lpAllocMng->addr;
        lpAllocMng->size = OldEndAddr - (AlignAddr + size);
        lpAllocMng->bFree = 1;

        lpAllocMng->next = lpBaseMng->next;
        lpAllocMng->next->prev = lpAllocMng;
        lpAllocMng->prev = lpBaseMng;
        lpBaseMng->next = lpAllocMng;

        lpBaseMng->addr = AlignAddr;
        lpBaseMng->size = size;
        lpBaseMng->lpfuncname = lpFuncName;





        return (void *)lpBaseMng->addr;
    }



    lpBaseMng = AllocMng;


    AlignAddr = ~(align - 1) & (lpBaseMng->addr + align - 1);
    AlignSize = AlignAddr - lpBaseMng->addr;





    lpAllocMng = SetAllocMng(AlignAddr, size);

    lpAllocMng->addrB = lpBaseMng->addr;
    lpAllocMng->lpfuncname = lpFuncName;





    lpBaseMng->addr = AlignAddr + size;
    lpBaseMng->addrB = lpBaseMng->addr;
    lpBaseMng->size -= size + AlignSize;


    if (lpBaseMng->prev) {
        lpBaseMng->prev->next = lpAllocMng;
        lpAllocMng->prev = lpBaseMng->prev;
    }
    lpBaseMng->prev = lpAllocMng;
    lpAllocMng->next = lpBaseMng;





    return (void *)lpAllocMng->addr;
}






static unsigned int FreeMemory(void *lpMem)
{
    struct _allocmng *lpBaseMng = AllocMng;
    struct _allocmng *lpAllocMng;
    struct _allocmng *lpLinkMng;
    unsigned int FreeAddr = (unsigned int)lpMem;
    unsigned int EndAddr;
    unsigned int FreeSize;

    for (lpAllocMng = AllocMng; lpAllocMng != &AllocMng[2048]; lpAllocMng++) {
        if (lpAllocMng->bUse)
            if (!lpAllocMng->bFree)
                if (lpAllocMng->addr == FreeAddr) {
                    FreeSize = lpAllocMng->size;



                    lpLinkMng = lpAllocMng->prev;
                    while (lpLinkMng && lpLinkMng->bFree) {
                        EndAddr = lpAllocMng->addr + lpAllocMng->size;
                        lpAllocMng->addr = lpLinkMng->addrB;
                        lpAllocMng->addrB = lpAllocMng->addr;
                        lpAllocMng->size = EndAddr - lpAllocMng->addr;
                        lpAllocMng->prev = lpLinkMng->prev;
                        if (lpAllocMng->prev) lpAllocMng->prev->next = lpAllocMng;

                        lpLinkMng->bUse = 0;
                        lpLinkMng->bFree = 0;
                        lpLinkMng->next = NULL;
                        lpLinkMng->prev = NULL;




                        lpLinkMng = lpAllocMng->prev;
                    }

                    lpLinkMng = lpAllocMng->next;
                    while (lpLinkMng && lpLinkMng->bFree) {
                        EndAddr = lpLinkMng->addr + lpLinkMng->size;
                        lpAllocMng->size = EndAddr - lpAllocMng->addrB;
                        lpAllocMng->addr = lpAllocMng->addrB;
                        lpAllocMng->next = lpLinkMng->next;
                        if (lpAllocMng->next) lpAllocMng->next->prev = lpAllocMng;

                        lpLinkMng->bUse = 0;
                        lpLinkMng->bFree = 0;
                        lpLinkMng->next = NULL;
                        lpLinkMng->prev = NULL;




                        lpLinkMng = lpAllocMng->next;
                    }


                    if (lpAllocMng->next == lpBaseMng) {
                        lpBaseMng->size += lpBaseMng->addr - lpAllocMng->addrB;
                        lpBaseMng->addr = lpAllocMng->addrB;
                        lpBaseMng->addrB = lpBaseMng->addr;
                        if (lpAllocMng->prev) lpAllocMng->prev->next = lpBaseMng;
                        lpBaseMng->prev = lpAllocMng->prev;

                        lpAllocMng->bUse = 0;
                        lpAllocMng->bFree = 0;
                        lpAllocMng->next = NULL;



                        lpAllocMng->prev = NULL;
                    } else {


                        lpAllocMng->bFree = 1;
                    }
                    return FreeSize; }
    }

    return 0;
}
