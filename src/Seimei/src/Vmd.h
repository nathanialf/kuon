/*
 * Vmd.h
 *
 * The VMD model file: materials, matrices, a tree of objects and their primitives. The image does
 * not name its headers: this one's name is derived from the source's.
 */
#ifndef SEIMEI_VMD_H
#define SEIMEI_VMD_H

#include "sce/eestruct.h"
#include "Model.h"

typedef struct {
    short AveVertex[3];
    short AveRadius;
    short MinMaxVertex[2][3];
} VMDBOUNDBOX; /* derived name */

typedef struct {
    unsigned int TBP0 : 14;
    unsigned int TBW : 6;
    unsigned int PSM : 6;
    unsigned int TW : 4;
    unsigned int TH_L : 2;
    unsigned int TH_H : 2;
    unsigned int TCC : 1;
    unsigned int TFX : 2;
    unsigned int CBP : 14;
    unsigned int CPSM : 4;
    unsigned int CSM : 1;
    unsigned int CSA : 5;
    unsigned int CLD : 3;
} VMDTEX0; /* derived name */

typedef struct {
    unsigned int LCM : 1;
    unsigned int pad01 : 1;
    unsigned int MXL : 3;
    unsigned int MMAG : 1;
    unsigned int MMIN : 3;
    unsigned int MTBA : 1;
    unsigned int pad10 : 9;
    unsigned int L : 2;
    unsigned int pad21 : 11;
    unsigned int K : 12;
    unsigned int pad44 : 20;
} VMDTEX1; /* derived name */

typedef struct {
    char *lpTexFileName;
    VMDTEX0 *lpTex0;
    VMDTEX1 *lpTex1;
    int Pad0;
} VMDTEXTURE; /* derived name */

typedef struct {
    unsigned char ShadowFlag;
    unsigned char NoneAnti;
    unsigned char UseCompTex;
    unsigned char unused[1];
} VMDMATERIALPARAM; /* derived name */

typedef struct {
    unsigned int A : 2;
    unsigned int B : 2;
    unsigned int C : 2;
    unsigned int D : 2;
    unsigned int pad8 : 24;
    unsigned int FIX : 8;
    unsigned int pad40 : 24;
} VMDALPHA; /* derived name */

typedef struct {
    VMDALPHA Alpha;
    unsigned char Abe;
    unsigned char Pabe;
    unsigned char Pad0[2];
} VMDALPHABLEND; /* derived name */

/* The base gives these four reserves struct types without a member. */
typedef struct {
} VMDMATERIALRESERVE; /* derived name */

typedef struct {
} VMDPRIMHEADRESERVE; /* derived name */

typedef struct {
} VMDLIGHTOBJPARAM; /* derived name */

typedef struct {
} VMDHEADRESERVE; /* derived name */

typedef struct {
    float DiffuseColor[3];
    float SpecularLevel;
    float SpecularColor[3];
    float SpecularExp;
    VMDTEXTURE *lpDiffuseTexture;
    VMDTEXTURE *lpReflectionTexture;
    unsigned char SemiTrans;
    unsigned char DummyPolyId;
    unsigned char Selfillum;
    unsigned char Pad0;
    VMDMATERIALPARAM *lpMaterialParam;
    VMDALPHABLEND AlphaBlend;
    VMDMATERIALRESERVE *lpMaterialReserve;
} VMDMATERIAL; /* derived name */

typedef struct {
    short MatrixId;
    short BlendMatrixId;
    float BlendWeight;
    float BlendWeightAdjust;
    int BlendInverse;
} VMDMATRIX; /* derived name */

typedef struct {
    short Vertex[3];
    unsigned short Cull : 2;
    unsigned short MatrixId : 10;
    unsigned short Morph : 1;
    unsigned short Dir : 1;
    unsigned short End : 1;
    unsigned short Adc : 1;
} VMDVERTEX; /* derived name */

typedef struct {
    char Normal[3];
} VMDNORMAL; /* derived name */

typedef struct {
    short TexCoord[2];
} VMDTEXCOORD; /* derived name */

typedef struct {
    unsigned char Color[4];
} VMDCOLOR; /* derived name */

typedef struct {
    char LightDir[3];
    char LightSpecularPow;
} VMDLIGHTDIR; /* derived name */

typedef struct {
    char LightId[4];
    char LightDiffusePow[4];
    VMDLIGHTDIR LightDir[4];
} VMDLIGHTVEC; /* derived name */

typedef struct {
    VMDLIGHTDIR LightDir[4];
} VMDSPECVEC; /* derived name */

typedef struct {
    short Vertex[3];
} VMDLODVERTEX; /* derived name */

struct _vmdprimhead {
    unsigned short KickMaterial : 1;
    unsigned short Index : 15;
    unsigned char PolyNum;
    unsigned char PrimNum;
    VMDBOUNDBOX *lpBoundBox;
    struct _vmdprimhead *lpNext;
    VMDVERTEX *lpVertex;
    VMDNORMAL *lpNormal;
    VMDTEXCOORD *lpTexCoord;
    VMDCOLOR *lpColor;
    VMDLIGHTVEC *lpLightVec;
    VMDSPECVEC *lpSpecVec;
    VMDLODVERTEX *lpLodVertex;
    struct _vmdprimhead *lpNextTree;
    VMDMATERIAL *lpMaterial;
    VMDPRIMHEADRESERVE *lpPrimHeadReserve;
    unsigned int Pad0[3];
};

