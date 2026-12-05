
// we assume the base yascl compiler
// does not contain any syntax errors.
// hence the token stream can just be
// a list of char*.

typedef struct
{
	char** items;
	size_t count;
	size_t capacity;
} stream_t;


enum ct
{
	CT_NONE,
	CT_IDEN,
	CT_PAR,
	CT_EOS,
	CT_DQ,
	CT_SQ,
	CT_FMT,
	CT_SYM,
};

enum ct lex_get(char c)
{
	if (isdigit(c) || isalpha(c))
		return CT_IDEN;

	switch (c)
	{
		case '_': 
		case ':': 
			return CT_IDEN;
		case '{':
		case '}':
		case '(':
		case ')':
		case '[':
		case ']':
			return CT_PAR;
		case ';':
			return CT_EOS;
		case 34: return CT_DQ;
		case 39: return CT_SQ;
		case ' ':
		case '\n':
		case '\t':
		case '\0':
			return CT_FMT;
		default:
			return CT_SYM;
	}
}



stream_t lex_tokenize(const char* path)
{
	FILE* fd = fopen(path, "r");
	stream_t stream = {0};

	bool state_comment = false;
	bool state_string  = false;
	bool state_char    = false;
	enum ct last = CT_NONE;

	char buffer[4096];
	char* iter = buffer;

	char c;
	while ((c = fgetc(fd)) != EOF)
	{
		enum ct curr = lex_get(c);

		state_comment |= (strcmp(buffer, "//") == 0) & !state_string;
		state_string ^= (last == CT_DQ);
		state_char   ^= (last == CT_SQ);

		bool trans  = (curr != last) | (last == CT_PAR);
		bool unlock = !state_comment && !state_string && !state_char;

		if (trans && unlock)
		{
			if (last != CT_NONE && last != CT_FMT)
				da_append(&stream, strdup(buffer));
			iter = buffer;
		}

		if (c == '\n' && !state_comment)
		{
			iter = buffer;
			state_comment = false;
			state_string  = false;
			state_char    = false;
		}

		if (curr != CT_SQ && curr != CT_DQ)
		{
			*iter++ = c;
			*iter   = '\0';
		}

		last = curr;
	}

	return stream;
}





