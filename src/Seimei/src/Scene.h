/*
 * Scene.h
 *
 * The loading and freeing of a scene. The image does not name its headers: this one's name
 * is derived from the source's.
 */
#ifndef SEIMEI_SCENE_H
#define SEIMEI_SCENE_H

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
