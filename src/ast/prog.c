



fndef_t fns[4096];



void prog_parse(stream_t stream)
{
	prog_t prog = {0};

	while (lex_has(stream))
	{
		char* content = lex_peek(stream);

		/**/ if (strcmp(content, "fn" ) == 0)
			da_append(&prog.fns, fndef_parse(stream, ctx));
		else if (strcmp(content, "seq") == 0)
			prog_parse_seq(stream);
		else if (strcmp(content, "use")
		{
			// ignore 
			lex_pop();
			lex_pop();
		}
	}

}





