typedef uint64_t word_t;

// yay for strdup not being in c99
char* strdup(const char* src)
{
	size_t len = strlen(src);
	char* dst = malloc(len+1);
	dst[len] = '\0';
	memcpy(dst, src, len);
	return dst;
}


void unescape(char* str)
{
	char* iter = str;

	char c;
	while ((c = *str++))
		if (c != '\\') *iter++ = c;
		else switch (*str++)
		{
			case 'n'  : *iter++ = '\n'; break;
			case 'r'  : *iter++ = '\r'; break;
			case 't'  : *iter++ = '\t'; break;
			case '0'  : *iter++ = '\0'; break;
			case '"'  : *iter++ = '"' ; break;
			case '\'' : *iter++ = '\''; break;
			case '\\' : *iter++ = '\\'; break;
		}
	*iter++ = '\0';
}

void unquote(char** token)
{
	(*token)++;                        // cut off opening quote
	(*token)[strlen(*token)-1] = '\0'; // cut off closing quote
	unescape(*token);
}
