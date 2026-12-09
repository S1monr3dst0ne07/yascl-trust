
ast_expr_t* parse_expr();

ast_array_t* parse_array()
{
	mknode(ast_array_t);
	while (lex_peek()[0] != ']')
	{
		da_append(&node->elems, parse_expr());
		if (lex_peek()[0] == ',') lex_pop();
	}
	lex_expect("]");
	return node;
}

ast_call_t* parse_call(char* name)
{
	mknode(ast_call_t);
	node->target = name;
	lex_expect("(");
	while (lex_peek()[0] != ')')
	{
		da_append(&node->params, parse_expr());
		if (lex_peek()[0] == ',') lex_pop();
	}
	lex_expect(")");
	return node;
}


ast_leaf_t* parse_leaf()
{
	mknode(ast_leaf_t);

	char* token = lex_pop ();
	char* next  = lex_peek();
	char  first = token[0];

	/**/ if (first ==  '\'') node->kind = LK_CHAR;
	else if (first ==   '"') node->kind = LK_STRING;
	else if (first ==   '(') node->kind = LK_SUBEXPR;
	else if (first ==   '[') node->kind = LK_ARRAY;
	else if (isdigit(first)) node->kind = LK_NUMBER;
	else if (*next ==   '(') node->kind = LK_CALL;
	else                     node->kind = LK_META;

	#define castvoid(x) ((void*)(uint64_t)x)
	#define unquote                                                \
		token++;                       /* cut off opening quote */ \
		token[strlen(token)-1] = '\0'; /* cut off closing quote */ \
		unescape(token);

	switch (node->kind)
	{
		case LK_CHAR:;
			unquote
			node->value = castvoid(token[0]);
			break;
		case LK_STRING:;
			unquote
			node->value = token;
			break;
		case LK_SUBEXPR:;
			node->value = parse_expr();
			lex_expect(")");
			break;
		case LK_ARRAY:;
			node->value = parse_array();
			break;
		case LK_CALL:;
			node->value = parse_call(token);
			break;
		case LK_NUMBER:;
			int base = 10;
			if (strlen(token) > 1)
			{
				/**/ if (token[1] == 'x') base = 16;
				else if (token[1] == 'b') base = 2;
			}
			if (base != 10) token += 2;
			uint64_t number = strtol(token, NULL, base);
			node->value     = castvoid(number);
			break;
		case LK_META:;
			node->value = token;
			break;
	}
	
	return node;
}


enum expr_op parse_op()
{
	char* op = lex_peek();
	/**/ if (strcmp(op, "+" ) == 0) return EO_ADD;
	else if (strcmp(op, "-" ) == 0) return EO_SUB;
	else if (strcmp(op, "." ) == 0) return EO_DOT;
	else if (strcmp(op, ":" ) == 0) return EO_DOUBLE_DOT;
	else if (strcmp(op, "==") == 0) return EO_EQUAL;
	else if (strcmp(op, "!=") == 0) return EO_NOT_EQUAL;
	else if (strcmp(op, "<" ) == 0) return EO_LESSER;
	else if (strcmp(op, ">" ) == 0) return EO_GREATER;
	else if (strcmp(op, "*" ) == 0) return EO_MUL;
	else if (strcmp(op, "/" ) == 0) return EO_DIV;
	else if (strcmp(op, "&" ) == 0) return EO_AND;
	else if (strcmp(op, "|" ) == 0) return EO_OR;
	else if (strcmp(op, "^" ) == 0) return EO_XOR;
	else if (strcmp(op, ">>") == 0) return EO_SHIFT_RIGHT;
	else if (strcmp(op, "<<") == 0) return EO_SHIFT_LEFT;
	else if (strcmp(op, "%" ) == 0) return EO_MODULO;

