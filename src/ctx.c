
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

	assert(false && "fn_lookup");
}



typedef struct
{
	char* name;
	word_t value;
} var_t;
typedef struct
{
	// local variables
	da_anon_struct(var_t) vars;

	// program counter
	word_t counter;

	// return flags
	bool   need_exit;
	word_t ret_value;

	// block assocated with scope,
	// needed for lab_lookup
	ast_block_t* curr;
} scope_t;

da_anon_struct(scope_t*) outer;
scope_t* local = NULL;


void scope_enter(ast_block_t* curr)
{
	da_append(&outer, local);

	local = malloc(sizeof(scope_t));
	memset(local, 0, sizeof(scope_t));

	local->curr = curr;
}
void scope_leave()
{
	free(local->vars.items);
	free(local);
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


size_t lab_lookup(char* name)
{
	ast_block_t* body = local->curr;
	for (int i = 0; i < body->stmts.count; i++)
	{
		ast_stmt_t* stmt = body->stmts.items[i];
		if (stmt->kind != SK_LAB) continue;

		ast_lab_t* lab = stmt->mesa;
		if (strcmp(lab->name, name)) continue;
		return i;
	}
	assert(false && "lab_lookup");
}


uint8_t* mem_core = NULL;
uint8_t* mem_brk  = NULL;
uint8_t* mem_end;

void mem_init(size_t size)
{
	mem_core = malloc(size);
	mem_brk  = mem_core;
	mem_end  = mem_core + size;
}

word_t mem_break(word_t addr)
{
	word_t word_mem_brk = (word_t)mem_brk;

	assert((uint8_t*)addr < mem_end && "OUT OFF MEMORY");

	if (addr == 0) return word_mem_brk;
	mem_brk = (uint8_t*)addr;
	return word_mem_brk;
}

