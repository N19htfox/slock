/*Font settings for the time text*/
static const float textsize=64.0;
static const char* textfamily="serif";
static const char textcolor[] = "#e0e0e0";
static const char *timeformat = "%m/%d/%Y %H:%M:%S";

static const char *colorname[NUMCOLS] = {
	[INIT] =   "black",     /* after initialization */
	[INPUT] =  "#005577",   /* during input */
	[FAILED] = "#CC3333",   /* wrong password */
	[PAM] =    "#9400D3",   /* waiting for PAM */
};

/* treat a cleared input like a wrong password (color) */
static const int failonclear = 1;

/*Enable blur*/
#define BLUR

/*Set blur radius*/
static const int blurRadius=5;

/*Enable Pixelation*/
//#define PIXELATION

/*Set pixelation radius*/
static const int pixelSize=0;

/* border width in pixels */
static const int BORDER_WIDTH = 4;

/* PAM service that's used for authentication */
static const char* pam_service = "login";
