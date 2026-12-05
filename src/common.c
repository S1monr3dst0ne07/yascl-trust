

// yay for strdup not being in c99
char* strdup(const char* src)
{
	size_t len = strlen(src);
	char* dst = malloc(len+1);
	dst[len] = '\0';
	memcpy(dst, src, len);
	return dst;
}

// tsoding san?! w-what are you doing?
// mmmhh~ mmmphhh~ mmmmmhhh~
#define da_append(xs, x)                          \
    do {                                          \
        if ((xs)->count >= (xs)->capacity) {      \
            if  ((xs)->capacity == 0)             \
                 (xs)->capacity  = 16;            \
            else (xs)->capacity *= 2;             \
            (xs)->items = realloc((xs)->items,    \
            (xs)->capacity*sizeof(*(xs)->items)); \
        }                                         \
        (xs)->items[(xs)->count++] = (x);         \
    } while (0)



