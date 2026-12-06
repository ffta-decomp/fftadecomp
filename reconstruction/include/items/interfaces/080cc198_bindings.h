typedef unsigned char u8;typedef signed short s16;typedef unsigned int u32;
struct CategoryState {u8 prefix[0x2e5e];u8 active_a,active_b,upcoming_a,upcoming_b;};
extern struct CategoryState gCategoryState;extern u8 gUpcomingPair[2];extern u32 NRandom(void);
