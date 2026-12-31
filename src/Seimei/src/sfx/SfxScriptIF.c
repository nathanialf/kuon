#include "SfxScriptIF.h"
#include "SfxBugs.h"

struct PARAMS_ST_ {
    unsigned int bugs_rgba;
};

static struct PARAMS_ST_ s_params;

/* The blue and the alpha of a colour are both its fourth element. */
#define COLOR_TO_RGBA(col)                                                                         \
    (((unsigned int)(255.0f * (col)[0]) << 24) + ((unsigned int)(255.0f * (col)[1]) << 16) +       \
     ((unsigned int)(255.0f * (col)[3]) << 8) + (unsigned int)(255.0f * (col)[3]))

static unsigned int GetDefaultBugColor(void) /* derived name */
{
    float col[4] = {
#include "SfxScriptIF/SfxScriptIF_Initialize.col.inc"
    };

    return COLOR_TO_RGBA(col);
}

static void SetVector(float *dst, float x, float y, float z) /* derived name */
{
    sceVu0FVECTOR vec = {x, y, z, 1.0f};

    sceVu0CopyVector(dst, vec);
}

void SfxScriptIF_SetBugColor(int red_, int green_, int blue_, int alpha_)
{
    s_params.bugs_rgba = ((unsigned char)red_ << 24) + ((unsigned char)green_ << 16) +
                         ((unsigned char)blue_ << 8) + (unsigned char)alpha_;
}

void SfxScriptIF_Initialize(void)
{
    s_params.bugs_rgba = GetDefaultBugColor();
}

void SfxScriptIF_GenerateBugs(float posX_, float posY_, float posZ_, float azim_, int num_,
                              float life_, float speed_, float wallR_, float wallL_, int bWallR_,
                              int bWallL_)
{
    struct SFXBUGS_CREATEPRM_ST_ create;

    SetVector(create.pos, posX_, posY_, posZ_);
    create.azim = 3.1415927f + 0.01745f * azim_;
    create.form = 0;
    create.radius = 0.4f;
    create.speed = speed_;
    create.scale = 0.06f;
    create.rnd_range = 0.4f;
    create.tex_no = 104;
    create.rgba = s_params.bugs_rgba;
    create.life = life_;
    create.wall_r = wallR_;
    create.wall_l = wallL_;
    create.bWallR = bWallR_;
    create.bWallL = bWallL_;
    create.num_bugs = num_;

    SfxBugs_Create(&create);
}
