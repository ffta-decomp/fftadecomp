typedef unsigned char u8;
typedef signed char s8;
struct MarkerPanel {u8 observed0[21];u8 height;u8 observed22[10];};
struct MarkerCursor {u8 observed0[17];s8 selected;};
struct MarkerContext {u8 observed_prefix[0xd1c];struct MarkerPanel panel;struct MarkerCursor cursor;};
extern struct MarkerContext *gMarkerContext;
extern void DrawMenuRowMarker(void *,int,unsigned,unsigned,unsigned);
extern void RefreshMarkerPanel(void *);

void RefreshMenuRowMarkers(void) {
 struct MarkerPanel *panel=&gMarkerContext->panel;
 struct MarkerCursor *cursor=&gMarkerContext->cursor;
 int selected;
 u8 i=0;
 __asm__("" : "+r"(cursor), "+r"(i));
 selected=cursor->selected;
 do {
  if(i==selected) DrawMenuRowMarker(panel,(s8)(i*3),11,2,(u8)(panel->height-2));
  else DrawMenuRowMarker(panel,(s8)(i*3),255,2,(u8)(panel->height-2));
  ++i;
 } while(i<=3);
 RefreshMarkerPanel(panel);
}
