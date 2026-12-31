/*
 * MultiStm.h (header name derived: the image names only MultiStm.c)
 *
 * The streams of the multi-file stream driver.
 */
#pragma once

typedef struct {
    int InfoIndex;
} STM_MNG; /* derived name */

extern STM_MNG StmMng[7];

void InitMultiStm(void);
