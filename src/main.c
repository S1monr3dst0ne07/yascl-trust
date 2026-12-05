
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>
#include <assert.h>
#include <dirent.h>

#include "common.c"
#include "lex.c"
//#include "ast/prog.c"


int main(void)
{
	chdir("yascl/");
	lex_tok_dir("src");
	//prog_parse(stream, ctx);

	for (int i = 0; i < lex_limit; i++)
		printf("%s\n", lex_tokens[i]);

	return 0;
}



