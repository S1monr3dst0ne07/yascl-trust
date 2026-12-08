


typedef struct 
{
	char*    name;
	uint64_t value;
} global_const_entry_t;

da_anon_struct(global_const_entry_t)
global_consts;


void reg_const(char* name, uint64_t value)
{
	da_append(&global_consts, ((global_const_entry_t) {
		.name  = name,
		.value = value,
	}));
}

uint64_t lookup_const(char* name)
{
	for (int i = 0; i < global_consts.count; i++)
	{
		global_const_entry_t* ent = &global_consts.items[i];
		if (strcmp(name, ent->name) == 0) return ent->value;
	}

	assert(false && "lookup_const");
}

ast_fndef_t* lookup_fn(ast_prog_t* root, char* name)
{
	for (int i = 0; i < root->fns.count; i++)
	{
		ast_fndef_t* fn = root->fns.items[i];
		if (strcmp(fn->name, name) == 0) return fn;
	}

	assert(false && "lookup_fn");
}



typedef struct
{
	char* name;
	word_t value;
} var_t;
typedef struct
{
	da_anon_struct(var_t) vars;
} scope_t;

var_t* var_lookup(scope_t* local, char* name)
{
	for (int i = 0; i < local->vars.count; i++)
	{
		var_t* v = &local->vars.items[i];
		if (strcmp(v->name, name) == 0)
			return v;
	}
	return NULL;
}

void var_write(scope_t* local, char* name, word_t value)
{
	var_t* v = var_lookup(local, name);
	if (v) v->value = value;
	else
		da_append(&local->vars, ((var_t) {
			.name  = name,
			.value = value,
		}));
}

word_t var_read(scope_t* local, char* name)
{
	var_t* v = var_lookup(local, name);
	return v->value;
}