	// we don't care about these...
	else if (strcmp(op, "~+" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~-" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~*" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~/" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~%" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~<" ) == 0) return EO_FLOAT;
	else if (strcmp(op, "~>" ) == 0) return EO_FLOAT;
	
	return EO_NONE;
}

ast_expr_t* parse_expr()
{
	mknode(ast_expr_t);
	node->left = parse_leaf();
	node->op   = parse_op();

	if (node->op != EO_NONE)
	{
		lex_pop();
		node->right = parse_expr();
	}

	return node;
}


ast_put_t* parse_put()
{
	mknode(ast_put_t);
	lex_expect("put");
	node->dst = parse_expr();
	lex_expect("=");
	node->src = parse_expr();
	lex_expect(";");
	return node;
}
ast_return_t* parse_return()
{
	mknode(ast_return_t);
	lex_expect("return");
	node->value = parse_expr();
	lex_expect(";");
	return node;
}
ast_lab_t* parse_lab()
{
	mknode(ast_lab_t);
	lex_expect("lab");
	node->name = lex_pop();
	lex_expect(";");
	return node;
}
ast_jump_t* parse_jump()
{
	mknode(ast_jump_t);
	lex_expect("jump");
	node->target = lex_pop();
	node->cond   = NULL;
	if (lex_peek()[0] == '~')
	{
		lex_expect("~");
		node->cond = parse_expr();
	}
	lex_expect(";");
	return node;
}
ast_static_t* parse_static()
{
	mknode(ast_static_t);
	lex_expect("static");
	node->words = parse_expr();
	lex_expect("~");
	node->expr = parse_expr();
	lex_expect(";");
	return node;
}

ast_stmt_t* parse_stmt()
{
	char* prefix = lex_peek();
	mknode(ast_stmt_t);

	/**/ if (strcmp(prefix, "put"   ) == 0) node->kind = SK_PUT;
	else if (strcmp(prefix, "return") == 0) node->kind = SK_RETURN;
	else if (strcmp(prefix, "lab"   ) == 0) node->kind = SK_LAB;
	else if (strcmp(prefix, "jump"  ) == 0) node->kind = SK_JUMP;
	else if (strcmp(prefix, "static") == 0) node->kind = SK_STATIC;
	else                                    node->kind = SK_INPLACE;

	switch (node->kind)
	{
		case SK_PUT    : node->mesa = parse_put   ();                  break;
		case SK_RETURN : node->mesa = parse_return();                  break;
		case SK_LAB    : node->mesa = parse_lab   ();                  break;
		case SK_JUMP   : node->mesa = parse_jump  ();                  break;
		case SK_STATIC : node->mesa = parse_static();                  break;
		case SK_INPLACE: node->mesa = parse_expr  (); lex_expect(";"); break;
	}

	return node;
}

ast_block_t* parse_block()
{
	mknode(ast_block_t);
	lex_expect("{");
	while (lex_peek()[0] != '}')
		da_append(&node->stmts, parse_stmt());
	lex_expect("}");
	return node;
}


ast_fndef_t* parse_fndef()
{
	lex_expect("fn");
	mknode(ast_fndef_t);
	node->name = lex_pop();

	lex_expect("(");
	while (lex_peek()[0] != ')')
	{
		da_append(&node->params, lex_pop());
		if (lex_peek()[0] == ',') lex_pop();
	}
	lex_expect(")");

	node->body = parse_block();
	return node;
}

word_t load_expr(ast_expr_t* node);
void parse_seq()
{
	lex_expect("seq");
	char* name = lex_pop();
	lex_expect("{");
	uint64_t i = 0;
	while (lex_peek()[0] != '}')
	{
		char* field = lex_pop();

		if (lex_peek()[0] == '=')
		{
			lex_expect("=");
			ast_expr_t* expr = parse_expr();
			i = load_expr(expr);
		}
		if (lex_peek()[0] == ',')
			lex_pop();

		char iden[4096];
		sprintf(iden, "%s::%s", name, field);
		const_reg(strdup(iden), i++);
	}
	lex_expect("}");

	const_reg(name, i);
}

void parse_use()
{
	lex_expect("use");
	lex_pop();
}

ast_prog_t* parse_prog()
{
	mknode(ast_prog_t);

	while (lex_has())
	{
		char* content = lex_peek();

		/**/ if (strcmp(content, "fn" ) == 0)
			da_append(&node->fns, parse_fndef());
		else if (strcmp(content, "seq") == 0)
			parse_seq();
		else if (strcmp(content, "use") == 0)
			parse_use();
		else
			assert(false);
	}

	root = node;
}

