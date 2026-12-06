/* MP2K MPlayStart source reuse from pret/pokeemerald
 * 731ad5bfd6e6f265508d0efcca0ba42f9dcf5881, src/m4a.c:611-666.
 * Adaptation: original FFTA entry, verified layouts and helper bindings.
 * No additional license grant is inferred.
 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
struct SongHeader;
struct MusicPlayerInfo;
struct MusicPlayerTrack {
    u8 flags;
    u8 unknown01[31];
    void *chan;
    u8 unknown24[28];
    u8 *cmdPtr;
    u8 *patternStack[3];
};
struct SongHeader {
    u8 trackCount;
    u8 blockCount;
    u8 priority;
    u8 reverb;
    void *tone;
    u8 *part[1];
};
struct MusicPlayerInfo {
    struct SongHeader *songHeader;
    u32 status;
    u8 trackCount;
    u8 priority;
    u8 cmd;
    u8 unk_B;
    u32 clock;
    u8 gap[8];
    u8 *memAccArea;
    u16 tempoD;
    u16 tempoU;
    u16 tempoI;
    u16 tempoC;
    u16 fadeOI;
    u16 fadeOC;
    u16 fadeOV;
    struct MusicPlayerTrack *tracks;
    void *tone;
    u32 ident;
    void (*previousCallback)(struct MusicPlayerInfo *);
    struct MusicPlayerInfo *previousPlayer;
};
typedef char OriginalTrackSize[sizeof(struct MusicPlayerTrack)==80?1:-1];
typedef char OriginalPlayerSize[sizeof(struct MusicPlayerInfo)==64?1:-1];
extern void StopMusicPlayerTrack(struct MusicPlayerInfo *, struct MusicPlayerTrack *)
    __asm__("RetailCall_08144d94");
extern void SetAudioSoundMode(u32 mode) __asm__("RetailCall_081456ac");
#define ID_NUMBER 0x68736d53u
#define MPT_FLG_START 0x40
#define MPT_FLG_EXIST 0x80
#define MUSICPLAYER_STATUS_TRACK 0xffffu
#define MUSICPLAYER_STATUS_PAUSE 0x80000000u
#define SOUND_MODE_REVERB_SET 0x80
#define MUSIC_PLAYER_DEFAULT_TEMPO 150
#define MUSIC_PLAYER_TEMPO_UNITY 0x100

void StartMusicPlayerSong(struct MusicPlayerInfo *mplayInfo, struct SongHeader *incomingSong)
    __asm__("CoreLibrary42_001458AC");

void StartMusicPlayerSong(struct MusicPlayerInfo *mplayInfo, struct SongHeader *incomingSong)
{
    register struct MusicPlayerInfo *player asm("r5") = mplayInfo;
    register struct SongHeader *songArgument asm("r1") = incomingSong;
    struct SongHeader *songHeader;
    register s32 i asm("r6");
    u8 unk_B;
    struct MusicPlayerTrack *track;
    register u8 requestedPriority asm("r2");
    register u32 statusWord asm("r1");

    asm("" : "+r" (songArgument));
    songHeader = songArgument;

    if (player->ident != ID_NUMBER)
        return;

    unk_B = player->unk_B;
    requestedPriority = songHeader->priority;

    if (!unk_B
        || ((!player->songHeader || !(({
                register struct MusicPlayerTrack *first asm("r1");
                register u32 startMask asm("r0");
                first = player->tracks;
                asm("" : "+r" (first));
                startMask = MPT_FLG_START;
                asm("" : "+r" (startMask));
                startMask &= first->flags;
                asm("" : "+r" (startMask));
                startMask;
            })))
            && ((({
                /* Snapshot full status before its separate low-half read. */
                statusWord = player->status;
                asm("" : "+r" (statusWord));
                player->status;
            }) & MUSICPLAYER_STATUS_TRACK) == 0
                || (statusWord & MUSICPLAYER_STATUS_PAUSE)))
        || (player->priority <= ({
                register u8 sampledPriority asm("r0");
                sampledPriority = songHeader->priority;
                asm("" : : "r" (sampledPriority));
                requestedPriority = sampledPriority;
                asm("" : : "r" (requestedPriority));
                requestedPriority;
            })))
    {
        player->ident++;
        player->status = 0;
        player->songHeader = songHeader;
        player->tone = songHeader->tone;
        player->priority = requestedPriority;
        player->clock = 0;
        player->tempoD = MUSIC_PLAYER_DEFAULT_TEMPO;
        player->tempoI = MUSIC_PLAYER_DEFAULT_TEMPO;
        player->tempoU = MUSIC_PLAYER_TEMPO_UNITY;
        player->tempoC = 0;
        player->fadeOI = 0;

        i = 0;
        track = player->tracks;

        /* The two incoming tests and the back-edge tests are separate
         * reads in the retail CFG.  Keep their real short lifetimes separate;
         * putting an operand in a while condition prevents agbcc rotation. */
        {
            register s32 initialSongCount asm("r1") = songHeader->trackCount;
            asm("" : "+r" (initialSongCount));
            if (i >= initialSongCount)
                goto stop_remaining_tracks;
        }
        if (i >= player->trackCount)
            goto configure_reverb;
        {
            register u32 channelNull asm("r8") = i;
            asm("" : "+r" (channelNull));
start_next_track:
            StopMusicPlayerTrack(player, track);
            track->flags = MPT_FLG_EXIST | MPT_FLG_START;
            {
                register u32 storedNull asm("r1") = channelNull;
                asm("" : "+r" (storedNull));
                track->chan = (void *)storedNull;
            }
            {
                register u32 partOffset asm("r1") = (u32)i << 2;
                register u8 **partAddress asm("r0");
                asm("" : "+r" (partOffset));
                /* Keep the one real Song pointer as the working source at
                 * this phase; a second unknown snapshot cannot coalesce. */
                asm("" : "+r" (songHeader));
                partAddress = songHeader->part;
                asm("" : "+r" (partAddress));
                partAddress = (u8 **)((u8 *)partAddress + partOffset);
                asm("" : "+r" (partAddress));
                track->cmdPtr = *partAddress;
            }
            i++;
            track++;
            if (i >= songHeader->trackCount)
                goto stop_remaining_tracks;
            {
                register s32 remainingCount asm("r1") = player->trackCount;
                asm("" : "+r" (remainingCount));
                if (i < remainingCount)
                    goto start_next_track;
            }
        }
stop_remaining_tracks:
        if (i >= player->trackCount)
            goto configure_reverb;
        {
            register u32 zeroSeed asm("r1") = 0;
            register u32 stoppedFlags asm("r8");
            asm("" : "+r" (zeroSeed));
            stoppedFlags = zeroSeed;
            asm("" : "+r" (stoppedFlags));
stop_next_track:
            StopMusicPlayerTrack(player, track);
            track->flags = stoppedFlags;
            i++;
            track++;
            {
                register s32 remainingCount asm("r1") = player->trackCount;
                asm("" : "+r" (remainingCount));
                if (i < remainingCount)
                    goto stop_next_track;
            }
        }
configure_reverb:

        if (({
                register u32 reverbMask asm("r0") = SOUND_MODE_REVERB_SET;
                asm("" : "+r" (reverbMask));
                reverbMask &= songHeader->reverb;
                asm("" : "+r" (reverbMask));
                reverbMask;
            }))
            SetAudioSoundMode(({
                struct SongHeader *modeSource = songHeader;
                asm("" : "+r" (modeSource));
                modeSource->reverb;
            }));

        player->ident = ID_NUMBER;
    }
}
