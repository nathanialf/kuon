#include "File.h"
#include "MdlLink.h"
#include "Remap.h"





















struct _mdllink *ReadMdlLink(char *filename, void **lplpBuf, int filetype, int index)
{
    FileRead(filename, -1, (unsigned char **)lplpBuf, 0, index, filetype, 0);
    return *lplpBuf;
}
/* The five offsets of one node.  Derived name. */
#define REMAP_NODE(lpLink)                                                                         \
    REMAP(lpLink, (lpLink)->lpSeq);                                                                \
    REMAP(lpLink, (lpLink)->lpData);                                                               \
    REMAP(lpLink, (lpLink)->lpFileName);                                                           \
    REMAP(lpLink, (lpLink)->lpFile);                                                               \
    REMAP(lpLink, (lpLink)->lpNextNode)
void RemapMdlLink(void *lpMdlLink)
{
    struct _mdllink *lpLinkNext = lpMdlLink;
    while (lpLinkNext) {
        REMAP_NODE(lpLinkNext);
        lpLinkNext = lpLinkNext->lpNextNode;
    }
}
