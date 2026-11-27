/*
 * Destruction Derby S3D Toolkit -> native OpenGL bridge, milestone GL-M2.53 S3D primitive types including LINE/POINT and M2.30 viewport.
 * Experimental per-texture DirectDraw Lock/Copy/Unlock with guarded reads.
 * Clean-room ABI declarations based on the user's S3D Toolkit SDK 2.6.
 * No CRT dependency, 32-bit Windows PE build.
 */

int _fltused = 0; /* MSVC x86 freestanding float support symbol */
typedef unsigned int U32;
typedef int I32;
typedef unsigned char U8;
#if defined(_MSC_VER)
#define STDCALL __stdcall
#else
#define STDCALL __attribute__((stdcall))
#endif
#define DLLIMPORT __declspec(dllimport)
#define DLL_EXPORT __declspec(dllexport)

DLLIMPORT void *STDCALL LoadLibraryA(const char *name);
DLLIMPORT void *STDCALL GetProcAddress(void *module, const char *name);
DLLIMPORT int STDCALL FreeLibrary(void *module);
DLLIMPORT void *STDCALL GetModuleHandleA(const char *name);
DLLIMPORT void STDCALL OutputDebugStringA(const char *message);
DLLIMPORT void *STDCALL CreateFileA(const char *filename, U32 desiredAccess, U32 shareMode, void *sec, U32 creation, U32 flags, void *templateHandle);
DLLIMPORT int STDCALL WriteFile(void *file, const void *bytes, U32 count, U32 *written, void *overlapped);
DLLIMPORT int STDCALL CloseHandle(void *file);
DLLIMPORT int STDCALL ReadProcessMemory(void *process, const void *address,
                                      void *buffer, U32 bytes, U32 *readcount);

#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 1u
#define CREATE_ALWAYS 2u
#define FILE_ATTRIBUTE_NORMAL 0x80u
#define S3D_OK 1u
#define MAX_STATES 64
#define INVALID_HANDLE_VALUE ((void*)-1)

/* 32-bit S3DTK 2.6 layout: 36-byte S3DTK_SURFACE, four-byte pointers. */
typedef struct {
    U32 sfOffset, sfWidth, sfHeight, sfFormat;
    U32 reserved[5];
} S3Surface;

typedef struct { float x,y,z,w; U8 b,g,r,a; } S3VertexLit;
typedef struct { float x,y,z,w; U8 b,g,r,a; float d,u,v; } S3VertexTex;
/* Reused internal vertex container; no Glide functions are called in GL-M2.2. */
typedef struct { float s, t, oow; } GrTmuVertex;
typedef struct {
    float x,y,z,r,g,b,ooz,a,oow;
    GrTmuVertex tmu[2];
} GrVertex2;

typedef struct S3FuncTable {
    U32 (*SetState)(void*,U32,U32);
    U32 (*GetState)(void*,U32,U32);
    U32 (*TriangleSet)(void*,U32*,U32,U32);
    U32 (*TriangleSetEx)(void*,U32*,U32,U32,U32*,U32);
    U32 (*BitBlt)(void*,S3Surface*,void*,S3Surface*,void*);
    U32 (*BitBltTransparent)(void*,S3Surface*,void*,S3Surface*,void*,U32);
    U32 (*RectFill)(void*,S3Surface*,void*,U32);
    I32 (*GetLastError)(void*);
} S3FuncTable;

/* Enum values from S3DTK.H; these are Win32 S3D states, NOT Glide values. */
enum {
    S3DTK_VERSION=0, S3DTK_VIDEOMODE=1, S3DTK_VIDEOMEMORYADDRESS=2,
    S3DTK_VIDEOMEMORYSIZE=3, S3DTK_DRAWSURFACE=4, S3DTK_DISPLAYSURFACE=5,
    S3DTK_DISPLAYADDRESSUPDATED=6, S3DTK_GRAPHICS_ENGINE_IDLE=7,
    S3DTK_DMA_OFF=8, S3DTK_DMA_ON=9, S3DTK_RENDERINGTYPE=10,
    S3DTK_ZBUFFERSURFACE=11, S3DTK_ZBUFFERCOMPAREMODE=12,
    S3DTK_ZBUFFERENABLE=13, S3DTK_ZBUFFERUPDATEENABLE=14,
    S3DTK_TEXTUREACTIVE=15, S3DTK_TEXFILTERINGMODE=16,
    S3DTK_TEXBLENDINGMODE=17, S3DTK_TEXMAXMIPMAPLEVEL=18,
    S3DTK_ALPHABLENDING=19, S3DTK_FOGCOLOR=20,
    S3DTK_D_LEVEL_SUPPLIED=21, S3DTK_CLIPPING_AREA=22,
    S3DTK_FLIP_WAIT=23
};

/* Win32/OpenGL 1.1 declarations for a separate diagnostic window. */
typedef unsigned short U16;
typedef struct {I32 left,top,right,bottom;} Rect32;
typedef struct {U32 cbSize; Rect32 rcMonitor,rcWork; U32 dwFlags;} MonitorInfo41;
/* DEVMODEW display branch, 220 bytes on Win32. No private driver data. */
typedef struct {
    U16 device[32], specVersion, driverVersion, size, driverExtra;
    U32 fields;
    I32 positionX, positionY; U32 orientation, fixedOutput;
    U16 color, duplex, yResolution, ttOption, collate, formName[32], logPixels;
    U32 bitsPerPel, width, height, displayFlags, frequency;
    U32 icmMethod, icmIntent, mediaType, ditherType, reserved1, reserved2, panningWidth, panningHeight;
} DisplayMode42;
typedef char DisplayMode42_size_check[sizeof(DisplayMode42)==220?1:-1];
typedef char DisplayMode42_width_check[__builtin_offsetof(DisplayMode42,width)==172?1:-1];
static I32 (STDCALL *p_EnumDisplaySettingsW)(const U16*,U32,DisplayMode42*);
static I32 (STDCALL *p_ChangeDisplaySettingsExW)(const U16*,DisplayMode42*,void*,U32,void*);
static DisplayMode42 g_display42_original;
static int g_display42_active;

typedef struct {
    U32 style; void *lpfnWndProc; I32 cbClsExtra,cbWndExtra;
    void *hInstance,*hIcon,*hCursor,*hbrBackground;
    const char *lpszMenuName,*lpszClassName;
} WndClassA;
typedef struct {
    U16 nSize,nVersion; U32 dwFlags; U8 iPixelType,cColorBits;
    U8 cRedBits,cRedShift,cGreenBits,cGreenShift,cBlueBits,cBlueShift,cAlphaBits,cAlphaShift;
    U8 cAccumBits,cAccumRedBits,cAccumGreenBits,cAccumBlueBits,cAccumAlphaBits;
    U8 cDepthBits,cStencilBits,cAuxBuffers,iLayerType,bReserved;
    U32 dwLayerMask,dwVisibleMask,dwDamageMask;
} PixelFormatDesc;
#define CS_OWNDC 0x20u
#define WS_OVERLAPPEDWINDOW 0x00CF0000u
#define WS_POPUP 0x80000000u
#define WM_SIZE 0x0005u
#define SIZE_MINIMIZED 1u
/* M2.28: an activatable preview lets us collect keyboard and mouse events. */
#define WM_SETFOCUS 0x0007u
#define WM_KILLFOCUS 0x0008u
#define WM_ACTIVATE 0x0006u
#define WM_KEYFIRST 0x0100u
#define WM_KEYLAST 0x0109u
#define WM_MOUSEMOVE 0x0200u
#define WM_LBUTTONDOWN 0x0201u
#define WM_LBUTTONUP 0x0202u
#define WM_LBUTTONDBLCLK 0x0203u
#define WM_RBUTTONDOWN 0x0204u
#define WM_RBUTTONUP 0x0205u
#define WM_RBUTTONDBLCLK 0x0206u
#define WM_MBUTTONDOWN 0x0207u
#define WM_MBUTTONUP 0x0208u
#define WM_MBUTTONDBLCLK 0x0209u
#define WS_VISIBLE 0x10000000u
#define PFD_DRAW_TO_WINDOW 0x00000004u
#define PFD_SUPPORT_OPENGL 0x00000020u
#define PFD_DOUBLEBUFFER 0x00000001u
#define GL_COLOR_BUFFER_BIT 0x00004000u
#define GL_TRIANGLES 0x0004u
#define GL_LINES 0x0001u
#define GL_POINTS 0x0000u
#define GL_PROJECTION 0x1701u
#define GL_MODELVIEW 0x1700u
#define GL_DEPTH_TEST 0x0B71u
#define GL_ALPHA_TEST 0x0BC0u
#define GL_BLEND 0x0BE2u
#define GL_SRC_ALPHA 0x0302u
#define GL_ONE_MINUS_SRC_ALPHA 0x0303u
#define GL_GREATER 0x0204u
#define GL_TEXTURE_2D 0x0DE1u
#define GL_RGBA 0x1908u
#define GL_UNSIGNED_BYTE 0x1401u
#define GL_TEXTURE_MIN_FILTER 0x2801u
#define GL_TEXTURE_MAG_FILTER 0x2800u
#define GL_TEXTURE_WRAP_S 0x2802u
#define GL_TEXTURE_WRAP_T 0x2803u
#define GL_NEAREST 0x2600u
#define GL_LINEAR 0x2601u
#define GL_CLAMP 0x2900u
#define GL_CLAMP_TO_EDGE 0x812Fu
#define GL_UNPACK_ALIGNMENT 0x0CF5u
#define GL_NO_ERROR 0u
#define TEXTURE_W 512u
#define TEXTURE_H 384u
#define TEXTURE_MAX 512u
static U32 g_states[MAX_STATES];
static S3Surface g_draw,g_display,g_texture;
static int g_have_draw,g_have_display,g_have_texture;
static void *g_log;
static unsigned g_log_lines;
static U32 g_cache52_mode=4u,g_cache52_skipped,g_cache52_reuses,g_cache52_ok,g_cache52_fail,g_cache52_bytes;
static U32 g_quiet49; /* F12 suppresses both trace outputs and formatting. */
/* CPU elapsed-time profiling. Nested categories are inclusive. No forced GPU synchronization. */
typedef unsigned long long U64;
static int (STDCALL *p_QPC50)(U64*);
static int (STDCALL *p_QPF50)(U64*);
static U64 g_freq50,g_start50,g_ticks50[18];
static U32 g_calls50[18],g_frames50;
static U64 g_size_ticks53[3];
static U32 g_size_calls53[3];
static U64 prof50_now(void){U64 t=0; if(p_QPC50 && g_freq50 && !g_quiet49 && p_QPC50(&t))return t;return 0;}
static void prof50_end(U32 slot,U64 start){U64 end;if(!start)return;end=prof50_now();if(end>=start){g_ticks50[slot]+=end-start;g_calls50[slot]++;}}
static void prof50_reset(void){U32 i;for(i=0;i<18;i++){g_ticks50[i]=0;g_calls50[i]=0;}for(i=0;i<3;i++){g_size_ticks53[i]=0;g_size_calls53[i]=0;}g_frames50=0;g_cache52_skipped=g_cache52_reuses=g_cache52_ok=g_cache52_fail=g_cache52_bytes=0;g_start50=prof50_now();}
static void prof50_report(void);

static U32 g_tri_calls,g_blt_calls;
/* M2.31: S3D SDK defines TRI[LIST,STRIP,FAN], LINE and POINT. */
static U32 g_primitive_calls[6];
static U32 g_line_segments,g_points_emitted;
static void *g_instance,*g_user32,*g_gdi32,*g_opengl32;
static void *g_preview_window,*g_preview_dc,*g_preview_context;
static int g_gl_tried,g_gl_ready,g_gl_available,g_pending_triangles;
static int g_draw_gouraud;
/* M2.53: default to confirmed type-08 RGB; retain M2.35 alpha and pitch. */
static U32 g_test37_alpha=5u, g_test37_rgb=2u;
static U32 g_filter43=2u; /* 0 nearest, 1 linear (legacy clamp), 2 linear (edge clamp) */
static U32 (STDCALL *p_GetTickCount43)(void);
static U32 g_reads43,g_readbytes43,g_swapms43,g_perf_start43;
/* M2.53: optional FPS overlay and guarded bulk vertex reads (off by default). */
static U32 g_fps47_on,g_fps47_value,g_fps47_start,g_fps47_count,g_fps47_valid;
static U32 g_bulk47_on,g_bulk47_arrays,g_bulk47_vertices,g_bulk47_fallback;
/* Optional padded texture span reads. Preserve per-row fallback. */
static U32 g_pitch48_on,g_pitch48_batches,g_pitch48_saved,g_pitch48_failed;
static U32 g_pitch48_prev_batches,g_pitch48_prev_saved,g_pitch48_prev_failed;
static U8 g_pitch48_stage[1024u*1024u];
static U32 g_bulk47_prev_arrays,g_bulk47_prev_vertices,g_bulk47_prev_fallback;
static U32 g_prev_reads43,g_prev_bytes43,g_prev_tri43,g_prev_hits43,g_prev_checks43,g_prev_upload43,g_prev_bulk43,g_prev_rows43;
static int g_test37_modulate;
static U32 g_gouraud_calls,g_textured_calls,g_gouraud_black_vertices;
static U32 g_gouraud_magenta_vertices; /* counted per emitted triangle; shared vertices repeat */
static U32 g_preview_frames,g_actual_triangles,g_gl_draw_count;
static U32 g_alpha_off_draws,g_alpha_texture_draws,g_alpha_source_draws,g_alpha_unknown_draws,g_alpha_mode_changes;
static U32 g_alpha_src_nonzero_vertices, g_alpha_src_zero_vertices;
/* These static buffers avoid untrusted pointer dereferencing in GL texture upload. */
static U8 g_texture_raw[TEXTURE_MAX*TEXTURE_MAX*2u];
static U8 g_direct35[TEXTURE_MAX*TEXTURE_MAX*2u];
static void *g_dump35;
static void *g_draw38;
static U32 g_draw38_keys[4096][8];
static U32 g_draw38_count;
static U32 g_dump35_count,g_dump35_bytes,g_pitch35_fixed;
static U32 g_map_last_pitch;
/* Keys: address, dimensions, format, alpha mode, acquisition variant. */
static U32 g_dump35_keys[2048][5];
static U8 g_texture_rgba[TEXTURE_MAX*TEXTURE_MAX*4u];
/* S3D SYSTEM RGB15 512x414 source, drawn into the destination framebuffer
   using the supplied source/destination rectangles at call time. */
static U8 g_sysblit_raw[512u*414u*2u];
static U8 g_sysblit_stage[512u*414u*2u];
static U8 g_sysblit_rgba[512u*512u*4u];
static U32 g_sysblit_tex, g_sysblit_reads;
static U32 g_sysblit_changed, g_sysblit_unchanged, g_sysblit_last_logged_frame=0xFFFFFFFFu;
static U32 g_sysblit_last_hash;
static int g_sysblit_initialized;
static int g_sysblit_ready;
static U32 g_sysblit_ground_draws, g_sysblit_badrects;

/* Diagnostic only: unique addresses and nearby memory probes. No writes to game memory. */
static U8 g_tex_probe_buf[4096];
static U32 g_tex_seen_addr[16],g_tex_seen_count;
static U32 g_nonzero_first_count,g_zero_sample_count;

/* M2.7: AYAPI 1996 binary has an IDirectDraw* global at image RVA 0x1155C.
   Verified from its AYInitDriver disassembly (at VA 0x4011EC/0x40124D).
   Diagnostic enumeration + selected short-lived Lock/Unlock operations; no DLL bytes, vtables or DxWnd settings patched. */
static U32 g_dd_enumerations, g_dd_callback_count, g_dd_total_seen;
static U32 g_dd_exact_matches, g_dd_diff_matches;
static U32 g_dd_log_remaining;
static U32 g_dd_s3d_tex_offset;
static int g_dd_enumerating;

/* Original DirectDraw 1 DDSURFACEDESC from the supplied 1996 DDRAW.H: 108 bytes. */
typedef struct {
    U32 size,flags,height,width,pitch,backbuf,zbits,alphabits,reserved;
    U32 surface;
    U32 keys[8];
    U32 pixelformat[8];
    U32 caps;
} DDSurfaceDesc1;

typedef char DD_SurfaceDesc_layout_check[(sizeof(DDSurfaceDesc1)==108u)?1:-1];
typedef I32 (STDCALL *DDEnumSurfacesFn)(void*,U32,void*,void*,void*);
typedef I32 (STDCALL *DDSGetDescFn)(void*,void*);
typedef U32 (STDCALL *DDRefFn)(void*);
typedef I32 (STDCALL *DDSLockFn)(void*,void*,DDSurfaceDesc1*,U32,void*);
typedef I32 (STDCALL *DDSUnlockFn)(void*,void*);

/* No more than ten game surfaces are retained per snapshot. Each is AddRef'd
   during the enumeration callback, then released after the enumeration returns.
   Never lock from inside an EnumSurfaces callback (to avoid reentrant DD). */
#define DD_PICK_N 10u
static U32 g_dd_pick[DD_PICK_N];
static U32 g_dd_pick_w[DD_PICK_N], g_dd_pick_h[DD_PICK_N],g_dd_pick_caps[DD_PICK_N];
static U32 g_dd_locks_ok, g_dd_locks_failed;
static const U32 g_dd_pick_dimensions[DD_PICK_N][2] = {
    {512,384},  /* system-memory screen */
    {512,384},  /* video-memory screen */
    {32,32},
    {64,40},
    {64,48},
    {128,128},
    {256,76},
    {64,50},
    {256,136},
    {64,25}
};

