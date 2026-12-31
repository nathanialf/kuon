/*
 * sce/stdlib.h
 *
 * The library's declarations, under the public name of the header for them
 * (stdlib.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBC_STDLIB_H
#define SCE_LIBC_STDLIB_H

struct _reent;

double atof(const char *ascii);
int atoi(const char *str);
long atol(const char *s);
void qsort(void *base, unsigned int n, unsigned int size, int (*cmp)());
int rand(void);
double strtod(const char *s00, char **se);
long strtol(const char *s, char **ptr, int base);
extern int __mb_cur_max;

#define MB_CUR_MAX __mb_cur_max

/* mprec.o's power-of-ten tables (newlib mprec.h names them tens, bigtens and
   tinytens). */
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
extern const double __mprec_tinytens[];
void abort(void);
unsigned long strtoul(const char *s, char **ptr, int base);

struct Reent;

void *_malloc_r(struct Reent *reent_ptr, int bytes);
void _free_r(struct Reent *reent_ptr, void *mem);

void *_realloc_r(struct Reent *reent_ptr, void *oldmem, unsigned int bytes);

void *_calloc_r(struct Reent *reent_ptr, unsigned int n, unsigned int elem_size);

int _mbtowc_r(struct Reent *r, int *pwc, const char *s, int n, int *state);

unsigned long _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, int base);

int abs(int i);
void exit(int code);
void srand(unsigned int seed);
void *malloc(unsigned int nbytes);
void free(void *aptr);

#endif /* SCE_LIBC_STDLIB_H */
