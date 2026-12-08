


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