static int safe_read(const void *address,void *dest,U32 bytes);
static void trace(const char *s);
static void trace3(const char *name,U32 a,U32 b,U32 c);
static void test37_alpha_state(void);
static void copybytes(void *dest, const void *src, U32 n);
static U32 dd_count_nonzero(const void *ptr, U32 bytes) {
    U32 i,nonzero=0;
    if(bytes>sizeof(g_tex_probe_buf))bytes=sizeof(g_tex_probe_buf);
    if(!safe_read(ptr,g_tex_probe_buf,bytes))return 0xFFFFFFFFu;
    for(i=0;i<bytes;i++)if(g_tex_probe_buf[i])nonzero++;
    return nonzero;
}
static void dd_lock_selected_after_enumeration(void) {
    U32 i;
    for(i=0;i<DD_PICK_N;i++) {
        U32 obj=g_dd_pick[i],vt=0,lockfn=0,unlockfn=0,relfn=0;
        DDSurfaceDesc1 ld;
        I32 hr;
        U32 n=0,span=0,half=0,last=0,nz0=0,nzm=0,nze=0;
        if(!obj)continue;
        trace3("DDLOCK: selected # / width / height",i,g_dd_pick_w[i],g_dd_pick_h[i]);
        trace3("DDLOCK: surface interface / caps / target",obj,g_dd_pick_caps[i],g_dd_s3d_tex_offset);
        if(!safe_read((void*)obj,&vt,4) || !vt ||
           !safe_read((const U8*)vt+25u*4u,&lockfn,4) || !lockfn ||
           !safe_read((const U8*)vt+32u*4u,&unlockfn,4) || !unlockfn ||
           !safe_read((const U8*)vt+2u*4u,&relfn,4) || !relfn){
             trace("DDLOCK: missing COM method, not locking");
        }else{
            copybytes(&ld,&(DDSurfaceDesc1){0},sizeof(ld));
            ld.size=sizeof(ld);
            /* No DDLOCK_WAIT: if busy, return an error instead of blocking game */
            hr=((DDSLockFn)lockfn)((void*)obj,(void*)0,&ld,0u,(void*)0);
            trace3("DDLOCK: Lock hr / ptr / pitch",(U32)hr,ld.surface,ld.pitch);
            if(hr==0){
                g_dd_locks_ok++;
                trace3("DDLOCK: map offset/ptr/delta",g_dd_s3d_tex_offset,ld.surface,ld.surface-g_dd_s3d_tex_offset);
                if(ld.surface && ld.pitch && ld.height &&
                    ld.pitch < 65536u && ld.height < 8192u){
                    /* Check three portions, because alpha-sprite texture headers
                       can be transparent or empty for many initial rows. */
                    span=ld.pitch*ld.height;
                    n=(span>=1024u)?1024u:span;
                    half=(span>n)?((span-n)/2u):0u;
                    last=(span>n)?(span-n):0u;
                    nz0=dd_count_nonzero((void*)ld.surface,n);
                    nzm=dd_count_nonzero((const U8*)ld.surface+half,n);
                    nze=dd_count_nonzero((const U8*)ld.surface+last,n);
                    trace3("DDLOCK: sample nonzero START/MID/END",nz0,nzm,nze);
                    trace3("DDLOCK: sample total bytes / BPP / flags",span,ld.pixelformat[3],ld.flags);
                }
                /* Legacy DirectDraw 1 Unlock takes LPVOID, NULL means entire surface */
                hr=((DDSUnlockFn)unlockfn)((void*)obj,0);
                trace3("DDLOCK: Unlock hr / iface / index",(U32)hr,obj,i);
            }else g_dd_locks_failed++;
        }
        /* AddRef in the enum callback matched by this Release. */
        if(relfn) ((DDRefFn)relfn)((void*)obj);
        else if(vt && safe_read((const U8*)vt+2u*4u,&relfn,4) && relfn)
            ((DDRefFn)relfn)((void*)obj);
        g_dd_pick[i]=0;
    }
    trace3("DDLOCK: totals Lock OK / failure / snapshots",g_dd_locks_ok,g_dd_locks_failed,g_dd_enumerations);
}



static U32 g_tex_width,g_tex_height,g_tex_potw,g_tex_poth;
static U32 g_texture_source_green=5u;
static U32 g_reported_sizes[32],g_reported_size_count;
static U32 g_upload_errors,g_upload_read_errors;
static U32 g_gl_texture_name;
static U32 g_texture_uploaded_frame=0xFFFFFFFFu;
static U32 g_texture_upload_successes;
/* M2.29: separate OpenGL textures for different S3D surfaces, with per-frame
   source checks and content hashing. The game switches textures frequently,
   so the old bridge uploaded every texture on every switch. */
#define GL_TEX_CACHE_MAX 384u
typedef struct {
    U32 offset,w,h,format,alpha_mode;
    U32 name,hash,green_bits,pw,ph;
    U32 last_checked_frame,last_used_stamp;
    U32 initialized,filter43,stable52,last_reused52;
} GpuTextureEntry;
static GpuTextureEntry g_gpu_tex[GL_TEX_CACHE_MAX];
static U32 g_gpu_tex_count,g_gpu_tex_stamp;
static U32 g_gpu_tex_reused_same_frame,g_gpu_tex_reused_unchanged;
static U32 g_gpu_tex_updates,g_gpu_tex_new,g_gpu_tex_evictions;

static int g_gl_texture_api,g_use_texture;
/* M2.28: the game continues using its own Win32 message loop and WndProc.
   Our OpenGL window posts input messages to the original game window. */
static void *g_game_hwnd;
static U32 g_game_pid;
static U32 g_input_key_msgs,g_input_mouse_msgs,g_input_forward_fail;
static U32 g_input_focus_msgs,g_input_log_count;
/* M2.30: the preview's own WM_SIZE lParam gives the actual client size,
   avoiding DxWnd's virtualized GetClientRect result for the game HWND. */
static I32 g_preview_w=0,g_preview_h=0;
static I32 g_preview_vx=0,g_preview_vy=0,g_preview_vw=0,g_preview_vh=0;
static int g_preview_viewport_dirty=1;
static U32 g_preview_resize_count;
static I32 (STDCALL *p_AdjustWindowRectEx)(Rect32*,U32,I32,U32);
static void* (STDCALL *p_MonitorFromWindow)(void*,U32);
static I32 (STDCALL *p_GetMonitorInfoA)(void*,MonitorInfo41*);
static I32 (STDCALL *p_PostMessageA)(void*,U32,U32,I32);
static void* (STDCALL *p_GetActiveWindow)(void);
static I32 (STDCALL *p_EnumWindows)(void*,I32);
static U32 (STDCALL *p_GetWindowThreadProcessId)(void*,U32*);
static I32 (STDCALL *p_IsWindowVisible)(void*);
static I32 (STDCALL *p_GetWindowTextA)(void*,char*,I32);
static I32 (STDCALL *p_SetWindowTextA)(void*,const char*);
static U32 (STDCALL *p_GetCurrentProcessId)(void);
static I32 (STDCALL *p_DefWindowProcA)(void*,U32,U32,I32);
static U16 (STDCALL *p_RegisterClassA)(const WndClassA*);
static void* (STDCALL *p_CreateWindowExA)(U32,const char*,const char*,U32,I32,I32,I32,I32,void*,void*,void*,void*);
static int (STDCALL *p_DestroyWindow)(void*);
static void* (STDCALL *p_GetDC)(void*);
static I32 (STDCALL *p_ReleaseDC)(void*,void*);
static I32 (STDCALL *p_GetClientRect)(void*,Rect32*);
static I32 (STDCALL *p_ChoosePixelFormat)(void*,const PixelFormatDesc*);
static I32 (STDCALL *p_SetPixelFormat)(void*,I32,const PixelFormatDesc*);
static I32 (STDCALL *p_SwapBuffers)(void*);
static void* (STDCALL *p_wglCreateContext)(void*);
static I32 (STDCALL *p_wglMakeCurrent)(void*,void*);
static I32 (STDCALL *p_wglDeleteContext)(void*);
static void (STDCALL *p_glViewport)(I32,I32,I32,I32);
static void (STDCALL *p_glMatrixMode)(U32);
static void (STDCALL *p_glLoadIdentity)(void);
static void (STDCALL *p_glOrtho)(double,double,double,double,double,double);
static void (STDCALL *p_glClearColor)(float,float,float,float);
static void (STDCALL *p_glClear)(U32);
static void (STDCALL *p_glDisable)(U32);
static void (STDCALL *p_glAlphaFunc)(U32,float);
static void (STDCALL *p_glBlendFunc)(U32,U32);
static void (STDCALL *p_glBegin)(U32);
static void (STDCALL *p_glEnd)(void);
static void (STDCALL *p_glPushAttrib)(U32);
static void (STDCALL *p_glPopAttrib)(void);
static void (STDCALL *p_glVertex2f)(float,float);
static void (STDCALL *p_glColor3ub)(U8,U8,U8);
static void (STDCALL *p_glColor4ub)(U8,U8,U8,U8);
static void (STDCALL *p_glGenTextures)(I32,U32*);
static void (STDCALL *p_glBindTexture)(U32,U32);
static void (STDCALL *p_glTexParameteri)(U32,U32,I32);
static void (STDCALL *p_glTexImage2D)(U32,I32,I32,I32,I32,I32,U32,U32,const void*);
static void (STDCALL *p_glTexSubImage2D)(U32,I32,I32,I32,I32,I32,U32,U32,const void*);
static void (STDCALL *p_glTexCoord2f)(float,float);
static void (STDCALL *p_glEnable)(U32);
static void (STDCALL *p_glPixelStorei)(U32,I32);
static U32 (STDCALL *p_glGetError)(void);
static void (STDCALL *p_glDeleteTextures)(I32,const U32*);

static U32 gpu_texture_find(U32 offset,U32 w,U32 h,U32 fmt,U32 alpha_mode){
    U32 i;
    for(i=0;i<GL_TEX_CACHE_MAX;i++){
        GpuTextureEntry *c=&g_gpu_tex[i];
        if(c->name && c->initialized && c->offset==offset && c->w==w &&
           c->h==h && c->format==fmt && c->alpha_mode==alpha_mode)return i+1u;
    }
    return 0;
}
static U32 gpu_texture_hash_impl50(const U8 *data,U32 bytes){
    U32 i,hash=2166136261u;
    for(i=0;i<bytes;i++){hash^=data[i];hash*=16777619u;}
    return hash;
}
static U32 gpu_texture_hash(const U8 *data,U32 bytes){U64 t=prof50_now();U32 v=gpu_texture_hash_impl50(data,bytes);prof50_end(4,t);return v;}
static void gpu_texture_select(GpuTextureEntry *c){
    U64 t=prof50_now();
    g_gl_texture_name=c->name;
    g_tex_width=c->w;g_tex_height=c->h;
    g_tex_potw=c->pw;g_tex_poth=c->ph;
    c->last_used_stamp=++g_gpu_tex_stamp;
    {U64 tb=prof50_now();p_glBindTexture(GL_TEXTURE_2D,c->name);prof50_end(16,tb);}
    if(c->filter43!=g_filter43){
        I32 filter=g_filter43?GL_LINEAR:GL_NEAREST;
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,filter);
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,filter);
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,g_filter43==2u?GL_CLAMP_TO_EDGE:GL_CLAMP);
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,g_filter43==2u?GL_CLAMP_TO_EDGE:GL_CLAMP);
        c->filter43=g_filter43;
    }
    g_use_texture=1;
    prof50_end(11,t);
}
static GpuTextureEntry* gpu_texture_allocate(void){
    U32 i,idx=0,oldest=0xFFFFFFFFu;
    for(i=0;i<GL_TEX_CACHE_MAX;i++){
        if(!g_gpu_tex[i].name){idx=i;oldest=0;break;}
        if(g_gpu_tex[i].last_used_stamp<oldest){
            oldest=g_gpu_tex[i].last_used_stamp;idx=i;
        }
    }
    if(oldest!=0){g_gpu_tex_evictions++;}
    else g_gpu_tex_count++;
    g_gpu_tex[idx].initialized=0;
    if(!g_gpu_tex[idx].name)p_glGenTextures(1,&g_gpu_tex[idx].name);
    return g_gpu_tex[idx].name?&g_gpu_tex[idx]:0;
}

static void copybytes(void *dest, const void *src, U32 n) {
    U8 *d=(U8*)dest; const U8 *s=(const U8*)src;
    while(n--) *d++=*s++;
}
static U32 strlength(const char *s) { U32 n=0; while(s[n]) n++; return n; }
static int starts_with(const char *s,const char *prefix){
    while(*prefix){if(*s++!=*prefix++)return 0;}
    return 1;
}
static void trace(const char *s) {
    U32 written=0;
    static U32 late_diag_count=0;
    if(g_quiet49)return;
    if(g_log_lines++ > 4000u){
        /* Retain sparse stats after ordinary trace budget expires. */
        if(late_diag_count>=512u ||
           !(starts_with(s,"S3D: MAP32:") ||
             starts_with(s,"S3D: GPU32:") ||
             starts_with(s,"S3D: PRIM31:") ||
             starts_with(s,"S3D: TEST38:") ||
             starts_with(s,"S3D: PERF43:") ||
             starts_with(s,"S3D: PERF47:") ||
             starts_with(s,"S3D: PERF48:") ||
             starts_with(s,"S3D: PERF49:") ||
             starts_with(s,"S3D: PROF53:") ||
             starts_with(s,"S3D: FILTER43:")))return;
        late_diag_count++;
    }
    if(g_log && g_log != INVALID_HANDLE_VALUE) {
        WriteFile(g_log,s,strlength(s),&written,(void*)0);
        WriteFile(g_log,"\r\n",2,&written,(void*)0);
    }
    OutputDebugStringA(s);
}
static void append(char **p, const char *s) { while(*s) *(*p)++=*s++; }
static void hex(char **p,U32 v) {
    static const char h[]="0123456789ABCDEF";
    int i; append(p,"0x");
    for(i=7;i>=0;i--) *(*p)++=h[(v>>(i*4))&15];
}
static void trace3(const char *name,U32 a,U32 b,U32 c) {
    char line[160]; char *p=line;
    if(g_quiet49)return;
    append(&p,"S3D: "); append(&p,name); append(&p," ");
    hex(&p,a); append(&p," "); hex(&p,b); append(&p," "); hex(&p,c);
    *p=0; trace(line);
}
static void prof50_report(void){
    static const char *names[]={"PROF53: SetState ticks low/high/calls","PROF53: TriangleSet inclusive ticks low/high/calls","PROF53: texture update inclusive ticks low/high/calls","PROF53: map acquisition ticks low/high/calls","PROF53: texture hash ticks low/high/calls","PROF53: SYSTEM capture ticks low/high/calls","PROF53: SYSTEM draw ticks low/high/calls","PROF53: SwapBuffers ticks low/high/calls","PROF53: clear ticks low/high/calls","PROF53: texture disable ticks low/high/calls","PROF53: GPU lookup ticks low/high/calls","PROF53: texture select inclusive ticks low/high/calls","PROF53: direct read ticks low/high/calls","PROF53: nonzero scan ticks low/high/calls","PROF53: RGBA decode ticks low/high/calls","PROF53: upload inclusive ticks low/high/calls","PROF53: bind in select ticks low/high/calls","PROF53: raw capture ticks low/high/calls"};
    U64 end=prof50_now(),elapsed;U32 i;
    if(!end)return;
    if(!g_start50){prof50_reset();return;}
    if(++g_frames50<128u)return;
    elapsed=end-g_start50;
    trace3("PROF53: wall ticks low/high/frames",(U32)elapsed,(U32)(elapsed>>32),g_frames50);
    for(i=0;i<18;i++)trace3(names[i],(U32)g_ticks50[i],(U32)(g_ticks50[i]>>32),g_calls50[i]);
    trace3("PROF53: cache mode/skipped texture-frame checks/reuses",g_cache52_mode,g_cache52_skipped,g_cache52_reuses);
    trace3("PROF53: direct read success/failure/requested bytes",g_cache52_ok,g_cache52_fail,g_cache52_bytes);
    for(i=0;i<3;i++){
        static const char *size_names[]={"PROF53: direct read <=128 ticks low/high/calls","PROF53: direct read <=256 ticks low/high/calls","PROF53: direct read >256 ticks low/high/calls"};
        trace3(size_names[i],(U32)g_size_ticks53[i],(U32)(g_size_ticks53[i]>>32),g_size_calls53[i]);
    }
    prof50_reset();
}
static void log_surface(const char *what,const S3Surface *s) {
    if(g_quiet49)return;
    if(!s) { trace3(what,0,0,0); return; }
    trace3(what,s->sfOffset,s->sfWidth,s->sfHeight);
    trace3(" surface format / reserved0 / reserved1",s->sfFormat,s->reserved[0],s->reserved[1]);
}
static int safe_read(const void *address,void *dest,U32 bytes);

/* Callback receives existing DirectDraw surfaces. Select a few COM objects
   using AddRef; Lock/Unlock is performed after callback has returned. */