typedef struct {
    unsigned int *lpModelPacket;
    unsigned int *lpShadowPacket;
} VMDTREERESERVE; /* derived name */

struct _vmdtree {
    VMDBOUNDBOX *lpBoundBox;
    struct _vmdprimhead *lpFirstTreeNode;
    struct _vmdtree *lpSibling;
    struct _vmdtree *lpChild;
    VMDTREERESERVE *lpTreeReserve;
};

typedef struct {
    unsigned char Specular;
    unsigned char Scissor;
    unsigned char Fog;
    unsigned char ParallelLight;
    unsigned char PointLight;
    unsigned char Joint;
    unsigned char TexScroll;
    unsigned char SortPrio;
    unsigned char ShadowLevel;
    unsigned char MorphID;
    unsigned char Mirror;
    unsigned char Pad0;
} VMDOBJPARAM; /* derived name */

typedef struct {
    unsigned int MicroCodeAddr;
    unsigned int *lpModelPacket;
    unsigned int *lpShadowPacket;
    unsigned int *lpObjSort;
    unsigned int *lpMorphPacket;
} VMDOBJRESERVE; /* derived name */

typedef struct {
    sceVu0FVECTOR Position;
    sceVu0FVECTOR Angle;
    sceVu0FVECTOR Scale;
    short ObjectId;
    short GeomObjectId;
    short ParentObjectId;
    short ChildObjectId;
    short SiblingObjectId;
    short MatrixNum;
    unsigned short *lpMatrixId;
    int PrimListNum;
    struct _vmdprimhead *lpPrimHead;
    unsigned short PolyNum;
    unsigned short TreeNum;
    VMDBOUNDBOX *lpBoundBox;
    char *lpObjectName;
    VMDOBJPARAM *lpObjParam;
    struct _vmdtree *lpTree;
    VMDOBJRESERVE *lpObjReserve;
} VMDOBJ; /* derived name */

typedef struct {
    float LightColor[3];
    unsigned char DiffuseEnable;
    unsigned char SpecularEnable;
    unsigned char Pad0[2];
    float Position[3];
    float NearAttenStart;
    float NearAttenEnd;
    float FarAttenStart;
    float FarAttenEnd;
    short ObjectId;
    short ParentObjectId;
    short ChildObjectId;
    short SiblingObjectId;
    char *lpObjectName;
    VMDLIGHTOBJPARAM *lpLightObjParam;
} VMDLIGHTOBJ; /* derived name */

typedef struct {
    int ProgramID;
    unsigned char ParallelDraw;
    unsigned char Fog;
    unsigned char ParallelLight;
    unsigned char PointLight;
    unsigned char AlphaSort;
    unsigned char Mirror;
    unsigned char AmbientID;
    unsigned char Specular;
    unsigned char ClothDataID;
    unsigned char DrawRegsID;
    unsigned char Pad0[2];
} VMDHEADPARAM; /* derived name */

typedef struct {
    unsigned short VertexId : 15;
    unsigned short Adc : 1;
} VMDPMINDEX; /* derived name */

typedef struct {
    VMDMATERIAL *lpMaterial;
    unsigned short IndexStart;
    unsigned short IndexNum;
    VMDPMINDEX *lpIndex;
} VMDPMPRIM; /* derived name */

typedef struct {
    VMDPMPRIM *lpPMPrim[2];
    int PMPrimNum[2];
    int PMIndexNum[2];
    unsigned short *lpPMChange[2];
    int PMVertexNum;
    void *lpPMVertex;
    int Pad[2];
} VMDPMOBJ; /* derived name */

typedef struct {
    unsigned int VmdFileVersion;
    char *lpAp2FileName;
    int VmdFileSize;
    short MaterialNum;
    short MatrixNum;
    short ObjectNum;
    short GeomObjectNum;
    VMDMATERIAL *lpMaterial;
    VMDMATRIX *lpMatrix;
    VMDOBJ *lpObject;
    float GeomScale;
    unsigned int PrimNodeFormat;
    VMDLIGHTOBJ *lpLightObject;
    short LightObjectNum;
    short TextureNum;
    VMDBOUNDBOX *lpBoundBox;
    int PolyNum : 24;
    int PrimNodeMax : 8;
    VMDHEADPARAM *lpHeadParam;
    VMDTEXTURE *lpTexture;
    VMDHEADRESERVE *lpHeadReserve;
    VMDPMOBJ *lpPMObject;
    int Pad0[2];
} VMDHEAD; /* derived name */

void RemapVmdData(VMDHEAD *lpVmdHead);
void RemapVmdTree(struct _vmdtree *lpTree, unsigned int TopAddr);
void SetVmdData(MDL_DATA *lpMdlData);

#endif /* SEIMEI_VMD_H */
