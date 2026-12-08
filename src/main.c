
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
	chdir("yascl/");
	lex_tok_dir("src");
	ast_prog_t* root = parse_prog();

	word_t params[] = {(word_t)argc, (word_t)argv};
	eval_call(root, "main", params);
	
}



