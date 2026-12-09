


typedef struct 
{
	char*    name;
	uint64_t value;
} global_const_entry_t;

da_anon_struct(global_const_entry_t)
global_consts;


void const_reg(char* name, uint64_t value)
{
	da_append(&global_consts, ((global_const_entry_t) {
		.name  = name,
		.value = value,
	}));
}

uint64_t const_read(char* name)
{
	for (int i = 0; i < global_consts.count; i++)
	{
		global_const_entry_t* ent = &global_consts.items[i];
		if (strcmp(name, ent->name) == 0) return ent->value;
	}

	assert(false && "lookup_const");
}

ast_fndef_t* fn_lookup(char* name)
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

	// program counter
	word_t counter;

	bool   need_exit;
	word_t ret_value;
} scope_t;

da_anon_struct(scope_t*) outer;
scope_t* local = NULL;


void scope_enter()
{
	da_append(&outer, local);

	local = malloc(sizeof(scope_t));
	memset(local, 0, sizeof(scope_t));
}
void scope_leave()
{
	local = outer.items[--outer.count];
}


var_t* var_lookup(char* name)
{
	if (local == NULL) return NULL;
	for (int i = 0; i < local->vars.count; i++)
	{
		var_t* v = &local->vars.items[i];
		if (strcmp(v->name, name) == 0)
			return v;
	}
	return NULL;
}

void var_write(char* name, word_t value)
{
	var_t* v = var_lookup(name);
	if (v) v->value = value;
	else
		da_append(&local->vars, ((var_t) {
			.name  = name,
			.value = value,
		}));
}

word_t var_read(char* name)
{
	var_t* v = var_lookup(name);
	return v->value;
}




uint8_t* mem_core;
size_t   mem_size;

void mem_grow(size_t by)
{
	mem_size += by;
	mem_core = realloc(mem_core, mem_size);
}

word_t mem_read(word_t ptr)
{
	if (ptr >= mem_size) 
		mem_grow((ptr - mem_size) + 1);

	return mem_core[ptr];
}
void mem_write(word_t ptr, word_t value)
{
	if (ptr >= mem_size) 
		mem_grow((ptr - mem_size) + 1);

	mem_core[ptr] = value;
}




