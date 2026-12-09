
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
#include "eval.c"

int main(int argc, char** argv)
{
	mem_size = 0x1000;
	mem_core = malloc(mem_size);

	chdir("yascl/");
	lex_tok_dir("src");
	lex_tok_dir("lib");
	parse_prog();

	//word_t params[] = {(word_t)argc, (word_t)argv};
	//eval_call("main", params);
	
}



