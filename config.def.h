/*Font settings for the time text*/
static const char textcolor[] = "#d0d0ff";
static const float textopacity=0.6;
static const char *timefonts[] = {
    "Source Sans 3:size=100:style=Bold",
    "Source Sans 3:size=60:style=Bold",
};

typedef struct
{
    int font_index;
    const char *text;
} textspan;

static const textspan timestrings[] = {
    { 0, "%H:%M:%S" },
    { 1, "%A, %B %-d" },
};

static const char *colorname[NUMCOLS] = {
	[INIT] =   "black",     /* after initialization */
	[INPUT] =  "#8080ff",   /* during input */
	[FAILED] = "#ff50a0",   /* wrong password */
	[PAM] =    "#8088a0",   /* waiting for PAM */
};

/* treat a cleared input like a wrong password (color) */
static const int failonclear = 0;

/*Enable blur*/
#define BLUR

/*Set blur radius*/
static const int blurRadius=100;

/*Enable Pixelation*/
//#define PIXELATION

/*Set pixelation radius*/
static const int pixelSize=0;

/* border width in pixels */
static const int BORDER_WIDTH = 3;

/* PAM service that's used for authentication */
static const char* pam_service = "login";
