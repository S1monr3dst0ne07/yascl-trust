



void eval_block(ast_prog_t* root, ast_block_t* body, scope_t* local)
{
}


word_t eval_call(ast_prog_t* root, char* name, word_t* params)
{
	ast_fndef_t* fn = lookup_fn(root, name);

	scope_t* local = malloc(sizeof(scope_t));

	// populate scope with parameter locals
	for (int i = 0; i < fn->params.count; i++)
		var_write(local, fn->params.items[i], params[i]);

	eval_block(root, fn->body, local);
}


