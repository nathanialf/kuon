/*
 * Scene.h
 *
 * The loading and freeing of a scene. The image does not name its headers: this one's name
 * is derived from the source's.
 */
#ifndef SEIMEI_SCENE_H
#define SEIMEI_SCENE_H

/* The scene a load is waiting for. */
typedef struct {
    unsigned char bLoad;
    unsigned char movie_id;
    unsigned char unused[2];
    unsigned short scene_id;
    unsigned short cam_id;
} SCENE_LOAD; /* derived name */

extern SCENE_LOAD *lpSceneLoad;

void InitSceneLoad(void);
void InitSceneLoadFlag(void);
void SetSceneLoad(unsigned short scene_id, unsigned short cam_id);
unsigned int CheckSceneLoad(void);
unsigned short GetCamIdAfterLoad(void);
void LoadSceneData(int scene_id, int player_id);
void FreeSceneData(void);
void SetSceneBndFile(void);
void SetLoadCamReserve(unsigned short CamId);
void SetLoadMovieId(unsigned char MovieId);
unsigned char GetLoadMovieId(void);
void ClearLoadMovieId(void);

#endif /* SEIMEI_SCENE_H */
