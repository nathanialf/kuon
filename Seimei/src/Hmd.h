/*
 * Hmd.h (header name derived: the image names only Hmd.c)
 *
 * The hit model: collision of characters, lines and the camera with the map.
 */
#pragma once

#include "sce/libvu0.h"

struct _mdlmng;

struct _HMD_VECTOR_ST {
    float x;
    float y;
    float z;
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
};

struct _HMD_COLOR_ST {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

struct _HMD_MATERIAL_ST {
    unsigned char *pMaterialTexture;
    unsigned char *pEventTexture;
};

struct _HMD_BOX_ST {
    struct _HMD_VECTOR_ST Min;
    struct _HMD_VECTOR_ST Max;
    struct _HMD_VECTOR_ST Center;
    float Rxyz;
    float Rxz;
    float ZeroRxyz;
    float ZeroRxz;
};

struct _HMD_PRIM_NODE_ST {
    short VertexID;
    short SubVertexID;
};

struct _HMD_PRIM_ST {
    struct _HMD_PRIM_NODE_ST Node[3];
    short MinVertexID;
    short MaxVertexID;
    short NormalID;
    unsigned char ColorID;
    char MaterialID;
};

/* A node of the primitive tree; its primitives follow it. */
struct _HMD_PRIMLIST_ST {
    unsigned short PrimNum;
    unsigned short PrimTotal;
    struct _HMD_PRIMLIST_ST *pChild;
    struct _HMD_PRIMLIST_ST *pSibling;
    struct _HMD_PRIMLIST_ST *pParent;
    struct _HMD_BOX_ST Box;
};

struct _HMD_OBJECT_ST {
    struct _HMD_VECTOR_ST Position;
    struct _HMD_VECTOR_ST Angle;
    struct _HMD_VECTOR_ST Scale;
    short ObjectID;
    short GeomObjectID;
    short ParentObjectID;
    short ChildObjectID;
    short SiblingObjectID;
    short Pad[3];
    int ListNum;
    struct _HMD_PRIMLIST_ST *pList;
    int VertexNum;
    struct _HMD_VECTOR_ST *pVertex;
    int NormalNum;
    struct _HMD_VECTOR_ST *pNormal;
    int ColorNum;
    struct _HMD_COLOR_ST *pColor;
};

struct _HMD_HEAD_ST {
    unsigned int HmdFileVersion;
    unsigned int Ap2FileVersion;
    unsigned int FileSize;
    int MaterialNum;
    int ObjNum;
    int VertexNum;
    int NormalNum;
    int ColorNum;
    struct _HMD_MATERIAL_ST *pMaterial;
    struct _HMD_OBJECT_ST *pObject;
    unsigned int Unused[2];
    unsigned int Unused2[4];
};

/* What CheckHitMapLineGetNormal finds. */
typedef struct {
    sceVu0FVECTOR Normal;
    unsigned int Hit;
} HIT_RESULT; /* derived name */

unsigned int *DrawHmdPrimListDirect(struct _HMD_PRIMLIST_ST *lpHmdPrimList,
                                    struct _HMD_OBJECT_ST *lpHmdObj, sceVu0FMATRIX ls_mat,
                                    unsigned int *lpPacket, unsigned int Mode);
void DrawHmdModel(struct _mdlmng *lpMdlMng, unsigned int Mode);
float CheckHitMapLine(sceVu0FVECTOR *lpPos, sceVu0FVECTOR *lpVec);
float CheckHitMapLineGetNormal(sceVu0FVECTOR *lpPos, sceVu0FVECTOR *lpVec, HIT_RESULT *lpHitResult);
void InitHitLine(void);
unsigned int CheckHitMap(struct _mdlmng *lpMdlMng);
unsigned int CheckHitMapGetMdlMng(struct _mdlmng *lpMdlMng, struct _mdlmng **HitMdlMng);
void RemapHmdPrim(struct _HMD_PRIMLIST_ST *lpHmdPrimList, unsigned int TopAddr);
void RemapHmdData(struct _HMD_HEAD_ST *lpHmdHead);
void SetHdlData(int Index, void *lpMdlLink);