static I32 STDCALL dd_enum_callback(void *surface, DDSurfaceDesc1 *desc, void *ctx) {
    DDSurfaceDesc1 d;
    U32 vt=0, getdesc=0, bytes=0, read_ok=0, nonzero=0, i;
    (void)ctx;
    g_dd_callback_count++;
    if(!surface || !desc || !safe_read(desc,&d,sizeof(d)))return 1;
    if(d.size!=108u) return 1;
    /* If DxWnd supplied minimal callback fields, try the normal read-only
       GetSurfaceDesc method (vtable slot 22, offset 0x58). */
    if(d.surface==0u && safe_read(surface,&vt,4) && vt &&
       safe_read((void*)(vt+22u*4u),&getdesc,4) && getdesc) {
        DDSurfaceDesc1 current;
        copybytes(&current,&(DDSurfaceDesc1){0},sizeof(current));
        current.size=sizeof(current);
        if(((DDSGetDescFn)getdesc)(surface,&current)==0 && current.size==108u)
            d=current;
    }
    g_dd_total_seen++;
    /* Save a deliberately small, deterministic selection. Distinguish the
       two 512x384 classes by DDSCAPS_SYSTEMMEMORY, preserving vtable lifetime
       with AddRef until after EnumSurfaces returns. */
    {
        U32 n,ref=0;
        for(n=0;n<DD_PICK_N;n++){
            U32 want_sys=(n!=1u);
            U32 is_sys=((d.caps&0x800u)!=0u);
            if(!g_dd_pick[n] && d.width==g_dd_pick_dimensions[n][0] &&
               d.height==g_dd_pick_dimensions[n][1] && is_sys==want_sys &&
               safe_read(surface,&vt,4) && vt &&
               safe_read((const U8*)vt+4u,&ref,4) && ref){
                ((DDRefFn)ref)(surface);
                g_dd_pick[n]=(U32)surface;
                g_dd_pick_w[n]=d.width;g_dd_pick_h[n]=d.height;g_dd_pick_caps[n]=d.caps;
                break;
            }
        }
    }
    if(d.surface==g_dd_s3d_tex_offset && d.surface!=0)g_dd_exact_matches++;
    if(d.surface!=0u && d.surface!=g_dd_s3d_tex_offset &&
       ((d.surface > g_dd_s3d_tex_offset && d.surface-g_dd_s3d_tex_offset<=0x200000u) ||
        (g_dd_s3d_tex_offset > d.surface && g_dd_s3d_tex_offset-d.surface<=0x200000u)))
        g_dd_diff_matches++;
    if(!g_dd_log_remaining) return 1;
    g_dd_log_remaining--;
    trace3("DD: enum iface / width / height",(U32)surface,d.width,d.height);
    trace3("DD: enum lpSurface / pitch / caps",d.surface,d.pitch,d.caps);
    trace3("DD: enum flags / texture offset / delta",d.flags,g_dd_s3d_tex_offset,d.surface-g_dd_s3d_tex_offset);
    /* Sample at most 64 bytes of the reported lpSurface, when present. */
    if(d.surface >= 0x10000u && safe_read((void*)d.surface,g_tex_probe_buf,64u)) {
        read_ok=1;bytes=64u;
        for(i=0;i<bytes;i++)if(g_tex_probe_buf[i])nonzero++;
    }
    trace3("DD: enum sample nonzero / readable / bytes",nonzero,read_ok,bytes);
    return 1;
}
static void __attribute__((unused)) dd_enumerate_game_surfaces(void){
    void *ayapi;
    U32 dd=0,vt=0,method=0;
    I32 hr;
    if(g_dd_enumerating || g_dd_enumerations>=2)return;
    g_dd_enumerating=1;
    g_dd_enumerations++;
    ayapi=GetModuleHandleA("AYAPI.DLL");
    trace3("DD: AYAPI base / probe # / texture offset",(U32)ayapi,g_dd_enumerations,g_texture.sfOffset);
    if(!ayapi || !safe_read((const U8*)ayapi+0x1155Cu,&dd,4u) || !dd){
        trace("DD: AYAPI DirectDraw global unavailable");
        g_dd_enumerating=0;return;
    }
    trace3("DD: AYAPI IDirectDraw / globalRVA / texture",dd,0x1155Cu,g_texture.sfOffset);
    if(!safe_read((void*)dd,&vt,4) || !vt ||
       !safe_read((const U8*)vt+9u*4u,&method,4) || !method){
        trace("DD: DirectDraw EnumSurfaces vtable slot unavailable");
        g_dd_enumerating=0;return;
    }
    g_dd_callback_count=0;g_dd_log_remaining=12u; /* bound log: 316 surfaces */
    g_dd_exact_matches=0;g_dd_diff_matches=0;
    {U32 k;for(k=0;k<DD_PICK_N;k++)g_dd_pick[k]=0;}
    g_dd_s3d_tex_offset=g_texture.sfOffset;
    trace3("DD: ENTER EnumSurfaces dd/vtable/function",dd,vt,method);
    /* Flags ALL|DOESEXIST per original DDRAW.H, surface descriptor NULL. */
    hr=((DDEnumSurfacesFn)method)((void*)dd,0x11u,0,0,(void*)dd_enum_callback);
    trace3("DD: RETURN EnumSurfaces hr/callbacks/matches",(U32)hr,g_dd_callback_count,g_dd_exact_matches);
    trace3("DD: nearby surface pointers / total",g_dd_diff_matches,g_dd_total_seen,0);
    g_dd_enumerating=0;
    /* The callback has finished. Now perform selected Lock/Unlock operations. */
    dd_lock_selected_after_enumeration();
}


/* M2.32 mapping: bounded LRU COM references for S3D texture slots.
   Exact mapping requires a DirectDraw Lock() pointer == S3D sfOffset.
   If no exact match, an *explicitly heuristic* same-dimension SYSTEMMEMORY
   candidate is used to test whether we can display the game's sprite art.
   Heuristic matching has NO proof that a particular sprite belongs to a
   particular texture slot; diagnostic logging identifies those cases. */
#define MAP_MAX 512u
#define CAND_MAX 384u
#define MAP_SNAPSHOT_RETRY 128u
#define DD_CAPS_SYSTEMMEMORY 0x800u
#define DD_CAPS_PRIMARYSURFACE 0x200u
#define DD_CAPS_VIDEOMEMORY 0x4000u
static U32 g_map_n, g_tex_mapped_exact, g_tex_mapped_heuristic;
static U32 g_map_enum_invocations, g_map_enum_failures;
static U32 g_map_zero_skip, g_map_failed_lock;
static U32 g_map_bulk_reads, g_map_row_reads;
static U32 g_map_used_stamp,g_map_evictions,g_map_stale_dropped;
static U32 g_map_no_source_total;
typedef struct {U32 offset,w,h,iface,kind,green_bits,used_stamp,pitch;} TextureMap;
static TextureMap g_maps[MAP_MAX];
static U32 g_candidates[CAND_MAX],g_candidate_caps[CAND_MAX],g_candidate_n;
static U32 g_seek_w,g_seek_h;
static U32 g_last_find_off,g_last_find_w,g_last_find_h,g_last_find_tri;
static int g_map_enum_busy;

static int map_used(U32 iface) {
    U32 i;
    for(i=0;i<g_map_n;i++)if(g_maps[i].iface==iface)return 1;
    return 0;
}
static void candidate_release(U32 obj){
    U32 vt=0, fn=0;
    if(obj && safe_read((void*)obj,&vt,4u) && vt &&
       safe_read((void*)(vt+2u*4u),&fn,4u) && fn)
        ((DDRefFn)fn)((void*)obj);
}
static I32 STDCALL map_enum_callback(void *surface,DDSurfaceDesc1 *desc,void *ctx){
    DDSurfaceDesc1 d;U32 vt=0,addref=0;
    (void)ctx;
    if(g_candidate_n>=CAND_MAX || !surface || !desc ||
       !safe_read(desc,&d,sizeof(d)) || d.size!=sizeof(d) ||
       d.width!=g_seek_w || d.height!=g_seek_h ||
       d.pixelformat[3]!=16u || (d.caps&DD_CAPS_PRIMARYSURFACE))return 1;
    if(!safe_read(surface,&vt,4u)||!vt||
       !safe_read((void*)(vt+1u*4u),&addref,4u)||!addref)return 1;
    ((DDRefFn)addref)(surface);
    g_candidates[g_candidate_n]=(U32)surface;
    g_candidate_caps[g_candidate_n]=d.caps;
    g_candidate_n++;
    return 1;
}
static int map_copy_locked(U32 iface,U32 w,U32 h,U32 sf_offset,
                           U32 *green_bits,U32 *locked_addr,U32 *nonzero_out){
    U32 vt=0,lockfn=0,unlockfn=0,bytes_per_row=w*2u,r;
    DDSurfaceDesc1 ld;I32 hr;int ok=1;
    U32 nz=0,i;
    if(!iface || !safe_read((void*)iface,&vt,4u)||!vt||
       !safe_read((void*)(vt+25u*4u),&lockfn,4u)||!lockfn||
       !safe_read((void*)(vt+32u*4u),&unlockfn,4u)||!unlockfn) return 0;
    copybytes(&ld,&(DDSurfaceDesc1){0},sizeof(ld));ld.size=sizeof(ld);
    hr=((DDSLockFn)lockfn)((void*)iface,0,&ld,0,0);
    if(hr!=0){if(g_map_failed_lock++<12u)trace3("MAP: Lock failed iface/hr/s3d",iface,(U32)hr,sf_offset);return 0;}
    if(ld.surface<0x10000u || ld.width!=w || ld.height!=h ||
       ld.pixelformat[3]!=16u || ld.pitch<bytes_per_row ||
       ld.pitch>65536u || w*h*2u>sizeof(g_texture_raw))ok=0;
    if(ok){
        /* DxWnd reports tightly packed 16-bit surfaces for the game's textures.
           A single ReadProcessMemory for the entire allocation avoids up to
           hundreds of per-row syscalls per candidate. Preserve the prior
           row-by-row path for surfaces whose pitch includes padding. */
        if(ld.pitch==bytes_per_row){
            g_map_bulk_reads++;
            if(g_map_bulk_reads<=3u)
                trace3("MAP: BULK_COPY bytes/pitch/count",bytes_per_row*h,ld.pitch,g_map_bulk_reads);
            ok=safe_read((const void*)ld.surface,g_texture_raw,bytes_per_row*h);
        } else {
            g_map_row_reads++;
            if(g_map_row_reads<=3u)
                trace3("MAP: ROW_COPY width/pitch/count",w,ld.pitch,g_map_row_reads);
            /* Read only through the last row's last visible byte. The
               descriptor is locked; validate size and address before batching. */
            U32 span=0;int batched=0;
            if(g_pitch48_on && h>1u && h<=TEXTURE_MAX && w<=TEXTURE_MAX){
                span=(h-1u)*ld.pitch+bytes_per_row;
                if(span<=sizeof(g_pitch48_stage) && span<=0xFFFFFFFFu-ld.surface){
                    if(safe_read((const void*)ld.surface,g_pitch48_stage,span)){
                        for(r=0;r<h;r++)copybytes(g_texture_raw+r*bytes_per_row,
                              g_pitch48_stage+r*ld.pitch,bytes_per_row);
                        batched=1;g_pitch48_batches++;g_pitch48_saved+=h-1u;
                    }else g_pitch48_failed++;
                }
            }
            if(!batched)for(r=0;r<h;r++){
                if(!safe_read((const U8*)ld.surface+r*ld.pitch,
                              g_texture_raw+r*bytes_per_row,bytes_per_row)){
                    ok=0;break;
                }
            }
        }
        if(ok){
            for(i=0;i<w*h*2u;i++)if(g_texture_raw[i])nz++;
            *green_bits=(ld.pixelformat[5]==0x7E0u)?6u:5u;
            *locked_addr=ld.surface;
            *nonzero_out=nz;
        }
    }
    hr=((DDSUnlockFn)unlockfn)((void*)iface,0);
    if(hr!=0){if(g_map_failed_lock++<12u)trace3("MAP: Unlock failed iface/hr/s3d",iface,(U32)hr,sf_offset);ok=0;}
    if(ok)g_map_last_pitch=ld.pitch;
    return ok;
}
static U32 map_lookup(U32 offset,U32 w,U32 h){
    U32 i;
    for(i=0;i<g_map_n;i++)if(g_maps[i].offset==offset && g_maps[i].w==w && g_maps[i].h==h){
        g_maps[i].used_stamp=++g_map_used_stamp;
        return i+1u;
    }
    return 0;
}
/* Called only if the existing S3D address is empty. Enumeration isn't called
   on every primitive; the source is retained via AddRef once selected. */
static int map_find_and_copy_impl50(U32 offset,U32 w,U32 h,U32 *green_bits,U32 *mapped_kind,int exact_only){
    U32 i,dd=0,vt=0,fn=0,mapped_index;
    void *ayapi;
    I32 hr;
    U32 exact_obj=0,heur_obj=0,exact_green=0;
    U32 exact_nz=0,chosen=0,kind=0;
    int have_exact=0,have_heur=0;
    mapped_index=map_lookup(offset,w,h);
    if(mapped_index && (!exact_only || g_maps[mapped_index-1u].kind==1u)){
        TextureMap *m=&g_maps[mapped_index-1u];
        U32 src=0,nz=0,gb=0;
        int locked=map_copy_locked(m->iface,w,h,offset,&gb,&src,&nz);
        if(locked && nz && (m->kind!=1u || src==offset)){
            m->pitch=g_map_last_pitch;
            *green_bits=gb;*mapped_kind=m->kind;
            return 1;
        }
        if(locked && (m->kind!=1u || src==offset)){
            /* The game may genuinely clear a texture temporarily; don't
               remap a live surface on a single empty read. */
            return 0;
        }
        /* A held COM pointer may no longer have a valid Lock implementation.
           Drop that mapping; enumeration below can discover a replacement. */
        candidate_release(m->iface);
        g_map_n--;
        g_maps[mapped_index-1u]=g_maps[g_map_n];
        g_map_stale_dropped++;
        if(g_map_stale_dropped<=8u)
            trace3("MAP32: stale entry offset/stale/active",offset,g_map_stale_dropped,g_map_n);
    }
    if(g_map_enum_busy)return 0;
    if(offset==g_last_find_off && w==g_last_find_w && h==g_last_find_h &&
       g_tri_calls-g_last_find_tri<MAP_SNAPSHOT_RETRY)return 0;
    g_last_find_off=offset;g_last_find_w=w;g_last_find_h=h;g_last_find_tri=g_tri_calls;
    g_map_enum_busy=1;
    ayapi=GetModuleHandleA("AYAPI.DLL");
    if(!ayapi || !safe_read((const U8*)ayapi+0x1155Cu,&dd,4u) || !dd ||
       !safe_read((void*)dd,&vt,4u)||!vt||
       !safe_read((const U8*)vt+9u*4u,&fn,4u)||!fn){
        g_map_enum_busy=0;return 0;
    }
    g_seek_w=w;g_seek_h=h;g_candidate_n=0;
    g_map_enum_invocations++;
    hr=((DDEnumSurfacesFn)fn)((void*)dd,0x11u,0,0,(void*)map_enum_callback);
    if(hr!=0){if(g_map_enum_failures++<12u)trace3("MAP: EnumSurfaces failed hr/w/h",(U32)hr,w,h);}
    trace3("MAP: discovered candidate count/w/h",g_candidate_n,w,h);
    /* Search exact pointer mapping first, and a system-memory sprite fallback
       separately. Locking candidate objects can materialize DxWnd video data. */
    for(i=0;i<g_candidate_n;i++){
        U32 obj=g_candidates[i],gb=0,addr=0,nz=0;
        if(!obj)continue;
        /* Existing mapped sources stay reserved for their original texture slot.
           An exact address match is still accepted even if already mapped. */
        if(!map_copy_locked(obj,w,h,offset,&gb,&addr,&nz))continue;
        if(addr==offset){
            exact_obj=obj;exact_green=gb;exact_nz=nz;
            have_exact=1;break;
        }
        if(!have_heur && nz && (g_candidate_caps[i]&DD_CAPS_SYSTEMMEMORY) && !map_used(obj)){
            heur_obj=obj;
            have_heur=1;
        }
    }
    if(have_exact && exact_nz){chosen=exact_obj;kind=1u;*green_bits=exact_green;}
    else if(have_heur && !exact_only){chosen=heur_obj;kind=2u;}
    if(chosen){
        U32 addr=0,nz=0,gb=0;
        /* Copy the chosen source again: the candidate loop above overwrites
           g_texture_raw while examining other surfaces. */
        if(map_copy_locked(chosen,w,h,offset,&gb,&addr,&nz) && nz && (kind!=1u || addr==offset)){
            *green_bits=gb;
            *mapped_kind=kind;
            U32 slot;
            if(g_map_n<MAP_MAX){
                slot=g_map_n++;
            }else{
                U32 j,oldest_stamp=0xFFFFFFFFu;
                slot=0;
                for(j=0;j<g_map_n;j++)if(g_maps[j].used_stamp<oldest_stamp){
                    oldest_stamp=g_maps[j].used_stamp;slot=j;
                }
                /* Retained AddRef means the old source could otherwise live
                   for the entire race. Release on eviction, then reuse slot. */
                candidate_release(g_maps[slot].iface);
                g_map_evictions++;
                if(g_map_evictions<=4u || g_map_evictions%128u==0u)
                    trace3("MAP32: LRU eviction count/slot/offset",g_map_evictions,slot,offset);
            }
            g_maps[slot].offset=offset;g_maps[slot].w=w;g_maps[slot].h=h;
            g_maps[slot].iface=chosen;g_maps[slot].kind=kind;
            g_maps[slot].green_bits=gb;
            g_maps[slot].pitch=g_map_last_pitch;
            g_maps[slot].used_stamp=++g_map_used_stamp;
            if(kind==1u)g_tex_mapped_exact++;else g_tex_mapped_heuristic++;
            trace3(kind==1u ? "MAP: EXACT s3d/pointer/nonzero" : "MAP: HEURISTIC s3d/pointer/nonzero",offset,addr,nz);
        }else chosen=0;
    }
    for(i=0;i<g_candidate_n;i++){
        if(g_candidates[i]!=chosen)candidate_release(g_candidates[i]);
        g_candidates[i]=0;
    }
    g_candidate_n=0;g_map_enum_busy=0;
    if(g_map_n && (g_map_n%64u)==0u && chosen)
        trace3("MAP: cache progress mapped/exact/heuristic",g_map_n,g_tex_mapped_exact,g_tex_mapped_heuristic);
    return chosen!=0;
}
static int map_find_and_copy(U32 offset,U32 w,U32 h,U32 *green_bits,U32 *mapped_kind,int exact_only){U64 t=prof50_now();int v=map_find_and_copy_impl50(offset,w,h,green_bits,mapped_kind,exact_only);prof50_end(3,t);return v;}
static void map_release_all(void){
    U32 i;
    for(i=0;i<g_map_n;i++)candidate_release(g_maps[i].iface);
    g_map_n=0;
}

