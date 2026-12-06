typedef unsigned char u8;
extern u8 *gMenuCommitContext;
extern void PlayMenuCommit(unsigned);

void CommitMenuInput(u8 *state) {PlayMenuCommit(100); *state=200; gMenuCommitContext[0x1d44]=254;}
