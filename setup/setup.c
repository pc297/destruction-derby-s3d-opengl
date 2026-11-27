/* Standalone Win32 resolution configurator for the M2.42 S3D bridge.
 * No game injection, hooks, or modifications to the renderer. */
typedef unsigned long U32; typedef unsigned short U16; typedef int I32; typedef void *H; typedef __WCHAR_TYPE__ W;
#define WINAPI __stdcall
#define IMPORT __declspec(dllimport)
IMPORT H WINAPI LoadLibraryA(const char*);
IMPORT H WINAPI GetProcAddress(H,const char*);
IMPORT H WINAPI GetModuleHandleA(const char*);
IMPORT void WINAPI ExitProcess(U32);
static U32 (WINAPI *module_name)(H,W*,U32);
static H (WINAPI *open_file)(const W*,U32,U32,H,U32,U32,H);
static I32 (WINAPI *read_file)(H,void*,U32,U32*,H), (WINAPI *write_file)(H,const void*,U32,U32*,H), (WINAPI *close_handle)(H);
static I32 (WINAPI *dialog)(H,const void*,H,I32(WINAPI*)(H,U32,U32,I32),I32);
static I32 (WINAPI *end_dialog)(H,I32), (WINAPI *message)(H,const W*,const W*,U32);
static H (WINAPI *get_item)(H,I32);
static I32 (WINAPI *send)(H,U32,U32,I32);
static W path[1024];
static const char* widths[]={"512","640","800","1024","1280","1440","1600","1920","fullscreen","exclusive"};
static const W* labels[]={L"512 x 384 (original)",L"640 x 480 (default)",L"800 x 600",L"1024 x 768",L"1280 x 960",L"1440 x 1080",L"1600 x 1200",L"1920 x 1440",L"Borderless fullscreen (desktop)",L"Exclusive (native mode test)"};
static U16 tmpl[1024]; static U32 pos;
static void word(U16 n){tmpl[pos++]=n;}
static void dword(U32 n){word((U16)n);word((U16)(n>>16));}
static void string(const W*s){while(*s)word(*s++);word(0);}
static void item(U32 style,U16 x,U16 y,U16 w,U16 h,U16 id,U16 cls,const W*text){if(pos&1)word(0);dword(style);dword(0);word(x);word(y);word(w);word(h);word(id);word(0xffff);word(cls);string(text);word(0);}
static int selected(void){char buf[32];U32 n=0,v=0,i=0;H f=open_file(path,0x80000000u,1,0,3,128,0);if(f==(H)-1)return 1;if(!read_file(f,buf,32,&n,0)){close_handle(f);return 1;}close_handle(f);if(n>=32)return 1;while(i<n&&(buf[i]==' '||buf[i]=='\r'||buf[i]=='\n'||buf[i]=='\t'))i++;{const char *fs="fullscreen";U32 j=i,k=0;while(j<n&&fs[k]&&buf[j]==fs[k]){j++;k++;}if(!fs[k]){while(j<n&&(buf[j]==' '||buf[j]=='\r'||buf[j]=='\n'||buf[j]=='\t'))j++;if(j==n)return 8;}}{const char *ex="exclusive";U32 j=i,k=0;while(j<n&&ex[k]&&buf[j]==ex[k]){j++;k++;}if(!ex[k]){while(j<n&&(buf[j]==' '||buf[j]=='\r'||buf[j]=='\n'||buf[j]=='\t'))j++;if(j==n)return 9;}}while(i<n&&buf[i]>='0'&&buf[i]<='9'){if(v>1920)return 1;v=v*10+(buf[i++]-'0');}while(i<n&&(buf[i]==' '||buf[i]=='\r'||buf[i]=='\n'||buf[i]=='\t'))i++;if(i!=n)return 1;switch(v){case 512:return 0;case 640:return 1;case 800:return 2;case 1024:return 3;case 1280:return 4;case 1440:return 5;case 1600:return 6;case 1920:return 7;}return 1;}
static I32 WINAPI proc(H h,U32 msg,U32 wp,I32 lp){(void)lp;if(msg==0x110){H combo=get_item(h,100);int i;for(i=0;i<10;i++)send(combo,0x143,0,(I32)labels[i]);send(combo,0x14e,selected(),0);return 1;}if(msg==0x10){end_dialog(h,0);return 1;}if(msg==0x111){if((wp&0xffff)==2){end_dialog(h,0);return 1;}if((wp&0xffff)==1){I32 i=send(get_item(h,100),0x147,0,0);U32 n=0,written=0;H f;if(i<0||i>9)return 1;while(widths[i][n])n++;f=open_file(path,0x40000000u,0,0,2,128,0);if(f==(H)-1){message(h,L"Cannot write s3d_resolution.txt. Check folder permissions.",L"Resolution setup",0x10);return 1;}if(!write_file(f,widths[i],n,&written,0)||written!=n){close_handle(f);message(h,L"Could not save the requested resolution.",L"Resolution setup",0x10);return 1;}close_handle(f);end_dialog(h,1);return 1;}}return 0;}
#define LOAD(dst,mod,name) dst=(void*)GetProcAddress(mod,name);if(!dst)ExitProcess(2)
void entry(void){H k=GetModuleHandleA("kernel32.dll"),u=LoadLibraryA("user32.dll");U32 n,i;const W*file=L"s3d_resolution.txt";if(!k||!u)ExitProcess(2);
LOAD(module_name,k,"GetModuleFileNameW");LOAD(open_file,k,"CreateFileW");LOAD(read_file,k,"ReadFile");LOAD(write_file,k,"WriteFile");LOAD(close_handle,k,"CloseHandle");LOAD(dialog,u,"DialogBoxIndirectParamW");LOAD(end_dialog,u,"EndDialog");LOAD(message,u,"MessageBoxW");LOAD(get_item,u,"GetDlgItem");LOAD(send,u,"SendMessageW");
n=module_name(0,path,1024);if(!n||n>=1000)ExitProcess(2);while(n&&path[n-1]!=L'\\')n--;for(i=0;file[i];i++)path[n+i]=file[i];path[n+i]=0;
/* DS_MODALFRAME|DS_CENTER|DS_SETFONT|WS_POPUP|WS_CAPTION|WS_SYSMENU */
dword(0x80c808c0);dword(0);word(5);word(0);word(0);word(252);word(135);word(0);word(0);string(L"Destruction Derby - OpenGL setup");word(9);string(L"Segoe UI");
item(0x50000000,10,9,232,12,101,0x82,L"Requested 4:3 rendering window:");
item(0x50210003,10,24,232,110,100,0x85,L"");
item(0x50000000,10,46,232,57,102,0x82,L"Windowed: set DxWnd Main W/H to 512 x 384.\nFullscreen/exclusive: set DxWnd Main X/Y to 0/0 and W/H to your desktop resolution.\nSave, then launch through DxWnd.");
item(0x50010001,129,111,53,15,1,0x80,L"Save");item(0x50010000,188,111,53,15,2,0x80,L"Cancel");
if(dialog(GetModuleHandleA(0),tmpl,0,proc,0)==-1){message(0,L"Could not create setup dialog.",L"Resolution setup",0x10);ExitProcess(2);}ExitProcess(0);}
