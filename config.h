/* See LICENSE file for copyright and license details. */

/* Constants */
#define TERMINAL "st"

/* appearance */
static const unsigned int borderpx  = 0;        /* border pixel of windows */
static const unsigned int snap      = 32;       /* snap pixel */
static const unsigned int gappih    = 2;	/* horiz inner gap between windows */
static const unsigned int gappiv    = 2;	/* vert inner gap between windows */
static const unsigned int gappoh    = 2;	/* horiz outer gap between windows and screen edge */
static const unsigned int gappov    = 2;	/* vert outer gap between windows and screen edge */
static const double activeopacity   = 1.0;	/* focused window */
static const double inactiveopacity = 0.9;	/* unfocused windows */
static       int smartgaps          = 0;        /* 1 means no outer gap when there is only one window */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { "JetBrainsMono NF:size=10" };
static const char dmenufont[]       = "JetBrainsMono NF:size=10";

static const char *colors[][3] = {
    /*                   fg         bg         border */
    [SchemeNorm]     = { "#c0caf5", "#16161e", "#000000" }, /* window border (unfocused) */
    [SchemeSel]      = { "#c0caf5", "#16161e", "#000000" }, /* window border (focused) */
    [SchemeStatus]   = { "#c0caf5", "#16161e", "#000000" }, /* status text */
    [SchemeTagsSel]  = { "#c0caf5", "#292e42", "#000000" }, /* selected tag: colored number */
    [SchemeTagsNorm] = { "#565f89", "#16161e", "#000000" }, /* other tags: dim */
    [SchemeInfoSel]  = { "#c0caf5", "#16161e", "#000000" }, /* window title */
    [SchemeInfoNorm] = { "#565f89", "#16161e", "#000000" }, /* window title, nothing focused */
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
   /* class      instance    title       tags mask     isfloating   isfullscreen   monitor */
   { "Gimp",     NULL,       NULL,       0,            1,           0,             -1 },
   { "Firefox",  NULL,       NULL,       1 << 8,       0,           0,             -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

#define FORCE_VSPLIT 1  /* nrowgrid layout: force two clients to always split vertically */
#include "vanitygaps.c"
#include <X11/XF86keysym.h>

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
    { "[@]",      spiral },
    { "[\\]",     dwindle },
    { "H[]",      deck },
    { "TTT",      bstack },
    { "===",      bstackhoriz },
    { "HHH",      grid },
    { "###",      nrowgrid },
    { "---",      horizgrid },
    { ":::",      gaplessgrid },
    { "|M|",      centeredmaster },
    { ">M>",      centeredfloatingmaster },
    { "><>",      NULL },    /* no layout function means floating behavior */
    { NULL,       NULL },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }
#define STATUSBAR "dwmblocks"

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = {
    "dmenu_run",
    "-m", dmenumon,
    "-fn", dmenufont,
    "-nb", "#16161e",
    "-nf", "#c0caf5",
    "-sb", "#292e42",
    "-sf", "#c0caf5",
    NULL
};

/* commands */
static const char *termcmd[]  = { TERMINAL, NULL };
static const char *lfcmd[]  = { TERMINAL, "-e", "lfub", NULL };

/* statusbar scripts */
/* Volume */
static const char *volup[]   = { "sb-volume", "up", NULL };
static const char *voldown[] = { "sb-volume", "down", NULL };
static const char *volmute[] = { "sb-volume", "mute", NULL };

/* Microphone */
static const char *mictoggle[] = { "sb-mic", "toggle", NULL };

/* Brightness */
static const char *brightup[]   = { "sb-brightness", "up", NULL };
static const char *brightdown[] = { "sb-brightness", "down", NULL };

/* Lock screen */
static const char *lockcmd[] = { "slock", NULL };

/* Screenshot */
static const char *shot_region[]  = { "screenshot", "region",  NULL };
static const char *shot_window[]  = { "screenshot", "window",  NULL };
static const char *shot_monitor[] = { "screenshot", "monitor", NULL };

static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_space,  spawn,	   {.v = dmenucmd } },
	{ MODKEY,			XK_q,	   spawn,          {.v = termcmd } },
	{ MODKEY,			XK_e,	   spawn,          {.v = lfcmd } },
	{ MODKEY,			XK_w,      killclient,     {0} },
	{ MODKEY,			XK_f,      togglefullscr,  {0} },
	{ MODKEY,			XK_c,	   spawn,	   SHCMD("clipmenu -vi -i -l 15") },
	{ MODKEY,			XK_p,	   spawn,	   {.v = (const char*[]){ "passmenu", NULL } } }, 
	{ MODKEY,			XK_grave,  spawn,	   {.v = (const char*[]){ "dmenuunicode", NULL } } },
	{ MODKEY|ShiftMask,		XK_n,      spawn,          SHCMD(TERMINAL " -e newsboat ; pkill -RTMIN+6 dwmblocks") },
	{ MODKEY,			XK_BackSpace,  spawn,      {.v = (const char*[]){ "sysact", NULL } } },
	{ MODKEY|ShiftMask,		XK_BackSpace,  spawn,      {.v = (const char*[]){ "sysact", NULL } } },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_Return, zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY|ShiftMask,             XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_n,	   setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY,			XK_F3,         spawn,                  {.v = (const char*[]){ "displayselect", NULL } } },
	{ MODKEY,			XK_F9,         spawn,                  {.v = (const char*[]){ "mounter", NULL } } },
	{ MODKEY,			XK_F10,        spawn,                  {.v = (const char*[]){ "unmounter", NULL } } },

	/* gaps */
	{ MODKEY,                       XK_equal,  incrgaps,       {.i = +1 } },
	{ MODKEY,                       XK_minus,  incrgaps,       {.i = -1 } },
	{ MODKEY,                       XK_g,      togglegaps,     {0} },
	{ MODKEY|ShiftMask,             XK_g,      defaultgaps,    {0} },

	/* lock */
	{ MODKEY,			XK_x,			 spawn, {.v = lockcmd} },

	/* statusbar */
	{ 0,				XF86XK_AudioRaiseVolume, spawn, {.v = volup} },
	{ 0,				XF86XK_AudioLowerVolume, spawn, {.v = voldown} },
	{ 0,				XF86XK_AudioMute,	 spawn, {.v = volmute} },
	{ 0,				XF86XK_AudioMicMute,	 spawn, {.v = mictoggle} },
	{ 0,				XF86XK_MonBrightnessUp,	 spawn, {.v = brightup} },
	{ 0,				XF86XK_MonBrightnessDown,spawn, {.v = brightdown} },

	/* screenshot */
	{ 0,				XK_Print,  spawn,	   {.v = shot_monitor } },
	{ ShiftMask,			XK_Print,  spawn,	   {.v = shot_region  } },
	{ MODKEY,			XK_Print,  spawn,	   {.v = shot_window  } },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button1,        sigstatusbar,   {.i = 1} },
	{ ClkStatusText,        0,              Button2,        sigstatusbar,   {.i = 2} },
	{ ClkStatusText,        0,              Button3,        sigstatusbar,   {.i = 3} },
	{ ClkStatusText,        0,              Button4,        sigstatusbar,   {.i = 4} },
	{ ClkStatusText,        0,              Button5,        sigstatusbar,   {.i = 5} },
	{ ClkStatusText,        0,              6,              sigstatusbar,   {.i = 6} },
	{ ClkStatusText,        0,              7,              sigstatusbar,   {.i = 7} },
	{ ClkStatusText,        0,              8,              sigstatusbar,   {.i = 8} },
	{ ClkStatusText,        0,              9,              sigstatusbar,   {.i = 9} },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

