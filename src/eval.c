

word_t eval_call   (ast_fndef_t* name, word_t* params);
word_t eval_syscall(                   word_t* params);
word_t load_expr(ast_expr_t* node);

word_t load_call(ast_call_t* node)
{
	int param_count = node->params.count;
	word_t params[7] = { 0 };

	for (int i = 0; i < param_count; i++)
		params[i] = load_expr(node->params.items[i]);

	if (!node->armor)
	if (strcmp(node->target, "syscall") == 0) node->syscall = true;
	else                                      node->ptr = fn_lookup(node->target);

	node->armor = true;

	return node->syscall ? eval_syscall(params) : eval_call(node->ptr, params);
}

word_t load_meta(ast_leaf_t* node)
{
	if (node->armor) return node->ptr;

	char* name = node->value;
	var_t* v = var_lookup(name);
	if (v) return v->value;

	node->ptr   = const_read(name);
	node->armor = true;
	return node->ptr;
}

word_t load_string(ast_leaf_t* node)
{
	if (node->ptr == 0)
	{
		char* string = (char*)node->value;
		size_t len = strlen(node->value) + 1;
		char* container = calloc(len, 8);
		for (int i = 0; i < len; i++)
			container[i << 3] = string[i];
		node->ptr = (word_t)container;
	}
	return node->ptr;
}
word_t load_array(ast_array_t* node)
{
	size_t count = node->elems.count;
	if (node->ptr == 0)
		node->ptr = (word_t)malloc(count << 3);
	for (int i = 0; i < count; i++)
		((word_t*)node->ptr)[i] = load_expr(node->elems.items[i]);
	return node->ptr;
}

word_t load_leaf(ast_leaf_t* node)
{
	switch (node->kind)
	{
		case LK_NUMBER : return (uint64_t)node->value;
		case LK_CALL   : return load_call(node->value);
		case LK_META   : return load_meta(node);
		case LK_STRING : return load_string(node);
		case LK_ARRAY  : return load_array (node->value);
		case LK_CHAR   : return (uint64_t)node->value;
		case LK_SUBEXPR: return load_expr(node->value);
	}
}

word_t load_expr(ast_expr_t* node)
{
	word_t left  = load_leaf(node->left);
	if (node->op == EO_NONE)
		return left;

	word_t    right = load_expr(node->right);
	uint64_t* ptr   = (uint64_t*)(left + (right << 3));

	switch (node->op)
	{
		case EO_ADD        : return left +  right;
		case EO_SUB        : return left -  right;
		case EO_DOT        : return (word_t) *ptr;
		case EO_DOUBLE_DOT : return (word_t)  ptr;
		case EO_EQUAL      : return left == right;
		case EO_NOT_EQUAL  : return left != right;
		case EO_LESSER     : return left <  right;
		case EO_GREATER    : return left >  right;
		case EO_MUL        : return left *  right;
		case EO_DIV        : return left /  right;
		case EO_AND        : return left &  right;
		case EO_OR         : return left |  right;
		case EO_XOR        : return left ^  right;
		case EO_SHIFT_RIGHT: return left >> right;
		case EO_SHIFT_LEFT : return left << right;
		case EO_MODULO     : return left %  right;
	}
}


void store_expr(ast_expr_t* node, word_t value);
void store_leaf(ast_leaf_t* node, word_t value)
{
	if (node->kind == LK_SUBEXPR)
	{
		store_expr(node->value, value);
		return;
	}

	assert (node->kind == LK_META);
	var_write(node->value, value);
}


void store_expr(ast_expr_t* node, word_t value)
{
	if (node->op == EO_NONE)
	{
		store_leaf(node->left, value);
		return;
	}

	assert (node->op == EO_DOT);

	word_t    left  = load_leaf(node->left );
	word_t    right = load_expr(node->right);
	uint64_t* ptr   = (uint64_t*)(left + (right << 3));

	*ptr = value;
}

void eval_put(ast_put_t* node)
{
	word_t tmp = load_expr(node->src);
	store_expr(node->dst, tmp);
}
void eval_return(ast_return_t* node)
{
	local->ret_value = load_expr(node->value);
	local->need_exit = true;
}
void eval_jump(ast_jump_t* node)
{
	if (!node->target_acquired)
		node->target_counter = lab_lookup(node->target);
	node->target_acquired = true;
	
	if ((node->cond == NULL) || load_expr(node->cond))
		local->counter = node->target_counter;
	
}
void eval_static(ast_static_t* node)
{
	if (node->ptr == 0)
		node->ptr = (word_t)malloc(load_expr(node->words) << 3);
	store_expr(node->expr, node->ptr);
}


word_t eval_stmt(ast_stmt_t* stmt)
{
	switch (stmt->kind)
	{
		case SK_PUT    : eval_put   (stmt->mesa); break;
		case SK_RETURN : eval_return(stmt->mesa); break;
		case SK_JUMP   : eval_jump  (stmt->mesa); break;
		case SK_STATIC : eval_static(stmt->mesa); break;
		case SK_INPLACE: load_expr  (stmt->mesa); break;
	}
}


void eval_block(ast_block_t* body)
{
	while (local->counter < body->stmts.count && !local->need_exit)
		eval_stmt(body->stmts.items[local->counter++]);
}

word_t eval_syscall(word_t* p)
{
	// we need to intercept sys_brk
	// to redirect it to mem_core
	if (p[0] == __NR_brk)
		return mem_break(p[1]);

	return syscall(p[0],p[1],p[2],p[3],p[4],p[5],p[6]);
}

word_t eval_call(ast_fndef_t* fn, word_t* params)
{
	scope_enter(fn->body);

	// populate scope with parameter locals
	for (int i = 0; i < fn->params.count; i++)
		var_write(fn->params.items[i], params[i]);

	eval_block(fn->body);
	word_t ret_value = local->ret_value;

	scope_leave();
	return ret_value;
}


