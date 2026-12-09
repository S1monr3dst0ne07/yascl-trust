
#define _GNU_SOURCE // for syscall
#include <asm/unistd_64.h>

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
	mem_init(0x1000000);

	chdir("yascl/");
	lex_tok_dir("lib");
	//lex_tok_dir("src");
	lex_tokenize("prg/hello.yap");

	parse_prog();

	word_t params[] = {(word_t)argc, (word_t)argv};
	word_t exit_code = eval_call("main", params);
	printf("exited with status code: %d\n", exit_code);
}



