

ast_fndef_t* fndef_parse() {}



void prog_parse_seq()
{
	lex_expect("seq");
	lex_expect("{");
	uint64_t i = 0;
	while (lex_peek()[0] != '}')
	{
		char* name = lex_pop();

		if (lex_peek()[0] == '=')
		{
			lex_expect("=");
			i = atoi(lex_pop());
			if (lex_peek()[0] == ',')
				lex_pop();
		}

		reg_const(name, i);
	}
	lex_expect("}");
}

void prog_parse_use()
{
	lex_expect("use");
	lex_pop();
	lex_expect(";");
}

ast_prog_t* prog_parse()
{
	mknode(ast_prog_t, prog);

	while (lex_has())
	{
		char* content = lex_peek();

		/**/ if (strcmp(content, "fn" ) == 0)
			da_append(&prog->fns, fndef_parse());
		else if (strcmp(content, "seq") == 0)
			prog_parse_seq();
		else if (strcmp(content, "use") == 0)
			prog_parse_use();
	}

	return prog;
}