static U32 s3_set_state_impl50(void *table,U32 key,U32 value) {
    (void)table;
    {static U32 seen=0;seen++;
     if(seen<=128u || (seen%1024u)==0u || (key==S3DTK_TEXTUREACTIVE && seen<=800u))
         trace3("SetState key/value",key,value,0);}
    if(key==S3DTK_ALPHABLENDING && g_states[S3DTK_ALPHABLENDING]!=value){
        /* Alpha decoding was previously baked into our one GL texture.  When
           S3D changes its alpha mode, force a re-decode even within a frame. */
        g_alpha_mode_changes++;
        g_texture_uploaded_frame=0xFFFFFFFFu;
        if(g_alpha_mode_changes<=24u)trace3("ALPHA: state change old/new/frame",
            g_states[S3DTK_ALPHABLENDING],value,g_preview_frames);
    }
    if(key<MAX_STATES) g_states[key]=value;
    if(key==S3DTK_DRAWSURFACE && value) { copybytes(&g_draw,(void*)value,sizeof(g_draw)); g_have_draw=1; log_surface(" draw surface",&g_draw); }
    if(key==S3DTK_DISPLAYSURFACE && value) { copybytes(&g_display,(void*)value,sizeof(g_display)); g_have_display=1; log_surface(" display surface",&g_display); }
    if(key==S3DTK_TEXTUREACTIVE && value) {
        S3Surface next;
        if(safe_read((void*)value,&next,sizeof(next))){
            if(!g_have_texture || next.sfOffset!=g_texture.sfOffset ||
               next.sfWidth!=g_texture.sfWidth || next.sfHeight!=g_texture.sfHeight ||
               next.sfFormat!=g_texture.sfFormat)
                g_texture_uploaded_frame=0xFFFFFFFFu;
            g_texture=next;g_have_texture=1;
            if(g_tri_calls<1024u)log_surface(" texture surface",&g_texture);
        }
    }
    return S3D_OK;
}
static U32 s3_set_state(void *table,U32 key,U32 value){U64 t=prof50_now();U32 v=s3_set_state_impl50(table,key,value);prof50_end(0,t);return v;}
static U32 s3_get_state(void *table,U32 key,U32 out_value) {
    U32 result=0;
    (void)table; trace3("GetState key/out",key,out_value,0);
    if(!out_value) return 0;
    if(key==S3DTK_DRAWSURFACE && g_have_draw) { copybytes((void*)out_value,&g_draw,sizeof(g_draw)); return S3D_OK; }
    if(key==S3DTK_DISPLAYSURFACE && g_have_display) { copybytes((void*)out_value,&g_display,sizeof(g_display)); return S3D_OK; }
    if(key==S3DTK_TEXTUREACTIVE && g_have_texture) { copybytes((void*)out_value,&g_texture,sizeof(g_texture)); return S3D_OK; }
    if(key==S3DTK_VERSION) result=0x206u;
    else if(key==S3DTK_GRAPHICS_ENGINE_IDLE || key==S3DTK_DISPLAYADDRESSUPDATED) result=1;
    else if(key<MAX_STATES) result=g_states[key];
    *(U32*)out_value=result;
    return S3D_OK;
}
/* Guarded reads: an invalid guessed layout must not crash the process. */
static int safe_read(const void *ptr, void *dst, U32 n) {
    U32 got=0;
    if (!ptr || !n) return 0;
    g_reads43++;g_readbytes43+=n;
    if (!ReadProcessMemory((void*)-1,ptr,dst,n,&got)) return 0;
    return got==n;
}

static void* proc(void *module,const char *name){return module?GetProcAddress(module,name):(void*)0;}
/* Keep diagnostics deterministic and low volume; never interfere with the
   game's messages if no original HWND could be found. */
static int title_has_derby(const char *s) {
    const char *needle="Destruction Derby";
    U32 i,j;
    for(i=0;s[i];i++){
        for(j=0;needle[j] && s[i+j];j++){
            char a=s[i+j],b=needle[j];
            if(a>='A'&&a<='Z')a=(char)(a+32);
            if(b>='A'&&b<='Z')b=(char)(b+32);
            if(a!=b)break;
        }
        if(!needle[j])return 1;
    }
    return 0;
}
static I32 STDCALL game_hwnd_enum(void *hwnd,I32 unused){
    U32 pid=0;
    char name[96];
    (void)unused;
    if(!p_GetWindowThreadProcessId || !hwnd || hwnd==g_preview_window)return 1;
    p_GetWindowThreadProcessId(hwnd,&pid);
    if(pid!=g_game_pid || (p_IsWindowVisible && !p_IsWindowVisible(hwnd)))return 1;
    if(!g_game_hwnd)g_game_hwnd=hwnd;
    if(p_GetWindowTextA){
        name[0]=0;
        p_GetWindowTextA(hwnd,name,(I32)sizeof(name));
        name[sizeof(name)-1]=0;
        if(title_has_derby(name)){
            g_game_hwnd=hwnd;
            trace("INPUT28: game window identified by title");
            return 0;
        }
    }
    return 1;
}
static void input_find_game_window(void){
    U32 pid=0;
    void *active=0;
    if(p_GetCurrentProcessId)g_game_pid=p_GetCurrentProcessId();
    if(p_GetActiveWindow)active=p_GetActiveWindow();
    if(active && p_GetWindowThreadProcessId){
        p_GetWindowThreadProcessId(active,&pid);
        if(pid==g_game_pid && active!=g_preview_window)g_game_hwnd=active;
    }
    trace3("INPUT28: process / active / accepted",g_game_pid,(U32)active,(U32)g_game_hwnd);
    /* Enumerate before opening our own window. A named game window outranks
       any temporary active window belonging to this process. */
    if(p_EnumWindows)p_EnumWindows((void*)game_hwnd_enum,0);
    trace3("INPUT28: chosen original game HWND",(U32)g_game_hwnd,0,0);
}
static void preview_apply_viewport(void){
    I32 w=g_preview_w,h=g_preview_h,vw,vh,vx,vy;
    if(!g_gl_ready || !g_preview_viewport_dirty || !p_glViewport)return;
    if(w<1 || h<1)return;
    /* Preserve the game's 4:3 picture in the real client rectangle.
       The OpenGL projection remains the native 512x384 game coordinates. */
    vw=w;vh=h;
    if(w*3>h*4)vw=h*4/3;
    else if(w*3<h*4)vh=w*3/4;
    if(vw<1)vw=1;
    if(vh<1)vh=1;
    vx=(w-vw)/2;vy=(h-vh)/2;
    g_preview_vx=vx;g_preview_vy=vy;
    g_preview_vw=vw;g_preview_vh=vh;
    p_glViewport(vx,vy,vw,vh);
    g_preview_viewport_dirty=0;
    if(g_preview_resize_count<40u){
        trace3("WINDOW30: actual client w/h/resize",(U32)w,(U32)h,g_preview_resize_count);
        trace3("WINDOW30: viewport left/bottom/width",(U32)vx,(U32)vy,(U32)vw);
        trace3("WINDOW30: viewport height/game w/h",(U32)vh,512,384);
    }
}
static I32 input_mouse_scaled(I32 lp) {
    I32 w=g_preview_w>0?g_preview_w:640,h=g_preview_h>0?g_preview_h:480;
    I32 vx=g_preview_vx, vy=g_preview_vy;
    I32 vw=g_preview_vw>0?g_preview_vw:w;
    I32 vh=g_preview_vh>0?g_preview_vh:h;
    I32 x=(I32)(short)(lp&0xFFFF),y=(I32)(short)((U32)lp>>16);
    /* WM mouse coordinates have top-left origin; GL viewport uses bottom-left. */
    if(vw>0)x=(I32)((x-vx)*512/vw);
    if(vh>0)y=(I32)((y-(h-(vy+vh)))*384/vh);
    if(x<0)x=0;else if(x>511)x=511;
    if(y<0)y=0;else if(y>383)y=383;
    return (I32)((((U32)y&0xFFFFu)<<16)|((U32)x&0xFFFFu));
}
static void test37_title(void *h){
    char title[256];char *p=title;
    append(&p,"Destruction Derby - M2.53 | F6 alpha: ");
    append(&p,g_test37_alpha==0u?"base":g_test37_alpha==1u?"source off":g_test37_alpha==2u?"all off":g_test37_alpha==3u?"opaque off":g_test37_alpha==4u?"lit off":"unlit off");
    append(&p," | F7 RGB: ");
    append(&p,g_test37_rgb==0u?"white":g_test37_rgb==1u?"type 10":g_test37_rgb==2u?"type 08":"all");
    append(&p,g_filter43==2u?" | F8: linear edge":g_filter43?" | F8: linear":" | F8: nearest");
    append(&p,g_fps47_on?" | F9 FPS: on":" | F9 FPS: off");
    append(&p,g_bulk47_on?" | F10 bulk: on":" | F10 bulk: off");
    append(&p,g_pitch48_on?" | F11 pitch: on":" | F11 pitch: off");
    append(&p,g_quiet49?" | F12 trace: off":" | F12 trace: on");
    append(&p,g_cache52_mode==4u?" | F5 cache: L8":g_cache52_mode==3u?" | F5 cache: L4":g_cache52_mode==2u?" | F5 cache: C8":g_cache52_mode==1u?" | F5 cache: C4":" | F5 cache: strict");
    *p=0;if(p_SetWindowTextA)p_SetWindowTextA(h,title);
}
static I32 STDCALL preview_wndproc(void *h,U32 msg,U32 wp,I32 lp){
    if(msg==WM_SIZE){
        I32 w=(I32)((U32)lp&0xFFFFu);
        I32 ht=(I32)(((U32)lp>>16)&0xFFFFu);
        if(w>0 && ht>0 && wp!=SIZE_MINIMIZED &&
           (g_preview_w!=w || g_preview_h!=ht)){
            g_preview_w=w;g_preview_h=ht;
            g_preview_resize_count++;
            g_preview_viewport_dirty=1;
            if(g_preview_resize_count<=8u)
                trace3("WINDOW30: WM_SIZE w/h/count",(U32)w,(U32)ht,g_preview_resize_count);
        }
    }
    if(msg==WM_SETFOCUS || msg==WM_KILLFOCUS || msg==WM_ACTIVATE){
        g_input_focus_msgs++;
        if(g_input_log_count<80){
            trace3("INPUT28: focus msg / wParam / main",msg,wp,(U32)g_game_hwnd);
            g_input_log_count++;
        }
    }
    /* Consume both keydown and keyup; never relay diagnostic keys to game. */
    if((msg==0x0100u || msg==0x0101u || msg==0x0104u || msg==0x0105u) &&
       (wp>=0x74u && wp<=0x7Bu)){
        if((msg==0x0100u || msg==0x0104u) && !((U32)lp&0x40000000u)){
            if(wp==0x74u){g_cache52_mode=(g_cache52_mode+1u)%5u;g_texture_uploaded_frame=0xFFFFFFFFu;
                trace3("PROF53: cache mode changed/frame",g_cache52_mode,g_preview_frames,0);prof50_reset();}
            else if(wp==0x75u)g_test37_alpha=(g_test37_alpha+1u)%6u;
            else if(wp==0x76u)g_test37_rgb=(g_test37_rgb+1u)%4u;
            else if(wp==0x77u){g_filter43=(g_filter43+1u)%3u;g_texture_uploaded_frame=0xFFFFFFFFu;
                  trace3("FILTER43: mode/frame",g_filter43,g_preview_frames,0);}
            else if(wp==0x78u){g_fps47_on=!g_fps47_on;g_fps47_count=0;g_fps47_valid=0;
                trace3("PERF47: FPS overlay/frame",g_fps47_on,g_preview_frames,0);}
            else if(wp==0x79u){g_bulk47_on=!g_bulk47_on;trace3("PERF47: bulk mode/frame",g_bulk47_on,g_preview_frames,0);}
            else if(wp==0x7Au){g_pitch48_on=!g_pitch48_on;trace3("PERF48: pitch mode/frame",g_pitch48_on,g_preview_frames,0);}
            else {
                if(!g_quiet49){trace3("PERF49: trace off/frame",0,g_preview_frames,0);g_quiet49=1;}
                else {g_quiet49=0;trace3("PERF49: trace on/frame",1,g_preview_frames,0);}
                prof50_reset();
            }
            test37_title(h);
            trace3("TEST38: alpha/rgb/frame",g_test37_alpha,g_test37_rgb,g_preview_frames);
        }
        return 0;
    }
    if((msg>=WM_KEYFIRST && msg<=WM_KEYLAST) ||
       (msg>=WM_MOUSEMOVE && msg<=WM_MBUTTONDBLCLK)){
        I32 sendlp=lp,ok=0;
        if(msg>=WM_KEYFIRST&&msg<=WM_KEYLAST)g_input_key_msgs++;
        else {
            g_input_mouse_msgs++;
            sendlp=input_mouse_scaled(lp);
        }
        if(g_game_hwnd && g_game_hwnd!=h && p_PostMessageA)
            ok=p_PostMessageA(g_game_hwnd,msg,wp,sendlp);
        if(!ok)g_input_forward_fail++;
        if(g_input_log_count<80 && (msg!=WM_MOUSEMOVE || g_input_mouse_msgs<=4)){
            trace3("INPUT28: relay msg / wParam / posted",msg,wp,(U32)ok);
            g_input_log_count++;
        }
        /* Keyboard & mouse messages need no processing by the GL preview. */
        return 0;
    }
    return p_DefWindowProcA?p_DefWindowProcA(h,msg,wp,lp):0;
}
static int gl_load(void){
    g_user32=LoadLibraryA("user32.dll");
    g_gdi32=LoadLibraryA("gdi32.dll");
    g_opengl32=LoadLibraryA("opengl32.dll");
    if(!g_user32||!g_gdi32||!g_opengl32){trace("GL: ERROR could not load user32/gdi32/opengl32"); return 0;}
#define SYM(lib,fn) p_##fn=(void*)proc(lib,#fn)
    SYM(g_user32,DefWindowProcA);SYM(g_user32,RegisterClassA);
    SYM(g_user32,CreateWindowExA);SYM(g_user32,DestroyWindow);
    SYM(g_user32,PostMessageA);SYM(g_user32,GetActiveWindow);
    SYM(g_user32,EnumWindows);SYM(g_user32,GetWindowThreadProcessId);
    SYM(g_user32,IsWindowVisible);SYM(g_user32,GetWindowTextA);SYM(g_user32,SetWindowTextA);
    p_GetCurrentProcessId=(void*)proc(GetModuleHandleA("kernel32.dll"),"GetCurrentProcessId");
    SYM(g_user32,GetDC);SYM(g_user32,ReleaseDC);SYM(g_user32,GetClientRect);
    SYM(g_user32,AdjustWindowRectEx);
    SYM(g_user32,MonitorFromWindow);SYM(g_user32,GetMonitorInfoA);
    SYM(g_user32,EnumDisplaySettingsW);SYM(g_user32,ChangeDisplaySettingsExW);
    SYM(g_gdi32,ChoosePixelFormat);SYM(g_gdi32,SetPixelFormat);SYM(g_gdi32,SwapBuffers);
    SYM(g_opengl32,wglCreateContext);SYM(g_opengl32,wglMakeCurrent);SYM(g_opengl32,wglDeleteContext);
    SYM(g_opengl32,glViewport);SYM(g_opengl32,glMatrixMode);SYM(g_opengl32,glLoadIdentity);
    SYM(g_opengl32,glOrtho);SYM(g_opengl32,glClearColor);SYM(g_opengl32,glClear);SYM(g_opengl32,glDisable);SYM(g_opengl32,glAlphaFunc);SYM(g_opengl32,glBlendFunc);
    SYM(g_opengl32,glBegin);SYM(g_opengl32,glEnd);SYM(g_opengl32,glVertex2f);SYM(g_opengl32,glColor3ub);SYM(g_opengl32,glColor4ub);
    SYM(g_opengl32,glGenTextures);SYM(g_opengl32,glBindTexture);
    SYM(g_opengl32,glTexParameteri);SYM(g_opengl32,glTexImage2D);SYM(g_opengl32,glTexSubImage2D);
    SYM(g_opengl32,glTexCoord2f);SYM(g_opengl32,glEnable);
    SYM(g_opengl32,glPixelStorei);SYM(g_opengl32,glGetError);
    SYM(g_opengl32,glDeleteTextures);
    SYM(g_opengl32,glPushAttrib);SYM(g_opengl32,glPopAttrib);
#undef SYM
    if(!p_DefWindowProcA || !p_RegisterClassA || !p_CreateWindowExA || !p_GetDC ||
        !p_ChoosePixelFormat || !p_SetPixelFormat || !p_SwapBuffers || !p_wglCreateContext ||
        !p_wglMakeCurrent || !p_glViewport || !p_glMatrixMode || !p_glLoadIdentity ||
        !p_glOrtho || !p_glClearColor || !p_glClear || !p_glBegin || !p_glEnd ||
        !p_glVertex2f || !p_glColor3ub || !p_glColor4ub || !p_glAlphaFunc || !p_glBlendFunc){trace("GL: ERROR missing required API");return 0;}
    g_gl_texture_api=(p_glGenTextures && p_glBindTexture && p_glTexParameteri &&
        p_glTexImage2D && p_glTexCoord2f && p_glEnable && p_glPixelStorei);
    trace(g_gl_texture_api?"GL: OpenGL 1.1 with texture API available":"GL: OpenGL texture API unavailable; debug colours only");
    return 1;
}
/* Traditional WGL fullscreen uses a temporary display-mode request followed
   by a popup window. This does not guarantee exclusive scanout on modern Windows.
   First test only the enumerated native current primary-display mode, so a
   successful request never intentionally changes the desktop dimensions. */
