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

/* Background effects */

/* Enable background blur */
#define BLUR

/* Blur settings */
static const float blurScale = 0.25f;
static const float blurSigma = 12.0f;

/* Frosted glass tint */
static const char backgroundTint[] = "#171323";
static const float backgroundTintOpacity = 0.70f;

/* Color saturation (0.0 = grayscale, 1.0 = original) */
static const float backgroundSaturation = 0.65f;

/* border width in pixels */
static const int BORDER_WIDTH = 3;

/* PAM service that's used for authentication */
static const char* pam_service = "login";
