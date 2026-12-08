

void eval_put   (ast_put_t* node) { }
void eval_return(ast_put_t* node) { }
void eval_jump  (ast_put_t* node) { }
void eval_static(ast_put_t* node) { }
void eval_expr  (ast_put_t* node) { }



word_t eval_stmt(ast_stmt_t* stmt)
{
	switch (stmt->kind)
	{
		case SK_PUT    : eval_put   (stmt->mesa); break;
		case SK_RETURN : eval_return(stmt->mesa); break;
		case SK_JUMP   : eval_jump  (stmt->mesa); break;
		case SK_STATIC : eval_static(stmt->mesa); break;
		case SK_INPLACE: eval_expr  (stmt->mesa); break;
	}
}


void eval_block(ast_block_t* body)
{
	int counter = local->counter;
	while (counter < body->stmts.count && !local->need_exit)
		eval_stmt(body->stmts.items[counter++]);
}


word_t eval_call(char* name, word_t* params)
{
	scope_enter();
	ast_fndef_t* fn = lookup_fn(name);

	// populate scope with parameter locals
	for (int i = 0; i < fn->params.count; i++)
		var_write(fn->params.items[i], params[i]);

	eval_block(fn->body);
	word_t ret_value = local->ret_value;

	scope_leave();
	return ret_value;
}