static int exclusive42_begin(void){
    DisplayMode42 target, after;
    I32 r;
    if(!p_EnumDisplaySettingsW || !p_ChangeDisplaySettingsExW){trace("EXCLUSIVE42: API unavailable; using borderless");return 0;}
    copybytes(&g_display42_original,&(DisplayMode42){0},sizeof(g_display42_original));
    g_display42_original.size=sizeof(g_display42_original);
    if(!p_EnumDisplaySettingsW(0,0xFFFFFFFFu,&g_display42_original)){
        trace("EXCLUSIVE42: current display enumeration failed; using borderless");return 0;
    }
    trace3("EXCLUSIVE42: current width/height/bpp",g_display42_original.width,g_display42_original.height,g_display42_original.bitsPerPel);
    trace3("EXCLUSIVE42: current refresh/fields/extra",g_display42_original.frequency,g_display42_original.fields,g_display42_original.driverExtra);
    /* Reject suspicious emulated game resolutions and non-desktop modes. */
    if(g_display42_original.width<800 || g_display42_original.height<600 || g_display42_original.bitsPerPel<32 || g_display42_original.driverExtra){
        trace("EXCLUSIVE42: unsafe or virtualized current mode; using borderless");return 0;
    }
    copybytes(&target,&g_display42_original,sizeof(target));
    target.fields=0x00180000u|0x00040000u; /* DM_PELSWIDTH | DM_PELSHEIGHT | DM_BITSPERPEL */
    if(target.frequency>1 && (g_display42_original.fields&0x00400000u))target.fields|=0x00400000u;
    r=p_ChangeDisplaySettingsExW(0,&target,0,2u,0); /* CDS_TEST */
    trace3("EXCLUSIVE42: CDS_TEST result",(U32)r,target.width,target.height);
    if(r!=0){trace("EXCLUSIVE42: test failed; using borderless");return 0;}
    r=p_ChangeDisplaySettingsExW(0,&target,0,0x40000004u,0); /* CDS_FULLSCREEN | CDS_RESET */
    trace3("EXCLUSIVE42: CDS_FULLSCREEN result",(U32)r,target.width,target.height);
    if(r!=0){trace("EXCLUSIVE42: mode request failed; using borderless");return 0;}
    g_display42_active=1;
    copybytes(&after,&(DisplayMode42){0},sizeof(after));after.size=sizeof(after);
    if(p_EnumDisplaySettingsW(0,0xFFFFFFFFu,&after))
        trace3("EXCLUSIVE42: readback width/height/bpp",after.width,after.height,after.bitsPerPel);
    return 1;
}
static void exclusive42_end(void){
    DisplayMode42 restore; I32 r;
    if(!g_display42_active || !p_ChangeDisplaySettingsExW)return;
    copybytes(&restore,&g_display42_original,sizeof(restore));
    restore.fields=0x00180000u|0x00040000u;
    if(restore.frequency>1 && (g_display42_original.fields&0x00400000u))restore.fields|=0x00400000u;
    g_display42_active=0;
    r=p_ChangeDisplaySettingsExW(0,&restore,0,0,0);
    trace3("EXCLUSIVE42: restore result",(U32)r,restore.width,restore.height);
}
/* Numeric width, fullscreen (0), exclusive (-1). */
static I32 requested_width41(void){
    void *f; U32 n=0,i=0,v=0,digits=0; char buf[32];
    I32 (STDCALL *read_file)(void*,void*,U32,U32*,void*);
    read_file=(void*)GetProcAddress(GetModuleHandleA("kernel32.dll"),"ReadFile");
    if(!read_file)return 640;
    f=CreateFileA("s3d_resolution.txt",0x80000000u,FILE_SHARE_READ,0,3u,FILE_ATTRIBUTE_NORMAL,0);
    if(!f || f==INVALID_HANDLE_VALUE)return 640;
    if(!read_file(f,buf,sizeof(buf),&n,0)){CloseHandle(f);return 640;}
    CloseHandle(f);
    if(n==sizeof(buf))return 640;
    while(i<n && (buf[i]==' ' || buf[i]=='\t' || buf[i]=='\r' || buf[i]=='\n'))i++;
    if(n-i>=9u){
        const char *word="exclusive"; U32 j=0,k;
        while(j<9u && buf[i+j]==word[j])j++;
        if(j==9u){
            k=i+j;
            while(k<n && (buf[k]==' ' || buf[k]=='\t' || buf[k]=='\r' || buf[k]=='\n'))k++;
            if(k==n)return -1;
        }
    }
    if(n-i>=10u){
        const char *word="fullscreen"; U32 j=0,k;
        while(j<10u && buf[i+j]==word[j])j++;
        if(j==10u){
            k=i+j;
            while(k<n && (buf[k]==' ' || buf[k]=='\t' || buf[k]=='\r' || buf[k]=='\n'))k++;
            if(k==n)return 0;
        }
    }
    while(i<n && buf[i]>='0' && buf[i]<='9'){
        if(++digits>4)return 640;
        v=v*10u+(U32)(buf[i++]-'0');
    }
    while(i<n && (buf[i]==' ' || buf[i]=='\t' || buf[i]=='\r' || buf[i]=='\n'))i++;
    if(i!=n)return 640;
    switch(v){case 512:case 640:case 800:case 1024:case 1280:case 1440:case 1600:case 1920:return (I32)v;}
    return 640;
}
static void gl_preview_open(void){
    WndClassA wc;
    PixelFormatDesc pfd;
    I32 pf;
    Rect32 rc;
    I32 outer_w=672,outer_h=528,req_w,req_h,x=120,y=80;
    U32 style=WS_OVERLAPPEDWINDOW;
    int borderless=0;
    MonitorInfo41 mi;
    void *monitor;
    U16 atom;
    if(g_gl_tried)return;
    g_gl_tried=1;
    trace("GL: ENTER preview window creation");
    input_find_game_window();
    copybytes(&wc,&(WndClassA){0},sizeof(wc));
    wc.style=CS_OWNDC;wc.lpfnWndProc=(void*)preview_wndproc;
    wc.hInstance=g_instance;wc.lpszClassName="DD_S3D_GL_preview_30";
    atom=p_RegisterClassA(&wc);
    trace3("GL: RegisterClass atom",atom,0,0);
    if(!atom) {trace("GL: ERROR registering class");return;}
    /* Borderless and windowed retain M2.41 behavior. Exclusive adds only
       a native-mode request before the same popup creation path. */
    req_w=requested_width41();
    if(req_w==-1){
        trace("EXCLUSIVE42: native primary display test requested");
        exclusive42_begin();
        req_w=0;
    }
    if(req_w==0){
        trace("WINDOW41: borderless requested");
        copybytes(&mi,&(MonitorInfo41){0},sizeof(mi));mi.cbSize=sizeof(mi);
        monitor=p_MonitorFromWindow?p_MonitorFromWindow(g_game_hwnd,2u):0;
        if(monitor && p_GetMonitorInfoA && p_GetMonitorInfoA(monitor,&mi) &&
           mi.rcMonitor.right>mi.rcMonitor.left && mi.rcMonitor.bottom>mi.rcMonitor.top){
            x=mi.rcMonitor.left;y=mi.rcMonitor.top;
            req_w=mi.rcMonitor.right-x;req_h=mi.rcMonitor.bottom-y;
            outer_w=req_w;outer_h=req_h;style=WS_POPUP;borderless=1;
            trace3("WINDOW41: monitor x/y/flags",(U32)x,(U32)y,mi.dwFlags);
        }else{
            exclusive42_end();req_w=640;trace("WINDOW41: monitor query failed; fallback windowed 640x480");
        }
    }
    if(!borderless){
        req_h=req_w*3/4;
        outer_w=req_w+32;outer_h=req_h+48;
        rc.left=0;rc.top=0;rc.right=req_w;rc.bottom=req_h;
        if(p_AdjustWindowRectEx && p_AdjustWindowRectEx(&rc,WS_OVERLAPPEDWINDOW,0,0)){
            outer_w=rc.right-rc.left;outer_h=rc.bottom-rc.top;
        }
    }
    trace3("WINDOW41: requested client w/h/borderless",(U32)req_w,(U32)req_h,(U32)borderless);
    trace3("WINDOW41: requested outer w/h/style",(U32)outer_w,(U32)outer_h,style);
    g_preview_window=p_CreateWindowExA(0,wc.lpszClassName,
        "Destruction Derby - M2.53 | F6 alpha: unlit off | F7 RGB: type 08 | F8: linear edge | F9 FPS: off | F10 bulk: off | F11 pitch: off | F12 trace: on",
        style|WS_VISIBLE,x,y,outer_w,outer_h,0,0,g_instance,0);
    trace3("GL: CreateWindow result",(U32)g_preview_window,0,0);
    if(!g_preview_window) {exclusive42_end();return;}
    g_preview_dc=p_GetDC(g_preview_window);
    trace3("GL: GetDC result",(U32)g_preview_dc,0,0);
    if(!g_preview_dc) {exclusive42_end();return;}
    copybytes(&pfd,&(PixelFormatDesc){0},sizeof(pfd));
    pfd.nSize=(U16)sizeof(pfd);pfd.nVersion=1;
    pfd.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
    pfd.iPixelType=0;pfd.cColorBits=24;pfd.cDepthBits=0;
    pf=p_ChoosePixelFormat(g_preview_dc,&pfd);
    trace3("GL: ChoosePixelFormat result",pf,sizeof(pfd),0);
    if(!pf){exclusive42_end();return;}
    if(!p_SetPixelFormat(g_preview_dc,pf,&pfd)){trace("GL: ERROR SetPixelFormat");exclusive42_end();return;}
    trace("GL: SetPixelFormat OK");
    g_preview_context=p_wglCreateContext(g_preview_dc);
    trace3("GL: wglCreateContext result",(U32)g_preview_context,0,0);
    if(!g_preview_context){exclusive42_end();return;}
    if(!p_wglMakeCurrent(g_preview_dc,g_preview_context)){trace("GL: ERROR wglMakeCurrent");exclusive42_end();return;}
    trace("GL: wglMakeCurrent OK");
    {const U8 *(STDCALL *getstr)(U32)=(void*)proc(g_opengl32,"glGetString");
     static const char *labels[]={"GL: VENDOR ","GL: RENDERER ","GL: VERSION "};U32 i;
     if(getstr)for(i=0;i<3;i++){const U8 *v=getstr(0x1F00u+i);char buf[256],*q=buf;U32 n=0;append(&q,labels[i]);if(v){while(n<220u && v[n])*q++=(char)v[n++];}else append(&q,"unavailable");*q=0;trace(buf);}
     p_QPC50=(void*)proc(GetModuleHandleA("kernel32.dll"),"QueryPerformanceCounter");
     p_QPF50=(void*)proc(GetModuleHandleA("kernel32.dll"),"QueryPerformanceFrequency");
     if(p_QPC50 && p_QPF50 && p_QPF50(&g_freq50) && g_freq50){trace3("PROF53: frequency low/high",(U32)g_freq50,(U32)(g_freq50>>32),0);}
     else {g_freq50=0;trace("PROF53: high resolution timer unavailable");}}

    /* WM_SIZE is authoritative; fall back only if that message was missed. */
    if(g_preview_w<=0 || g_preview_h<=0){
        if(p_GetClientRect && p_GetClientRect(g_preview_window,&rc)){
            g_preview_w=rc.right-rc.left;g_preview_h=rc.bottom-rc.top;
        }
    }
    if(g_preview_w<=0)g_preview_w=borderless?req_w:640;
    if(g_preview_h<=0)g_preview_h=borderless?req_h:480;
    g_preview_viewport_dirty=1;
    p_glMatrixMode(GL_PROJECTION);p_glLoadIdentity();p_glOrtho(0.0,512.0,384.0,0.0,-1.0,1.0);
    p_glMatrixMode(GL_MODELVIEW);p_glLoadIdentity();
    if(p_glDisable){p_glDisable(GL_DEPTH_TEST);p_glDisable(GL_ALPHA_TEST);p_glDisable(GL_BLEND);}
    if(p_glAlphaFunc)p_glAlphaFunc(GL_GREATER,0.0f);
    p_glClearColor(0.0f,0.0f,0.0f,1.0f);p_glClear(GL_COLOR_BUFFER_BIT);
    g_gl_ready=1;
    preview_apply_viewport();
    trace("GL: READY - M2.53; M2.35 pitch; type 08 RGB and unlit off default; optional fullscreen; F5 cache test; F8 filter; F9 FPS; F10 bulk test; F11 padded read test; F12 trace toggle; performance counters");
}
/* S3DTK surface dimensions change frequently, sometimes several times in a
   frame.  The game uses e.g. 512x384, 256x136, 128x128, 64x50, 64x40.
   Windows OpenGL 1.1 is conservative: pad each surface to POT dimensions.
   Keep the A1R5G5B5 pixels in texel order, no speculative pitch correction. */
static U32 next_pow2(U32 value){
    U32 result=1;
    while(result<value && result<TEXTURE_MAX) result*=2;
    return result;
}
static int report_new_texture_size(U32 w,U32 h,U32 offset,U32 pw,U32 ph){
    U32 i,key=(w<<16)|h;
    for(i=0;i<g_reported_size_count;i++) if(g_reported_sizes[i]==key) return 0;
    if(g_reported_size_count < 32){
        g_reported_sizes[g_reported_size_count++]=key;
        trace3("GL: NEW texture size W/H/POT_W",w,h,pw);
        trace3("GL: NEW texture POT_H/offset/format",ph,offset,g_texture.sfFormat);
        return 1;
    }
    return 0;
}
/* One-time guarded page reads at and around each new texture address.
   If the nominal surface contains only zeros, these tell us whether the
   artwork lives nearby or the entire CPU-visible range is blank. */
static U32 probe_page_nonzero(U32 addr,U32 *read_ok){
    U32 i,count=0;
    *read_ok=0;
    if(addr<0x10000u || !safe_read((void*)addr,g_tex_probe_buf,sizeof(g_tex_probe_buf))) return 0;
    *read_ok=1;
    for(i=0;i<sizeof(g_tex_probe_buf);i++) if(g_tex_probe_buf[i]) count++;
    return count;
}
static void probe_texture_address(U32 addr,U32 w,U32 h){
    U32 i,span,okay,count;
    for(i=0;i<g_tex_seen_count;i++)if(g_tex_seen_addr[i]==addr)return;
    if(g_tex_seen_count>=16)return;
    g_tex_seen_addr[g_tex_seen_count++]=addr;
    span=w*h*2u;
    trace3("GL: PROBE selected offset/w/h",addr,w,h);
    count=probe_page_nonzero(addr,&okay);
    trace3("GL: PROBE at address/nonzero_bytes/read_ok",addr,count,okay);
    if(addr>=0x1000u){
        count=probe_page_nonzero(addr-0x1000u,&okay);
        trace3("GL: PROBE before/nonzero_bytes/read_ok",addr-0x1000u,count,okay);
    }
    if(addr <= 0xFFFFFFFFu-span){
        count=probe_page_nonzero(addr+span,&okay);
        trace3("GL: PROBE after_surface/nonzero/read_ok",addr+span,count,okay);
    }
    if(addr<=0xFFFEFFFFu){
        count=probe_page_nonzero(addr+0x10000u,&okay);
        trace3("GL: PROBE +64KB/nonzero_bytes/read_ok",addr+0x10000u,count,okay);
    }
}
/* Compact bounded diagnostic file: little-endian 13 DWORD header followed
   by tightly packed raw 16-bit texels, one record per acquisition variant.
   This is the actual pre-decode buffer, not a screenshot. */
