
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
#include "da.c"
#include "lex.c"
#include "ast.c"
#include "ctx.c"
#include "parse.c"

int main(void)
{
	chdir("yascl/");
	lex_tok_dir("src");
	prog_parse();

	return 0;
}



