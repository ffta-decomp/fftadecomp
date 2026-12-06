/* Method-local interface declarations from the frozen build. */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct Scene {u8 unknown0,active,request_flags,request_index;u16 scene_id;u8 substate,mode,message_state,gap9[4],config;u8 gap14[134];u16 flags;};
struct GameContext {const u8 *definition;u8 gap4[168];u16 record_index;};
struct Definition {u16 text;u8 unknown2[26];};
extern struct Scene gScene;extern struct GameContext gGame;
extern const struct Definition gDefinitions[];
extern const u8 *const gTexts[];
extern void InitializeSceneRequests(u32),InitializeSceneObjects(u32),ReleaseSceneObjects(void),ReleaseSceneRequests(void),SetSceneRequest(u8);
extern u8 ReadSceneRequest(void);
extern u32 HandleSceneRequest(u8),AdvanceModal(void),AdvanceScene17(void),AdvanceScene18(void),AdvanceScene19(void),AdvanceScene20(void),AdvanceScene21(void);

void AdvanceSceneRequestOwner(void *unused,u8 *state)
{
    switch (*state) {
    case 0:
        InitializeSceneRequests(0x1600);
        InitializeSceneObjects(0x2E00);
        *state=1;
        break;
    case 255:
        ReleaseSceneObjects();
        ReleaseSceneRequests();
        break;
    case 1:
        if (gScene.request_flags) {
            gScene.active=1;
            if (gScene.request_flags==2) {
                gScene.request_flags=1;
                SetSceneRequest(gScene.request_index);
                if (gScene.flags&32) {
                    if (gScene.flags&64) {
                        const struct Definition *definition=&gDefinitions[gGame.record_index];
                        gGame.definition=gTexts[definition->text];
                        gScene.message_state=46;
                    } else {
                        gGame.definition=0;
                        gScene.message_state=45;
                    }
                }
                gScene.config=8;
                switch (gScene.scene_id) {
                case 13:case 14:case 15:
                    gScene.mode=1;
                    gScene.substate=2;
                    *state=17;
                    break;
                case 20:case 21:case 22:
                    gScene.mode=8;
                    gScene.substate=2;
                    *state=17;
                    break;
                }
            } else *state=HandleSceneRequest(ReadSceneRequest());
        }
        break;
    case 16:*state=AdvanceModal();break;
    case 17:*state=AdvanceScene17();break;
    case 18:*state=AdvanceScene18();break;
    case 19:*state=AdvanceScene19();break;
    case 20:*state=AdvanceScene20();break;
    case 21:*state=AdvanceScene21();break;
    }
}