static void dump_texture35(const U8 *raw,U32 w,U32 h,U32 gb,U32 source,U32 pitch,U32 alpha_mode){
    U32 hdr[13],slot,n,i,r,c,empty_even=0,empty_odd=0,bytes=w*h*2u,wr=0;
    U32 off=g_texture.sfOffset,fmt=g_texture.sfFormat,dim=(w<<16)|h;
    if(!g_dump35 || g_dump35==INVALID_HANDLE_VALUE || g_dump35_count>=768u ||
       g_dump35_bytes+bytes+52u>48u*1024u*1024u)return;
    slot=((off>>4)^(off>>16)^dim^(fmt*17u)^(source*313u)^(alpha_mode*97u))&2047u;
    for(n=0;n<2048u;n++,slot=(slot+1u)&2047u){
        U32 *k=g_dump35_keys[slot];
        if(!k[0]){k[0]=off;k[1]=dim;k[2]=fmt;k[3]=source;k[4]=alpha_mode;break;}
        if(k[0]==off && k[1]==dim && k[2]==fmt && k[3]==source && k[4]==alpha_mode)return;
    }
    if(n==2048u)return;
    for(r=0;r<h;r++){
        U32 nz=0;
        for(c=0;c<w*2u;c++)nz|=raw[r*w*2u+c];
        if(!nz){if(r&1u)empty_odd++;else empty_even++;}
    }
    hdr[0]=0x35335854u;hdr[1]=g_preview_frames;hdr[2]=off;hdr[3]=w;hdr[4]=h;
    hdr[5]=fmt;hdr[6]=alpha_mode;hdr[7]=source;hdr[8]=pitch;hdr[9]=gb;
    hdr[10]=empty_even;hdr[11]=empty_odd;hdr[12]=bytes;
    if(!WriteFile(g_dump35,hdr,sizeof(hdr),&wr,0)||wr!=sizeof(hdr) ||
       !WriteFile(g_dump35,raw,bytes,&wr,0)||wr!=bytes){CloseHandle(g_dump35);g_dump35=0;return;}
    g_dump35_count++;g_dump35_bytes+=bytes+52u;
    if(empty_even+empty_odd>=h/4u && h>=8u &&
       (empty_even>empty_odd*2u+2u || empty_odd>empty_even*2u+2u))
       trace3("TEX35: alternating empty rows offset/even/odd",off,empty_even,empty_odd);
}
static int texture_update_impl50(void){
    U32 i,row,col,w,h,pw,ph,bytes,nonzero=0,alpha=0,first_nonzero=0,err;
    U32 gpu_index,hash,alpha_mode;
    GpuTextureEntry *gpu=0;
    int is_new;
    U64 t51;
    if(!g_gl_ready || !g_gl_texture_api || !g_have_texture) return 0;
    if(g_texture_uploaded_frame==g_preview_frames) return g_use_texture;
    g_texture_uploaded_frame=g_preview_frames;
    g_use_texture=0;
    {U64 t=prof50_now();if(p_glDisable)p_glDisable(GL_TEXTURE_2D);prof50_end(9,t);}
    w=g_texture.sfWidth;h=g_texture.sfHeight;
    if(w<1 || w>TEXTURE_MAX || h<1 || h>TEXTURE_MAX ||
       ((g_texture.sfFormat & 0xE0u)!=0x40u &&
        (g_texture.sfFormat & 0xE0u)!=0x20u) || !g_texture.sfOffset){
        if(g_upload_errors++<12)trace3("GL: unsupported texture W/H/format",w,h,g_texture.sfFormat);
        return 0;
    }
    pw=next_pow2(w);ph=next_pow2(h);
    bytes=w*h*2u;
    alpha_mode=(g_states[S3DTK_ALPHABLENDING]==0x00080000u)?1u:0u;
    {U64 t=prof50_now();gpu_index=gpu_texture_find(g_texture.sfOffset,w,h,g_texture.sfFormat,alpha_mode);prof50_end(10,t);}
    if(gpu_index){
        gpu=&g_gpu_tex[gpu_index-1u];
        if(gpu->last_checked_frame==g_preview_frames){
            gpu_texture_select(gpu);
            g_gpu_tex_reused_same_frame++;
            return 1;
        }
        /* Experimental reuse: never advance the timestamp on skipped reads. */
        if(g_cache52_mode && w<=(g_cache52_mode>=3u?256u:128u) &&
           h<=(g_cache52_mode>=3u?256u:128u) && gpu->stable52>=3u &&
           !(g_dump35 && g_dump35!=INVALID_HANDLE_VALUE) &&
           !(g_draw38 && g_draw38!=INVALID_HANDLE_VALUE) &&
           g_preview_frames-gpu->last_checked_frame<((g_cache52_mode==1u || g_cache52_mode==3u)?4u:8u)){
            if(gpu->last_reused52!=g_preview_frames){g_cache52_skipped++;gpu->last_reused52=g_preview_frames;}
            g_cache52_reuses++;gpu_texture_select(gpu);return 1;
        }
    }
    is_new=report_new_texture_size(w,h,g_texture.sfOffset,pw,ph);
    {
        U32 nonzero_bytes=0,gb=5u,kind=0,mapped,source=0,pitch=w*2u;
        int direct_ok;
        {U64 t=prof50_now(),end;U32 bucket=(w<=128u&&h<=128u)?0u:(w<=256u&&h<=256u)?1u:2u;
         direct_ok=safe_read((void*)g_texture.sfOffset,g_texture_raw,bytes);
         if(t){end=prof50_now();if(end>=t){g_ticks50[12]+=end-t;g_calls50[12]++;g_size_ticks53[bucket]+=end-t;g_size_calls53[bucket]++;}}}
        if(direct_ok)g_cache52_ok++;else g_cache52_fail++;g_cache52_bytes+=bytes;
        {U64 t=prof50_now();if(direct_ok){for(i=0;i<bytes;i++)if(g_texture_raw[i])nonzero_bytes++;}prof50_end(13,t);}
        if(!nonzero_bytes){
            /* Keep the original M2.32 fallback and its colour interpretation. */
            if(map_find_and_copy(g_texture.sfOffset,w,h,&gb,&kind,0)){
                g_texture_source_green=gb;source=1u;pitch=g_map_last_pitch;
                if(kind==1u && g_tex_mapped_exact<=12u)
                    trace3("GL: exact DirectDraw texture mapped W/H/offset",w,h,g_texture.sfOffset);
            }else{
                if(!direct_ok && g_upload_read_errors++<12u)
                    trace3("GL: texture read failed offset/bytes/format",g_texture.sfOffset,bytes,g_texture.sfFormat);
                if(gpu)gpu->stable52=0;
                g_map_no_source_total++;
                if(g_map_zero_skip++<12u)trace3("GL: no populated texture for W/H/offset",w,h,g_texture.sfOffset);
                return 0;
            }
        }else{
            /* M2.32 used ARGB1555 for all populated direct reads. Keep that
               interpretation, even if a verified padded Lock is substituted.
               For tight or unverified surfaces, use the untouched raw bytes. */
            g_texture_source_green=5u;
            mapped=map_lookup(g_texture.sfOffset,w,h);
            if((mapped && g_maps[mapped-1u].kind==1u && g_maps[mapped-1u].pitch>w*2u) ||
               (!mapped && !gpu)){
                copybytes(g_direct35,g_texture_raw,bytes);
                if(map_find_and_copy(g_texture.sfOffset,w,h,&gb,&kind,1) &&
                   kind==1u && g_map_last_pitch>w*2u){
                    pitch=g_map_last_pitch;source=2u;
                    {U64 t=prof50_now();dump_texture35(g_direct35,w,h,5u,3u,w*2u,alpha_mode);prof50_end(17,t);}
                    g_pitch35_fixed++;
                    if(g_pitch35_fixed<=12u || g_pitch35_fixed%1024u==0u)
                        trace3("PITCH35: corrected offset/rowbytes/pitch",g_texture.sfOffset,w*2u,pitch);
                }else copybytes(g_texture_raw,g_direct35,bytes);
            }
        }
        {U64 t=prof50_now();dump_texture35(g_texture_raw,w,h,g_texture_source_green,source,pitch,alpha_mode);prof50_end(17,t);}
    }
    hash=gpu_texture_hash(g_texture_raw,bytes);
    if(gpu && gpu->hash==hash && gpu->green_bits==g_texture_source_green){
        gpu->last_checked_frame=g_preview_frames;
        if(gpu->stable52<3u)gpu->stable52++;
        gpu_texture_select(gpu);
        g_gpu_tex_reused_unchanged++;
        return 1;
    }
    t51=prof50_now();
    /* Clear the POT padding (including the bottom rows and right columns). */
    for(i=0;i<pw*ph*4u;i++)g_texture_rgba[i]=0;
    for(row=0;row<h;row++)for(col=0;col<w;col++){
        U32 rawidx=(row*w+col)*2u;
        U32 dstidx=(row*pw+col)*4u;
        U32 pix=(U32)g_texture_raw[rawidx]|((U32)g_texture_raw[rawidx+1u]<<8);
        if(pix) {nonzero++;if(!first_nonzero)first_nonzero=pix;}
        if((g_texture.sfFormat & 0xE0u)==0x20u) {
            /* S3DTK_TEXARGB4444, from SDK S3DTK.H (1 << FORMAT_SHIFT).
               S3D format takes precedence: DirectDraw's 16-bit display mask
               is not necessarily the correct format for a texture surface. */
            U32 a=(pix>>12)&15u,r=(pix>>8)&15u,g=(pix>>4)&15u,b=pix&15u;
            g_texture_rgba[dstidx]=(U8)(r*17u);
            g_texture_rgba[dstidx+1u]=(U8)(g*17u);
            g_texture_rgba[dstidx+2u]=(U8)(b*17u);
            g_texture_rgba[dstidx+3u]=
                (g_states[S3DTK_ALPHABLENDING]==0x00080000u)?(U8)(a*17u):(pix?255u:0u);
            if(a)alpha++;
        } else {
            U32 rr=(g_texture_source_green==6u)?((pix>>11)&31u):((pix>>10)&31u);
            U32 gg=(g_texture_source_green==6u)?((pix>>5)&63u):((pix>>5)&31u);
            U32 bb=pix&31u;
            if(pix&0x8000u)alpha++;
            g_texture_rgba[dstidx]=(U8)((rr<<3)|(rr>>2));
            g_texture_rgba[dstidx+1u]=(U8)((g_texture_source_green==6u)?((gg<<2)|(gg>>4)):((gg<<3)|(gg>>2)));
            g_texture_rgba[dstidx+2u]=(U8)((bb<<3)|(bb>>2));
            g_texture_rgba[dstidx+3u]=
                (g_states[S3DTK_ALPHABLENDING]==0x00080000u)?
                  ((g_texture_source_green==6u)?(pix?255u:0u):((pix&0x8000u)?255u:0u)):
                  (pix?255u:0u);
        }
    }
    prof50_end(14,t51);
    if(is_new)trace3("GL: NEW texture nonzero/alpha/first_pixel",nonzero,alpha,first_nonzero);
    /* This is diagnostic only; the rendering behaviour is unchanged. */
    probe_texture_address(g_texture.sfOffset,w,h);
    if(nonzero && g_nonzero_first_count++<12u)
        trace3("GL: PROBE FOUND populated texture offset/nonzero/alpha",g_texture.sfOffset,nonzero,alpha);
    if(!nonzero && (g_preview_frames==0u || g_preview_frames==32u ||
                    g_preview_frames==128u || g_preview_frames==256u) &&
        g_zero_sample_count++<12u)
        trace3("GL: PROBE still zero offset/frame/bytes",g_texture.sfOffset,g_preview_frames,bytes);

    /* M2.29: upload only if the source has changed. A distinct GL texture
       object holds each cached S3D surface, so switching textures needs only
       glBindTexture rather than a complete glTexImage2D each time. */
    t51=prof50_now();
    if(!gpu){gpu=gpu_texture_allocate();if(!gpu){prof50_end(15,t51);return 0;}}
    gpu->stable52=0;gpu->last_reused52=0xFFFFFFFFu;
    p_glEnable(GL_TEXTURE_2D);
    p_glBindTexture(GL_TEXTURE_2D,gpu->name);
    p_glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    if(!gpu->initialized){
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,g_filter43?GL_LINEAR:GL_NEAREST);
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,g_filter43?GL_LINEAR:GL_NEAREST);
        gpu->filter43=g_filter43;
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,g_filter43==2u?GL_CLAMP_TO_EDGE:GL_CLAMP);
        p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,g_filter43==2u?GL_CLAMP_TO_EDGE:GL_CLAMP);
        p_glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,(I32)pw,(I32)ph,0,
            GL_RGBA,GL_UNSIGNED_BYTE,g_texture_rgba);
    }else if(p_glTexSubImage2D){
        p_glTexSubImage2D(GL_TEXTURE_2D,0,0,0,(I32)pw,(I32)ph,
            GL_RGBA,GL_UNSIGNED_BYTE,g_texture_rgba);
    }else{
        p_glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,(I32)pw,(I32)ph,0,
            GL_RGBA,GL_UNSIGNED_BYTE,g_texture_rgba);
    }
    err=p_glGetError?p_glGetError():GL_NO_ERROR;
    prof50_end(15,t51);
    if(err!=GL_NO_ERROR){
        if(g_upload_errors++<12)trace3("GL: texture upload OpenGL error W/H/err",w,h,err);
        p_glDisable(GL_TEXTURE_2D);return 0;
    }
    if(gpu->initialized)g_gpu_tex_updates++;else g_gpu_tex_new++;
    gpu->offset=g_texture.sfOffset;gpu->w=w;gpu->h=h;
    gpu->format=g_texture.sfFormat;gpu->alpha_mode=alpha_mode;
    gpu->pw=pw;gpu->ph=ph;gpu->hash=hash;
    gpu->green_bits=g_texture_source_green;
    gpu->last_checked_frame=g_preview_frames;
    gpu->initialized=1;
    gpu_texture_select(gpu);
    g_texture_upload_successes++;
    if(is_new)trace3("GL: NEW texture upload succeeded W/H/count",w,h,g_texture_upload_successes);
    return 1;
}
static int texture_update(void){U64 t=prof50_now();int v=texture_update_impl50();prof50_end(2,t);return v;}
/* M2.16: Copy the game's live RGB555 SYSTEM BitBlt source on each relevant
   blit, and upload only if the pixels changed. M2.15's /32-frame throttle and
   12-upload cap made the tarmac visually frozen. Never modify game memory.
   Compare the *whole* 512x414 source so repeated pixel counts cannot hide
   changes in perspective or tyre marks. A hash is logged for diagnosis. */
static void system_blit_capture(const S3Surface *src,void *dstrect,void *srcrect){
    U32 i,nonzero=0,first=0,diff=0,hash=2166136261u;
    U32 report;
    Rect32 rect;
    if(!g_gl_ready || !g_gl_texture_api || !src ||
       src->sfFormat!=0x80000004u || src->sfWidth!=512u ||
       src->sfHeight!=414u || !src->sfOffset)return;
    if(g_sysblit_reads<5u){
        if(dstrect && safe_read(dstrect,&rect,sizeof(rect)))
            trace3("SYSBLIT: destination rect left/top/right",(U32)rect.left,(U32)rect.top,(U32)rect.right);
        if(srcrect && safe_read(srcrect,&rect,sizeof(rect)))
            trace3("SYSBLIT: source rect left/top/right",(U32)rect.left,(U32)rect.top,(U32)rect.right);
    }
    if(!safe_read((const void*)src->sfOffset,g_sysblit_stage,sizeof(g_sysblit_stage))){
        if(g_sysblit_reads<5u)trace3("SYSBLIT: source read failed",src->sfOffset,g_preview_frames,0);
        return;
    }
    g_sysblit_reads++;
    for(i=0;i<sizeof(g_sysblit_raw);i++){
        U32 cur=g_sysblit_stage[i];
        if(!g_sysblit_initialized || cur!=g_sysblit_raw[i])diff++;
        hash=(hash^cur)*16777619u;
    }
    report=(g_sysblit_reads<=5u || g_preview_frames%32u==0u);
    if(report && g_sysblit_last_logged_frame!=g_preview_frames){
        trace3("SYSBLIT: live frame/hash/changed-bytes",g_preview_frames,hash,diff);
        trace3("SYSBLIT: live captures/updated/unchanged",g_sysblit_reads,g_sysblit_changed,g_sysblit_unchanged);
        g_sysblit_last_logged_frame=g_preview_frames;
    }
    g_sysblit_last_hash=hash;
    if(g_sysblit_initialized && !diff && g_sysblit_ready){
        g_sysblit_unchanged++;
        return;
    }
    copybytes(g_sysblit_raw,g_sysblit_stage,sizeof(g_sysblit_raw));
    g_sysblit_initialized=1;
    for(i=0;i<512u*414u;i++){
        U32 pixel=(U32)g_sysblit_raw[2u*i] | ((U32)g_sysblit_raw[2u*i+1u]<<8);
        U32 d=i*4u;
        U32 r=(pixel>>10)&31u,g=(pixel>>5)&31u,b=pixel&31u;
        if(pixel){nonzero++;if(!first)first=pixel;}
        g_sysblit_rgba[d+0u]=(U8)((r<<3)|(r>>2));
        g_sysblit_rgba[d+1u]=(U8)((g<<3)|(g>>2));
        g_sysblit_rgba[d+2u]=(U8)((b<<3)|(b>>2));
        g_sysblit_rgba[d+3u]=255u;
    }
    if(!g_sysblit_tex)p_glGenTextures(1,&g_sysblit_tex);
    if(!g_sysblit_tex)return;
    p_glBindTexture(GL_TEXTURE_2D,g_sysblit_tex);
    p_glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
    p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
    p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP);
    p_glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP);
    if(!g_sysblit_ready || !p_glTexSubImage2D){
        /* Initialize the complete power-of-two texture only once. */
        for(i=512u*414u;i<512u*512u;i++){
            U32 d=i*4u;
            g_sysblit_rgba[d]=g_sysblit_rgba[d+1u]=g_sysblit_rgba[d+2u]=0;
            g_sysblit_rgba[d+3u]=255u;
        }
        p_glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,512,512,0,GL_RGBA,GL_UNSIGNED_BYTE,g_sysblit_rgba);
    }else{
        /* Update only the visible real buffer rows, avoiding texture realloc. */
        p_glTexSubImage2D(GL_TEXTURE_2D,0,0,0,512,414,GL_RGBA,GL_UNSIGNED_BYTE,g_sysblit_rgba);
    }
    g_sysblit_ready=(p_glGetError?p_glGetError():GL_NO_ERROR)==GL_NO_ERROR;
    if(g_sysblit_ready)g_sysblit_changed++;
    if(!g_sysblit_ready || g_sysblit_changed<=5u || (g_preview_frames%64u)==0u){
        trace3("SYSBLIT: live upload frame/nonzero/first",g_preview_frames,nonzero,first);
        trace3("SYSBLIT: live upload ok/updates/changed bytes",g_sysblit_ready,g_sysblit_changed,diff);
    }
    /* Restore the game texture; the same-frame cache may skip rebinding. */
    if(g_gl_texture_name)p_glBindTexture(GL_TEXTURE_2D,g_gl_texture_name);
}
/* Promote only the confirmed 512x414 SYSTEM RGB15 source into the GL
   backbuffer, honouring the game's rects and draw order. Other blits stay
   untouched (including the 512x384 present-triggering blit). */
