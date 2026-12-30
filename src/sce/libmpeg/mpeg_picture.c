/* libmpeg.a(mpeg.o), last part: the picture loop's steps, after _getpic,
 * which is not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    int skip = 0;
    int ret;
    MpegSys *p = mp->sys;

    if (limit == -1 || count < limit) {
        int ok;
        int decoded;

        if (p->outState == 0) {
            mp->frameCount = 0;
            p->outState = 1;
        }
        ok = _updateRefImage(p, 0);
        decoded = 0;
        if (ok != 0) {
            decoded = _decPicture(p) != 0;
        }
        ret = decoded;
    } else {
        ret = _updateRefImage(p, 0);
        _dispatchMpegCbNodata(mp);
        skip = 1;
    }
    if (p->isAborted) {
        return 0;
    }
    _outputFrame(p, p->totalFrames, p->refCount);
    if (p->picture_structure != 3 && skip == 0) {
        p->isSecondField = p->isSecondField == 0;
    }
    mp->frameCount = p->totalFrames - p->frameBase;
    if (p->isSecondField == 0) {
        p->totalFrames++;
        p->refCount++;
    }
    return ret;
}

int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    if (mp->sys->picture_structure != 3) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    int dec = 0;
    int ret;
    int want;
    int ok;
    MpegSys *p = mp->sys;

    p->isSecondField = 0;
    if (limit == -1 || count < limit) {
        dec = 1;
    }
    if (p->outState == 0) {
        mp->frameCount = 0;
        p->outState = 1;
    }
    if (_updateRefImage(p, 0) != 0 && dec != 0) {
        _decPicture(p);
    }
    if (p->isAborted) {
        return 0;
    }
    p->isSecondField = 1;
    if (_nextHeader(p) == 0) {
        _sceMpegFlush(mp);
        p->isEnd = 1;
        return 0;
    }
    want = 2;
    if (p->picStructure != 1) {
        want = 1;
    }
    if (p->picture_structure != want) {
        return -1;
    }
    ret = 0;
    ok = 0;
    if (_updateRefImage(p, 1) != 0) {
        ok = 1;
    }
    if (ok != 0 && dec != 0) {
        if (_decPicture(p) != 0) {
            ret = 1;
        }
    }
    if (p->isAborted) {
        return 0;
    }
    _outputFrame(p, p->totalFrames, p->refCount);
    p->isSecondField = 0;
    mp->frameCount = p->totalFrames - p->frameBase;
    p->totalFrames++;
    p->refCount++;
    if (dec == 0) {
        _dispatchMpegCbNodata(mp);
    }
    return ret;
}

int _sceMpegFlush(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    int ret = 0;

    if (p->refCount != 0 && p->outState != 0) {
        _lastFrame(p);
        mp->frameCount = p->totalFrames - p->frameBase;
        p->refCount = 0;
        ret = 1;
    }
    return ret;
}
