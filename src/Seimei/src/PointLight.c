#include "PointLight.h"
#include "Vmd.h"
#include "sce/string.h"

/* Defined in other sources. */
void UpdateMyLump(void);
void sceVu0ApplyMatrix(sceVu0FVECTOR v0, sceVu0FMATRIX m0, sceVu0FVECTOR v1);
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t);

POINTLIGHTMNG PointLightMng[16];
static POINTLIGHTMNG DummyPointLightMng;
static POINTLIGHTMNG *lpPointLightMng[4];

void InitPointLight(void)
{
    memset(PointLightMng, 0, sizeof(PointLightMng));
    memset(&DummyPointLightMng, 0, sizeof(DummyPointLightMng));
}

int GetFreePointLightIndex(void)
{
    int i;

    for (i = 2; i < 16; i++) {
        if (!PointLightMng[i].bUse) {
            return i;
        }
    }
    return -1;
}

void SetPointLightOn(int PLightNo, float *Col, float Radius)
{
    if (PLightNo <= 16 && !PointLightMng[PLightNo].bUse) {
        PointLightMng[PLightNo].bUse = 1;
        sceVu0CopyVector(PointLightMng[PLightNo].Col, Col);
        PointLightMng[PLightNo].Radius = Radius;
    }
}

void SetPointLightOff(int PLightNo)
{
    if (PLightNo <= 16) {
        if (PointLightMng[PLightNo].bUse) {
            memset(&PointLightMng[PLightNo], 0, sizeof(POINTLIGHTMNG));
        }
    }
}

void UpdatePointLight(void)
{
    UpdateMyLump();
}

unsigned int CheckPointLightValid(struct _mdlmng *lpMdlMng, void *lpObject, int Mode)
{
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDBOUNDBOX *lpBox;
    unsigned int i, j, k;
    short ObjectId;
    float GeomScale = lpVmdHead->GeomScale;
    sceVu0FMATRIX InvObjMat;
    sceVu0FVECTOR PLightPos;
    float PLightSize;
    unsigned int PLightNum = 0;
    float Prio[4];
    VMDOBJ *lpVmdObj;
    float x, y, z;
    float Rate;

    if (lpObject) {
        lpVmdObj = lpObject;
        lpBox = lpVmdObj->lpBoundBox;
        ObjectId = lpVmdObj->ObjectId;
    } else {
        lpBox = lpVmdHead->lpBoundBox;
        ObjectId = 0;
    }
    sceVu0InversMatrix(InvObjMat, lpMdlMng->lpObjMat[ObjectId]);

    for (i = 0; i < 4; i++) {
        lpPointLightMng[i] = &DummyPointLightMng;
        Prio[i] = 10000000.0f;
    }

    for (i = 0; i < 16; i++) {
        if (PointLightMng[i].bUse) {
            if (Mode != 1 || !PointLightMng[i].ShadowOff) {
                sceVu0ApplyMatrix(PLightPos, InvObjMat, PointLightMng[i].Pos);
                sceVu0ScaleVectorXYZ(PLightPos, PLightPos, GeomScale);
                PLightSize = PointLightMng[i].Radius * 3.0f * GeomScale;

                if (lpBox->MinMaxVertex[0][0] < PLightPos[0] + PLightSize &&
                    lpBox->MinMaxVertex[1][0] > PLightPos[0] - PLightSize &&
                    lpBox->MinMaxVertex[0][1] < PLightPos[1] + PLightSize &&
                    lpBox->MinMaxVertex[1][1] > PLightPos[1] - PLightSize &&
                    lpBox->MinMaxVertex[0][2] < PLightPos[2] + PLightSize &&
                    lpBox->MinMaxVertex[1][2] > PLightPos[2] - PLightSize) {
                    x = lpBox->AveVertex[0] - PLightPos[0];
                    y = lpBox->AveVertex[1] - PLightPos[1];
                    z = lpBox->AveVertex[2] - PLightPos[2];
                    Rate = (x * x + y * y + z * z) / (GeomScale * GeomScale);

                    for (j = 0; j < 4; j++) {
                        if (Rate < Prio[j]) {
                            for (k = 3; k > j; k--) {
                                lpPointLightMng[k] = lpPointLightMng[k - 1];
                                Prio[k] = Prio[k - 1];
                            }
                            lpPointLightMng[j] = &PointLightMng[i];
                            Prio[j] = Rate;
                            PLightNum++;
                            break;
                        }
                    }
                }
            }
        }
    }
    return PLightNum;
}

POINTLIGHTMNG **GetPointLightMng(void)
{
    return lpPointLightMng;
}

int UpdatePointLightPos(int PLightNo, float *Pos)
{
    if (!PointLightMng[PLightNo].bUse) {
        return 0;
    }
    sceVu0CopyVector(PointLightMng[PLightNo].Pos, Pos);
    return 1;
}

int EnablePointLightShadow(int PLightNo, int bEnable)
{
    if (!PointLightMng[PLightNo].bUse) {
        return 0;
    }
    PointLightMng[PLightNo].ShadowOff = !bEnable;
    return 1;
}

int UpdatePointLightRadius(int PLightNo, float Radius)
{
    if (!PointLightMng[PLightNo].bUse) {
        return 0;
    }
    PointLightMng[PLightNo].Radius = Radius;
    return 1;
}

int UpdatePointLightColor(int PLightNo, float *Col)
{
    if (!PointLightMng[PLightNo].bUse) {
        return 0;
    }
    sceVu0CopyVector(PointLightMng[PLightNo].Col, Col);
    return 1;
}

void UpdateObjectPointLight(struct _mdlmng *lpMdlMng)
{
    if (lpMdlMng->PLightIndex >= 2) {
        if (PointLightMng[lpMdlMng->PLightIndex].bUse) {
            UpdatePointLightPos(lpMdlMng->PLightIndex, lpMdlMng->Pos);
        }
    }
}