static void system_blit_draw_ground(const S3Surface *dst, void *dr,
                                   const S3Surface *src, void *sr){
    Rect32 d,s;
    float left,top,right,bottom, su0,sv0,su1,sv1;
    if(!g_gl_ready || !g_sysblit_ready || !g_sysblit_tex || !src ||
       src->sfWidth!=512u || src->sfHeight!=414u ||
       src->sfFormat!=0x80000004u || !dst ||
       !dr || !sr || !p_glTexCoord2f)return;
    if(!safe_read(dr,&d,sizeof(d)) || !safe_read(sr,&s,sizeof(s)) ||
       d.right<=d.left || d.bottom<=d.top ||
       s.right<=s.left || s.bottom<=s.top ||
       d.left<0 || d.top<0 || d.right>512 || d.bottom>414 ||
       s.left<0 || s.top<0 || s.right>512 || s.bottom>414){
        if(g_sysblit_badrects++<8u)trace3("SYSBLIT: invalid rect / count / frame",
            g_sysblit_badrects,g_preview_frames,0);
        return;
    }
    if(g_sysblit_ground_draws<6u){
        trace3("SYSBLIT: ground dst left/top/bottom",(U32)d.left,(U32)d.top,(U32)d.bottom);
        trace3("SYSBLIT: ground src left/top/bottom",(U32)s.left,(U32)s.top,(U32)s.bottom);
    }
    /* Target is 512x384, so clip any extra 30 lines from SYSTEM source
       while preserving the source/destination affine mapping. */
    left=(float)d.left; top=(float)d.top; right=(float)d.right; bottom=(float)d.bottom;
    if(bottom>384.f)bottom=384.f;
    if(top>=bottom)return;
    su0=(float)s.left/512.0f;
    su1=(float)s.right/512.0f;
    sv0=((float)s.top+(top-(float)d.top)*(float)(s.bottom-s.top)/(float)(d.bottom-d.top))/512.0f;
    sv1=((float)s.top+(bottom-(float)d.top)*(float)(s.bottom-s.top)/(float)(d.bottom-d.top))/512.0f;
    if(g_preview_viewport_dirty)preview_apply_viewport();
    /* System RGB15 is opaque. Alpha-cutout is for game textures only. */
    p_glDisable(GL_ALPHA_TEST);
    p_glDisable(GL_BLEND); /* System road RGB555 has no alpha and must stay opaque. */
    p_glEnable(GL_TEXTURE_2D);
    p_glBindTexture(GL_TEXTURE_2D,g_sysblit_tex);
    p_glColor3ub(255,255,255);
    p_glBegin(GL_TRIANGLES);
    p_glTexCoord2f(su0,sv0);p_glVertex2f(left,top);
    p_glTexCoord2f(su1,sv0);p_glVertex2f(right,top);
    p_glTexCoord2f(su1,sv1);p_glVertex2f(right,bottom);
    p_glTexCoord2f(su0,sv0);p_glVertex2f(left,top);
    p_glTexCoord2f(su1,sv1);p_glVertex2f(right,bottom);
    p_glTexCoord2f(su0,sv1);p_glVertex2f(left,bottom);
    p_glEnd();
    g_sysblit_ground_draws++;
    if(g_gl_texture_name)p_glBindTexture(GL_TEXTURE_2D,g_gl_texture_name);
    if(g_use_texture)test37_alpha_state();
    else p_glDisable(GL_TEXTURE_2D);
    if(g_states[S3DTK_ALPHABLENDING]==0x00080000u ||
       g_states[S3DTK_ALPHABLENDING]==0x000C0000u)p_glEnable(GL_BLEND);
}
static void test37_alpha_state(void){
    if(g_use_texture && g_test37_alpha!=2u &&
       !(g_test37_alpha==1u && g_states[S3DTK_ALPHABLENDING]==0x000C0000u) &&
       !(g_states[S3DTK_ALPHABLENDING]==0u &&
         (g_test37_alpha==3u ||
          (g_test37_alpha==4u && g_states[S3DTK_RENDERINGTYPE]==0x08000000u) ||
          (g_test37_alpha==5u && g_states[S3DTK_RENDERINGTYPE]==0x10000000u))))
        p_glEnable(GL_ALPHA_TEST);
    else p_glDisable(GL_ALPHA_TEST);
}
static void test37_texture_color(const GrVertex2 *v){
    U8 r=255,g=255,b=255;
    if(g_test37_modulate){r=(U8)v->r;g=(U8)v->g;b=(U8)v->b;}
    if(g_states[S3DTK_ALPHABLENDING]==0x000C0000u)p_glColor4ub(r,g,b,(U8)v->a);
    else p_glColor3ub(r,g,b);
}
static void draw_triangle(const GrVertex2 *a,const GrVertex2 *b,const GrVertex2 *c){
    if(!g_gl_ready)return;
    if(g_preview_viewport_dirty)preview_apply_viewport();
    if(g_gl_draw_count<=4)trace3("GL: first triangle X0 / X1 / X2",(U32)a->x,(U32)b->x,(U32)c->x);
    p_glBegin(GL_TRIANGLES);
    if(g_draw_gouraud){
        /* S3DTK_GOURAUD is untextured and uses RGB from 20-byte lit vertices. */
        if(g_states[S3DTK_ALPHABLENDING]==0x000C0000u)
            p_glColor4ub((U8)a->r,(U8)a->g,(U8)a->b,(U8)a->a);
        else p_glColor3ub((U8)a->r,(U8)a->g,(U8)a->b);
        p_glVertex2f(a->x,a->y);
        if(g_states[S3DTK_ALPHABLENDING]==0x000C0000u)
            p_glColor4ub((U8)b->r,(U8)b->g,(U8)b->b,(U8)b->a);
        else p_glColor3ub((U8)b->r,(U8)b->g,(U8)b->b);
        p_glVertex2f(b->x,b->y);
        if(g_states[S3DTK_ALPHABLENDING]==0x000C0000u)
            p_glColor4ub((U8)c->r,(U8)c->g,(U8)c->b,(U8)c->a);
        else p_glColor3ub((U8)c->r,(U8)c->g,(U8)c->b);
        p_glVertex2f(c->x,c->y);
        if(g_gouraud_calls<=6u)
            trace3("GL: Gouraud tri RGB first vertices",((U32)(U8)a->r<<16)|((U32)(U8)a->g<<8)|(U8)a->b,
                ((U32)(U8)b->r<<16)|((U32)(U8)b->g<<8)|(U8)b->b,
                ((U32)(U8)c->r<<16)|((U32)(U8)c->g<<8)|(U8)c->b);
    } else if(g_use_texture){
        test37_texture_color(a);
        p_glTexCoord2f(a->tmu[0].s/(float)g_tex_potw,a->tmu[0].t/(float)g_tex_poth);
        p_glVertex2f(a->x,a->y);
        p_glTexCoord2f(b->tmu[0].s/(float)g_tex_potw,b->tmu[0].t/(float)g_tex_poth);
        if(g_test37_modulate || g_states[S3DTK_ALPHABLENDING]==0x000C0000u)test37_texture_color(b);
        p_glVertex2f(b->x,b->y);
        p_glTexCoord2f(c->tmu[0].s/(float)g_tex_potw,c->tmu[0].t/(float)g_tex_poth);
        if(g_test37_modulate || g_states[S3DTK_ALPHABLENDING]==0x000C0000u)test37_texture_color(c);
        p_glVertex2f(c->x,c->y);
    } else {
        /* Untextured debug geometry is preserved if texture read fails. */
        if(g_gl_draw_count&1)p_glColor3ub(255,145,40);else p_glColor3ub(40,210,255);
        p_glVertex2f(a->x,a->y);p_glVertex2f(b->x,b->y);p_glVertex2f(c->x,c->y);
    }
    p_glEnd();g_gl_draw_count++;
}

/* The SDK specifies an ARRAY OF POINTERS, not an array of vertex structs.
   Optional per-call snapshot: bounded guarded pointer-array read, then one
   guarded payload read only if every vertex is contiguous. Never assumes
   contiguous allocation; fall back to individual guarded reads. */
typedef struct {
    U32 addresses[32]; U8 raw[32*32]; U32 ptr_ok,raw_ok,stride;
} VertexBatch47;
static void vertex_batch47(VertexBatch47 *b,const U32 *array,U32 count){
    U32 i,base,bytes;
    b->ptr_ok=b->raw_ok=0;
    if(!g_bulk47_on || count<2u || count>32u)return;
    if(!safe_read(array,b->addresses,count*4u)){g_bulk47_fallback++;return;}
    b->ptr_ok=1;g_bulk47_arrays++;
    b->stride=g_draw_gouraud?sizeof(S3VertexLit):sizeof(S3VertexTex);
    bytes=count*b->stride;base=b->addresses[0];
    if(!base || base>0xFFFFFFFFu-bytes)return;
    for(i=1;i<count;i++)if(b->addresses[i]!=base+i*b->stride)return;
    if(safe_read((const void*)base,b->raw,bytes)){b->raw_ok=1;g_bulk47_vertices+=count;}
    else g_bulk47_fallback++;
}
static int load_vertex(const U32 *array, U32 idx, GrVertex2 *dst,const VertexBatch47 *batch) {
    U32 addr=0;
    S3VertexTex s;
    if(batch->ptr_ok)addr=batch->addresses[idx];
    else if(!safe_read((const U8*)array+idx*4,&addr,4))return 0;
    if(!addr)return 0;
    /* S3D Toolkit 2.6: Gouraud vertices are 20 bytes (no D/U/V), textured
       vertices are 32 bytes. Do not read through a 20-byte allocation. */
    if(g_draw_gouraud){
        S3VertexLit lit;
        if(batch->raw_ok)copybytes(&lit,batch->raw+idx*batch->stride,sizeof(lit));
        else if(!safe_read((void*)addr,&lit,sizeof(lit))) return 0;
        s.x=lit.x; s.y=lit.y; s.z=lit.z; s.w=lit.w;
        s.r=lit.r; s.g=lit.g; s.b=lit.b; s.a=lit.a;
        s.d=0.0f; s.u=0.0f; s.v=0.0f;
        if(!(s.r|s.g|s.b))g_gouraud_black_vertices++;
    } else {
        if(batch->raw_ok)copybytes(&s,batch->raw+idx*batch->stride,sizeof(s));
        else if(!safe_read((void*)addr,&s,sizeof(s))) return 0;
    }
    if(s.x < -100000.0f || s.x > 100000.0f ||
       s.y < -100000.0f || s.y > 100000.0f) return 0;
    dst->x=s.x; dst->y=s.y; dst->z=s.z;
    dst->r=(float)s.r; dst->g=(float)s.g; dst->b=(float)s.b;
    dst->a=(float)s.a;
    dst->ooz=0.0f; dst->oow=1.0f;
    dst->tmu[0].s=s.u; dst->tmu[0].t=s.v; dst->tmu[0].oow=1.0f;
    dst->tmu[1].s=0.0f; dst->tmu[1].t=0.0f; dst->tmu[1].oow=1.0f;
    if(g_tri_calls<=3) {
        union { float f; U32 u; } ux,uy;
        ux.f=s.x; uy.f=s.y;
        trace3("M2: vertex address / Xbits / Ybits",addr,ux.u,uy.u);
        trace3("M2.3: vertex RGBA",s.r,s.g,s.b);
        {union {float f;U32 u;} uu,vv,dd;uu.f=s.u;vv.f=s.v;dd.f=s.d;
        trace3("M2.3: vertex UV/D bits",uu.u,vv.u,dd.u);}
    }
    return 1;
}
/* M2.31: The SDK also permits S3DTK_LINE=3, S3DTK_POINT=4.  This
   was silently ignored by previous bridge revisions. Keep GL states and
   texture bindings identical to triangle draws; only primitive topology
   and per-vertex attributes differ. S3D_LINE is treated as independent
   vertex pairs, and POINT as independent vertices. */
static void emit_primitive_vertex(const GrVertex2 *v) {
    if(g_draw_gouraud){
        if(g_states[S3DTK_ALPHABLENDING]==0x000C0000u)
            p_glColor4ub((U8)v->r,(U8)v->g,(U8)v->b,(U8)v->a);
        else p_glColor3ub((U8)v->r,(U8)v->g,(U8)v->b);
    }else if(g_use_texture){
        test37_texture_color(v);
        p_glTexCoord2f(v->tmu[0].s/(float)g_tex_potw,
                       v->tmu[0].t/(float)g_tex_poth);
    }else p_glColor3ub(255,255,255);
    p_glVertex2f(v->x,v->y);
}
/* Record the first use of each texture + S3D state tuple, without
   filling the normal trace or depending on orderly game shutdown. */
static void record_draw38(void){
    U32 off=g_texture.sfOffset, dim=(g_texture.sfWidth<<16)|g_texture.sfHeight;
    U32 fmt=g_texture.sfFormat, rt=g_states[S3DTK_RENDERINGTYPE];
    U32 ab=g_states[S3DTK_ALPHABLENDING], tb=g_states[S3DTK_TEXBLENDINGMODE];
    U32 tf=g_states[S3DTK_TEXFILTERINGMODE], slot,n,wr=0,hdr[11];
    if(!g_draw38 || g_draw38==INVALID_HANDLE_VALUE || !off || g_draw38_count>=3072u)return;
    slot=((off>>4)^(off>>16)^dim^(fmt*17u)^(rt>>19)^(ab>>12)^(tb>>7)^(tf>>5))&4095u;
    for(n=0;n<4096u;n++,slot=(slot+1u)&4095u){
        U32 *k=g_draw38_keys[slot];
        if(!k[0]){k[0]=off;k[1]=dim;k[2]=fmt;k[3]=rt;k[4]=ab;k[5]=tb;k[6]=tf;break;}
        if(k[0]==off && k[1]==dim && k[2]==fmt && k[3]==rt && k[4]==ab && k[5]==tb && k[6]==tf)return;
    }
    if(n==4096u)return;
    hdr[0]=0x38335244u;hdr[1]=g_preview_frames;hdr[2]=off;hdr[3]=g_texture.sfWidth;
    hdr[4]=g_texture.sfHeight;hdr[5]=fmt;hdr[6]=rt;hdr[7]=ab;hdr[8]=tb;hdr[9]=tf;hdr[10]=g_test37_alpha;
    if(!WriteFile(g_draw38,hdr,sizeof(hdr),&wr,0)||wr!=sizeof(hdr)){CloseHandle(g_draw38);g_draw38=0;return;}
    g_draw38_count++;
}
static U32 s3_triangle_set_impl50(void *table,U32 *vertices,U32 count,U32 type) {
    U32 i, submitted=0;
    GrVertex2 a,b,c;
    VertexBatch47 batch;
    (void)table;
    g_tri_calls++;
    if(g_tri_calls<=128) trace3("TriangleSet vertices/count/type",(U32)vertices,count,type);
    if(g_tri_calls && (g_tri_calls%16384u)==0u){
        trace3("GPUCACHE29: hits frame/unchanged/updates",g_gpu_tex_reused_same_frame,g_gpu_tex_reused_unchanged,g_gpu_tex_updates);
        trace3("GPUCACHE29: new/evictions/entries",g_gpu_tex_new,g_gpu_tex_evictions,g_gpu_tex_count);
    }
    if(type<5u)g_primitive_calls[type]++;else g_primitive_calls[5]++;
    if((type==3u || type==4u) && g_primitive_calls[type]<=24u)
        trace3("PRIM31: LINE/POINT type/count/frame",type,count,g_preview_frames);
    if(!vertices || count>256u || type>4u ||
       (type<=2u && count<3u) || (type==3u && count<2u) ||
       (type==4u && count<1u)) return S3D_OK;
    g_draw_gouraud=(g_states[S3DTK_RENDERINGTYPE]==0u);
    g_test37_modulate=(g_test37_rgb==3u ||
        (g_test37_rgb==1u && g_states[S3DTK_RENDERINGTYPE]==0x10000000u) ||
        (g_test37_rgb==2u && g_states[S3DTK_RENDERINGTYPE]==0x08000000u));
    {
      U32 mode=g_states[S3DTK_ALPHABLENDING];
      if(mode==0u)g_alpha_off_draws++;
      else if(mode==0x00080000u)g_alpha_texture_draws++;
      else if(mode==0x000C0000u){
          g_alpha_source_draws++;
          if(g_alpha_source_draws<=12u)trace3("ALPHA: source draw count/texture offset/frame",g_alpha_source_draws,g_texture.sfOffset,g_preview_frames);
      } else {g_alpha_unknown_draws++;if(g_alpha_unknown_draws<=12u)trace3("ALPHA: unknown mode/value/frame",mode,g_alpha_unknown_draws,g_preview_frames);}
    }
    if(g_draw_gouraud)g_gouraud_calls++;
    else g_textured_calls++;
    if(g_gouraud_calls<=4u && g_draw_gouraud)
        trace3("GL: Gouraud draw count/type/mode",count,type,g_states[S3DTK_RENDERINGTYPE]);
    vertex_batch47(&batch,vertices,count);
    if(!load_vertex(vertices,0,&a,&batch) ||
       (type!=4u && !load_vertex(vertices,1,&b,&batch)) ||
       (type<=2u && !load_vertex(vertices,2,&c,&batch))) {
        if(g_tri_calls<=3) trace("M2: vertex pointer-array decoding failed");
        return S3D_OK;
    }
    if(g_gl_available && !g_gl_tried) gl_preview_open();
    if(!g_gl_ready) return S3D_OK;
    /* Respect S3D alpha mode per draw; the game uses both 0x80000 (texture)
       and 0xC0000 (vertex/source), neither of which M2.16 blended. */
    if(g_states[S3DTK_ALPHABLENDING]==0x00080000u ||
       g_states[S3DTK_ALPHABLENDING]==0x000C0000u){
       p_glEnable(GL_BLEND);p_glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    }else p_glDisable(GL_BLEND);
    if(g_draw_gouraud){
        /* Do not try texture mapping for untextured S3D primitives. */
        if(p_glDisable){p_glDisable(GL_TEXTURE_2D);p_glDisable(GL_ALPHA_TEST);}
    } else {
        texture_update();
        /* A preceding Gouraud draw may have disabled the GL texture unit.
           texture_update can return early for an already-uploaded surface. */
        if(g_use_texture && p_glEnable){p_glEnable(GL_TEXTURE_2D);test37_alpha_state();record_draw38();}
        else if(p_glDisable)p_glDisable(GL_ALPHA_TEST);
    }
    /* One early and one later selected Lock/Unlock snapshot. */
    /* M2.9 maps the current texture on demand; M2.7's extra enumeration is disabled. */
    if(type==3u){
        /* S3DTK_LINE: draw individual segments from pairs of vertices. */
        p_glBegin(GL_LINES);
        for(i=0;i+1u<count;i+=2u){
            if(i && (!load_vertex(vertices,i,&a,&batch) ||
                     !load_vertex(vertices,i+1u,&b,&batch)))break;
            emit_primitive_vertex(&a);emit_primitive_vertex(&b);
            submitted++;
            g_line_segments++;
        }
        p_glEnd();
    }else if(type==4u){
        /* S3DTK_POINT: one OpenGL point per S3D vertex. */
        p_glBegin(GL_POINTS);
        for(i=0;i<count;i++){
            if(i && !load_vertex(vertices,i,&a,&batch))break;
            emit_primitive_vertex(&a);
            submitted++;
            g_points_emitted++;
        }
        p_glEnd();
    }else if(type==2u) {
        /* fan: triangles (0,1,2), (0,2,3), ... */
        draw_triangle(&a,&b,&c); submitted++;
        b=c;
        for(i=3;i<count;i++) {
            if(!load_vertex(vertices,i,&c,&batch)) break;
            draw_triangle(&a,&b,&c); submitted++; b=c;
        }
    } else if(type==1) {
        /* strip: reverse vertex ordering on odd triangles */
        GrVertex2 v0=a,v1=b,v2=c;
        draw_triangle(&v0,&v1,&v2); submitted++;
        for(i=3;i<count;i++) {
            v0=v1; v1=v2;
            if(!load_vertex(vertices,i,&v2,&batch)) break;
            if(i&1) draw_triangle(&v1,&v0,&v2);
            else draw_triangle(&v0,&v1,&v2);
            submitted++;
        }
    } else {
        for(i=0;i+2<count;i+=3) {
            if(i && (!load_vertex(vertices,i,&a,&batch) ||
                      !load_vertex(vertices,i+1,&b,&batch) ||
                      !load_vertex(vertices,i+2,&c,&batch))) break;
            draw_triangle(&a,&b,&c); submitted++;
        }
    }
    g_pending_triangles += (int)submitted;
    g_actual_triangles += submitted;
    if(g_tri_calls<=3) trace3("GL: submitted triangles / total",submitted,g_actual_triangles,0);
    return S3D_OK;
}
static U32 s3_triangle_set(void *table,U32 *vertices,U32 count,U32 type){U64 t=prof50_now();U32 v=s3_triangle_set_impl50(table,vertices,count,type);prof50_end(1,t);return v;}
static U32 s3_triangle_set_ex(void *table,U32 *vertices,U32 count,U32 type,U32 *states,U32 nstates) {
    U32 i;
    if(g_tri_calls<=128) trace3("TriangleSetEx states/count",(U32)states,nstates,0);
    /* The SDK specifies an array of key/value pairs, not a byte buffer. */
    for(i=0;i<nstates && i<64 && states;i++) s3_set_state(table,states[i*2],states[i*2+1]);
    return s3_triangle_set(table,vertices,count,type);
}
/* 3x5 bitmap glyphs, batched into one GL_QUADS draw; no font/GDI calls.
   Only drawn immediately before presentation, and GL attributes restored. */
