
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <unistd.h>

#include "common.c"
#include "lex.c"


int main(void)
{
	chdir("yascl/");
	stream_t stream = lex_tokenize("src/main.yap");

	printf("%d\n", stream.count);
	for (int i = 0; i < stream.count; i++)
	{
		printf("%s\n", stream.items[i]);
	}

	return 0;
}



