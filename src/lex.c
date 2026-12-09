
// we assume the base yascl compiler
// does not contain any syntax errors.
// hence the token stream can just be
// a list of char*.

da_anon_struct(char*) lex_paths;
da_anon_struct(char*) lex_tokens;
size_t lex_index = 0;

enum ct { CT_NONE, CT_IDEN, CT_PAR, CT_EOS, CT_DQ, CT_SQ, CT_FMT, CT_SYM } 
lex_get(char c)
{
	if (isdigit(c) || isalpha(c)) return CT_IDEN;
	switch (c)
	{
		case  '_': case ':':                                         return CT_IDEN;
		case  '{': case '}': case '(': case ')': case '[': case ']': return CT_PAR;
		case  ';':                                                   return CT_EOS;
		case  '"':                                                   return CT_DQ;
		case '\'':                                                   return CT_SQ;
		case  ' ': case '\n': case '\t': case '\0':                  return CT_FMT;
		default  :                                                   return CT_SYM;
	}
}

bool lex_path_done(char* name)
{
	for (int i = 0; i < lex_paths.count; i++)
		if (strcmp(name, lex_paths.items[i]) == 0) return true;
	return false;
}

void lex_tokenize(char* path)
{
	FILE* fd = fopen(path, "r");
	assert(fd != NULL);

	if (lex_path_done(path)) return;
	da_append(&lex_paths, path);
	printf("meta using: %s\n", path);

	bool state_comment = false;
	bool state_string  = false;
	bool state_char    = false;
	enum ct last = CT_NONE;

	bool last_state_escape = false;
	bool curr_state_escape = false;

	char buffer[4096] = { 0 };
	char* iter = buffer;

	char c;
	while ((c = fgetc(fd)) != EOF)
	{
		enum ct curr = lex_get(c);

		if (!last_state_escape)
		{
			state_comment |= (strcmp(buffer, "//") == 0) & !state_string;
			state_string ^= (last == CT_DQ) && !state_char;
			state_char   ^= (last == CT_SQ) && !state_string;
		}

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

		last_state_escape = curr_state_escape;
		curr_state_escape = (c == '\\') && !curr_state_escape;
	}
	fclose(fd);
}

bool  lex_has () { return lex_index < lex_tokens.count;  }
char* lex_pop () { return lex_tokens.items[lex_index++]; }
char* lex_peek() { return lex_tokens.items[lex_index];   }
void  lex_expect(char* ref)
{
	assert(strcmp(ref, lex_pop()) == 0);
}