static void fps47_rect(float x,float y,float w,float h){
    p_glVertex2f(x,y);p_glVertex2f(x+w,y);
    p_glVertex2f(x+w,y+h);p_glVertex2f(x,y+h);
}
static void fps47_glyph(U32 g,float x,float y){
    static const U8 bits[17][5]={
        {7,5,5,5,7},{2,6,2,2,7},{7,1,7,4,7},{7,1,7,1,7},{5,5,7,1,1},
        {7,4,7,1,7},{7,4,7,5,7},{7,1,2,2,2},{7,5,7,5,7},{7,5,7,1,7},
        {7,4,6,4,4},{6,5,6,4,4},{7,4,7,1,7},{0,0,7,0,0},{6,5,6,5,6},{7,4,4,4,7},{4,4,4,4,7}};
    U32 r,c;
    for(r=0;r<5u;r++)for(c=0;c<3u;c++)if(bits[g][r]&(4u>>c))
        fps47_rect(x+2.f*(float)c,y+2.f*(float)r,2.f,2.f);
}
static void fps47_draw(void){
    U32 v=g_fps47_value>999u?999u:g_fps47_value;
    if(!g_fps47_on || !p_glPushAttrib || !p_glPopAttrib || !p_glDisable)return;
    p_glPushAttrib(0x00002001u); /* GL_ENABLE_BIT | GL_CURRENT_BIT */
    p_glDisable(GL_TEXTURE_2D);p_glDisable(GL_ALPHA_TEST);p_glDisable(GL_BLEND);p_glDisable(GL_DEPTH_TEST);
    p_glBegin(0x0007u); /* GL_QUADS */
    p_glColor3ub(12,12,12);fps47_rect(g_cache52_mode?414.f:g_bulk47_on?440.f:450.f,4.f,g_cache52_mode?94.f:g_bulk47_on?68.f:58.f,16.f);
    if(g_cache52_mode){p_glColor3ub(105,235,150);fps47_glyph(g_cache52_mode>=3u?16u:15u,417.f,7.f);fps47_glyph((g_cache52_mode==1u||g_cache52_mode==3u)?4u:8u,425.f,7.f);}
    if(g_bulk47_on){p_glColor3ub(105,235,150);fps47_glyph(14u,443.f,7.f);}
    p_glColor3ub(240,255,190);
    if(g_fps47_valid){
        if(v>=100u)fps47_glyph(v/100u,453.f,7.f);
        if(v>=10u)fps47_glyph((v/10u)%10u,461.f,7.f);
        fps47_glyph(v%10u,469.f,7.f);
    }else{fps47_glyph(13u,461.f,7.f);fps47_glyph(13u,469.f,7.f);}
    fps47_glyph(10u,480.f,7.f);fps47_glyph(11u,488.f,7.f);fps47_glyph(12u,496.f,7.f);
    p_glEnd();p_glPopAttrib();
}
static void fps47_tick(U32 now){
    U32 elapsed;
    if(!g_fps47_on || !p_GetTickCount43)return;
    if(!g_fps47_count){g_fps47_start=now;g_fps47_count=1;return;}
    g_fps47_count++;elapsed=now-g_fps47_start;
    if(elapsed>=1000u){
        g_fps47_value=((g_fps47_count-1u)*1000u+elapsed/2u)/elapsed;
        g_fps47_valid=1;g_fps47_start=now;g_fps47_count=1;
    }
}
static U32 s3_blit(void *table,S3Surface *dst,void *dr,S3Surface *src,void *sr) {
    (void)table;(void)dr;(void)sr;
    g_blt_calls++;
    if(g_blt_calls<=128) { log_surface("BitBlt dst",dst); log_surface("BitBlt src",src); }
    {U64 t=prof50_now();system_blit_capture(src,dr,sr);prof50_end(5,t);}
    {U64 t=prof50_now();system_blit_draw_ground(dst,dr,src,sr);prof50_end(6,t);}
    /* The game's BitBlt is its frame boundary, even though S3D draw-surface
       dimensions still report zero. Present OpenGL's independent preview. */
    if(g_gl_ready && g_pending_triangles && dst &&
       dst->sfWidth==512 && dst->sfHeight==384) {
        /* Only WM_SIZE determines the physical GL viewport.  DxWnd can
           virtualize GetClientRect so querying it every swap was incorrect. */
        if(g_preview_viewport_dirty)preview_apply_viewport();
        {
            U32 before,after;I32 swapped;
            fps47_draw();
            before=p_GetTickCount43?p_GetTickCount43():0u;
            {U64 t=prof50_now();swapped=p_SwapBuffers(g_preview_dc);prof50_end(7,t);}
            if(!swapped)trace("GL: ERROR SwapBuffers");
            after=p_GetTickCount43?p_GetTickCount43():0u;
            if(swapped)fps47_tick(after);
            g_swapms43+=after-before;
            g_pending_triangles=0;
            g_preview_frames++;
            if(g_preview_frames==1u || (g_preview_frames%128u)==1u){
                U32 uploads=g_gpu_tex_updates+g_gpu_tex_new;
                if(g_preview_frames>1u){
                    trace3("PERF43: frames/elapsed_ms/swap_ms",128u,after-g_perf_start43,g_swapms43);
                    trace3("PERF43: guarded_reads/bytes/triangles",g_reads43-g_prev_reads43,g_readbytes43-g_prev_bytes43,g_actual_triangles-g_prev_tri43);
                    trace3("PERF43: same_frame_hits/unchanged_checks/uploads",g_gpu_tex_reused_same_frame-g_prev_hits43,g_gpu_tex_reused_unchanged-g_prev_checks43,uploads-g_prev_upload43);
                    trace3("PERF43: bulk_locks/row_locks/filter",g_map_bulk_reads-g_prev_bulk43,g_map_row_reads-g_prev_rows43,g_filter43);
                    trace3("PERF47: arrays/vertices/fallbacks",g_bulk47_arrays-g_bulk47_prev_arrays,g_bulk47_vertices-g_bulk47_prev_vertices,g_bulk47_fallback-g_bulk47_prev_fallback);
                    trace3("PERF47: bulk/fps_overlay/frame",g_bulk47_on,g_fps47_on,g_preview_frames);
                    trace3("PERF48: batches/saved_reads/failures",g_pitch48_batches-g_pitch48_prev_batches,g_pitch48_saved-g_pitch48_prev_saved,g_pitch48_failed-g_pitch48_prev_failed);
                    trace3("PERF48: pitch_mode/frame",g_pitch48_on,g_preview_frames,0);
                }
                g_perf_start43=after;g_swapms43=0;g_prev_reads43=g_reads43;g_prev_bytes43=g_readbytes43;g_prev_tri43=g_actual_triangles;
                g_prev_hits43=g_gpu_tex_reused_same_frame;g_prev_checks43=g_gpu_tex_reused_unchanged;g_prev_upload43=uploads;
                g_prev_bulk43=g_map_bulk_reads;g_prev_rows43=g_map_row_reads;
                g_bulk47_prev_arrays=g_bulk47_arrays;g_bulk47_prev_vertices=g_bulk47_vertices;g_bulk47_prev_fallback=g_bulk47_fallback;
                g_pitch48_prev_batches=g_pitch48_batches;g_pitch48_prev_saved=g_pitch48_saved;g_pitch48_prev_failed=g_pitch48_failed;
            }
        }
        if(g_preview_frames==128u || g_preview_frames==256u ||
           (g_preview_frames>=512u && g_preview_frames%512u==0u)){
            trace3("MAP32: entries/evictions/stale",g_map_n,g_map_evictions,g_map_stale_dropped);
            trace3("MAP32: exact/heuristic/missing",g_tex_mapped_exact,g_tex_mapped_heuristic,g_map_no_source_total);
            trace3("GPU32: new/evictions/entries",g_gpu_tex_new,g_gpu_tex_evictions,g_gpu_tex_count);
        }
        if(g_preview_frames==128u || g_preview_frames==256u ||
           (g_preview_frames>=512u && g_preview_frames%512u==0u)){
            trace3("PRIM31: triangle list/strip/fan calls",
                g_primitive_calls[0],g_primitive_calls[1],g_primitive_calls[2]);
            trace3("PRIM31: line/point/other calls",
                g_primitive_calls[3],g_primitive_calls[4],g_primitive_calls[5]);
            trace3("PRIM31: segments/points/frame",
                g_line_segments,g_points_emitted,g_preview_frames);
        }
        if(g_preview_frames<=4)trace3("GL: preview frames swapped / triangles",g_preview_frames,g_actual_triangles,0);
        if(g_preview_frames==64u || g_preview_frames==128u || g_preview_frames==256u){
            trace3("INPUT28: keys/mouse/forward-failed",g_input_key_msgs,g_input_mouse_msgs,g_input_forward_fail);
            trace3("INPUT28: focus/main/window",g_input_focus_msgs,(U32)g_game_hwnd,(U32)g_preview_window);
        }
        if(g_preview_frames==8u || g_preview_frames==64u || g_preview_frames==256u) {
            trace3("GL: Gouraud/Textured/black-lit vertices",g_gouraud_calls,g_textured_calls,g_gouraud_black_vertices);
            trace3("GL: M2.13 alpha-cutout mode/frame/triangles",g_states[S3DTK_ALPHABLENDING],g_preview_frames,g_actual_triangles);
        }
        {U64 t=prof50_now();p_glClear(GL_COLOR_BUFFER_BIT);prof50_end(8,t);}
        prof50_report();
    }
    return S3D_OK;
}
static U32 s3_blit_trans(void *table,S3Surface *dst,void *dr,S3Surface *src,void *sr,U32 color) {
    trace3("BitBltTransparent color",color,0,0);
    return s3_blit(table,dst,dr,src,sr);
}
static U32 s3_rect_fill(void *table,S3Surface *dst,void *dr,U32 color) {
    (void)table;(void)dr;
    if(g_blt_calls++<=128) { trace3("RectFill color",color,0,0); log_surface("RectFill dst",dst); }
    return S3D_OK;
}
static I32 s3_last_error(void *table) { (void)table; return 0; }
static S3FuncTable g_functions={
    s3_set_state,s3_get_state,s3_triangle_set,s3_triangle_set_ex,
    s3_blit,s3_blit_trans,s3_rect_fill,s3_last_error
};

/* All exported functions are cdecl, as S3DTKW SDK / AYAPI imports require. */
U32 S3DTK_InitLib(U32 p) {
    (void)p;
    g_log=CreateFileA("s3d_glide_trace.log",GENERIC_WRITE,FILE_SHARE_READ,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
    p_GetTickCount43=(void*)GetProcAddress(GetModuleHandleA("kernel32.dll"),"GetTickCount");
    {void *flag=CreateFileA("s3d_capture.txt",0x80000000u,FILE_SHARE_READ,0,3u,FILE_ATTRIBUTE_NORMAL,0);
     if(flag && flag!=INVALID_HANDLE_VALUE){
        CloseHandle(flag);
        g_draw38=CreateFileA("s3d_drawstates43.bin",GENERIC_WRITE,FILE_SHARE_READ,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
        g_dump35=CreateFileA("s3d_textures43.bin",GENERIC_WRITE,FILE_SHARE_READ,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
     }}
    trace("S3D OpenGL bridge M2.53: M2.35 pitch baseline; type 08 RGB and unlit off default; optional fullscreen; F5 cache test; F8 filter; F9 FPS; F10 bulk test; F11 padded read test; F12 trace toggle; performance counters");
    g_gl_available=gl_load();
    if(!g_gl_available)trace("GL: unavailable; S3D callback logging will continue without graphics");
    return S3D_OK;
}
U32 S3DTK_CreateRenderer(U32 params,void **pp_table) {
    trace3("CreateRenderer params/pp_table",params,(U32)pp_table,0);
    if(!pp_table) return 0;
    *pp_table=(void*)&g_functions;
    return S3D_OK;
}
U32 S3DTK_DestroyRenderer(void **pp_table) {
    trace3("DestroyRenderer pp_table / triangles / blits",(U32)pp_table,g_tri_calls,g_blt_calls);
    if(pp_table) *pp_table=0;
    return S3D_OK;
}
U32 S3DTK_ExitLib(void) {
    trace3("ExitLib triangles/blits",g_tri_calls,g_blt_calls,0);
    trace3("PRIM31: triangle list/strip/fan calls",
        g_primitive_calls[0],g_primitive_calls[1],g_primitive_calls[2]);
    trace3("PRIM31: line/point/other calls",
        g_primitive_calls[3],g_primitive_calls[4],g_primitive_calls[5]);
    trace3("PRIM31: segments/points/frame",g_line_segments,g_points_emitted,g_preview_frames);
    trace3("INPUT28: final keys/mouse/fail",g_input_key_msgs,g_input_mouse_msgs,g_input_forward_fail);
    trace3("GPUCACHE29: hits frame/unchanged/updates",g_gpu_tex_reused_same_frame,g_gpu_tex_reused_unchanged,g_gpu_tex_updates);
    trace3("GPUCACHE29: new/evictions/entries",g_gpu_tex_new,g_gpu_tex_evictions,g_gpu_tex_count);
    trace3("MAP: summary exact/heuristic/enum",g_tex_mapped_exact,g_tex_mapped_heuristic,g_map_enum_invocations);
    trace3("MAP32: final entries/evictions/stale",g_map_n,g_map_evictions,g_map_stale_dropped);
    trace3("MAP32: final exact/heuristic/missing",g_tex_mapped_exact,g_tex_mapped_heuristic,g_map_no_source_total);
    trace3("MAP: bulk/row guarded copy calls",g_map_bulk_reads,g_map_row_reads,0);
    trace3("SYSBLIT: final captures/updated/unchanged",g_sysblit_reads,g_sysblit_changed,g_sysblit_unchanged);
    trace3("SYSBLIT: final last hash",g_sysblit_last_hash,0,0);
    trace3("ALPHA: draw counts off/texture/source",g_alpha_off_draws,g_alpha_texture_draws,g_alpha_source_draws);
    trace3("ALPHA: draw counts other/mode switches",g_alpha_unknown_draws,g_alpha_mode_changes,0);
    trace3("TEX35: dumps/bytes/pitch corrections",g_dump35_count,g_dump35_bytes,g_pitch35_fixed);
    if(g_dump35 && g_dump35!=INVALID_HANDLE_VALUE)CloseHandle(g_dump35);
    g_dump35=0;
    if(g_draw38 && g_draw38!=INVALID_HANDLE_VALUE)CloseHandle(g_draw38);
    g_draw38=0;
    map_release_all();
    /* The currently bound GL name is owned by the persistent texture cache.
       Delete each cached object exactly once instead of only the last bound. */
    if(g_gl_ready && p_glDeleteTextures){
        U32 i;
        for(i=0;i<GL_TEX_CACHE_MAX;i++)if(g_gpu_tex[i].name)
            p_glDeleteTextures(1,&g_gpu_tex[i].name);
    }
    if(p_wglMakeCurrent)p_wglMakeCurrent(0,0);
    if(g_preview_context && p_wglDeleteContext)p_wglDeleteContext(g_preview_context);
    if(g_preview_window && g_preview_dc && p_ReleaseDC)p_ReleaseDC(g_preview_window,g_preview_dc);
    if(g_preview_window && p_DestroyWindow)p_DestroyWindow(g_preview_window);
    exclusive42_end();
    if(g_opengl32)FreeLibrary(g_opengl32);
    if(g_gdi32)FreeLibrary(g_gdi32);
    if(g_user32)FreeLibrary(g_user32);
    if(g_log && g_log!=INVALID_HANDLE_VALUE)CloseHandle(g_log);
    g_log=0;
    return S3D_OK;
}
U32 S3DTK_LinearToPhysical(U32 address) { trace3("LinearToPhysical",address,0,0); return address; }
U32 S3DTK_PhysicalToLinear(U32 address,U32 length) { trace3("PhysicalToLinear",address,length,0); return address; }
U32 S3DTK_EnterCritical(void) { return S3D_OK; }
U32 S3DTK_ReleaseCritical(void) { return S3D_OK; }
I32 S3DTK_GetLastError(void) { return 0; }
int STDCALL DllMain(void* instance,U32 reason,void* reserved) {
    (void)reserved;
    if(reason==1)g_instance=instance;
    return 1;
}
