/*
 * MdlLink.h (header name derived: the image names only MdlLink.c)
 *
 * The model link file: a list of nodes, each naming the data and the file it links.
 */
#pragma once

struct _mdllink {
    char *lpSeq;
    void *lpData;
    int DataSize;
    char *lpFileName;
    void *lpFile;
    int FileSize;
    struct _mdllink *lpNextNode;
    int Pad0;
};

struct _mdllink *ReadMdlLink(char *filename, void **lplpBuf, int filetype, int index);
void RemapMdlLink(void *lpMdlLink);
