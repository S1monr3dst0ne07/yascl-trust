
// we assume the base yascl compiler
// does not contain any syntax errors.
// hence the token stream can just be
// a list of char*.

da_anon_struct(char*) 
lex_tokens;
size_t lex_index = 0;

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
} lex_get(char c)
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


void lex_tokenize(const char* path)
{
	FILE* fd = fopen(path, "r");
	printf("using: %s\n", path);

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

		bool trans  = (curr != last) || (last == CT_PAR);
		bool unlock = !state_comment && !state_string && !state_char;

		if (trans && unlock)
		{
			if (last != CT_NONE && last != CT_FMT)
				da_append(&lex_tokens, strdup(buffer));
			iter = buffer;
		}

		if (c == '\n' && state_comment)
		{
			iter = buffer;
			state_comment = false;
			state_string  = false;
			state_char    = false;
		}

		*iter++ = c;
		*iter   = '\0';
		last = curr;
	}
}

void lex_tok_dir(const char* path)
{
	DIR* dir = opendir(path);
	struct dirent* entry;

	char subpath[4096];

	while ((entry = readdir(dir)) != NULL)
	{
		if (strcmp(entry->d_name, "." ) == 0) continue;
		if (strcmp(entry->d_name, "..") == 0) continue;

		char*  name = entry->d_name;
		size_t len  = strlen(name);
		snprintf(subpath, sizeof(subpath), "%s/%s", path, name);
		
		bool is_src_file = len > 4 && strcmp(name + len - 4, ".yap") == 0;
		if  (is_src_file) lex_tokenize(subpath);
		else              lex_tok_dir (subpath);
	}
	closedir(dir);
}


bool  lex_has () { return lex_index < lex_tokens.count;  }
char* lex_pop () { return lex_tokens.items[lex_index++]; }
char* lex_peek() { return lex_tokens.items[lex_index];   }
void  lex_expect(char* ref)
{
	assert(strcmp(ref, lex_pop()) == 0 && "lex_expect");
}


