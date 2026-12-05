
// based on yascl's Dyn
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct
{
	size_t size;
	size_t cap;
	void** ptr;
}* dyn_t;

size_t DynSize(dyn_t list) { return list->size; }
void*  DynPtr (dyn_t list) { return list->ptr;  }


dyn_t DynCreate()
{
	dyn_t list = malloc(sizeof(dyn_t));
	list->size = 0;
	list->cap  = 1;
	list->ptr  = malloc(1);
	return list;
}

bool DynRecap(dyn_t list, size_t cap)
{
	if (cap < list->size) return false;

	void* new = malloc(cap);
	memcpy(new, list->ptr, list->size);

	free(list->ptr);
	list->cap = cap;
	list->ptr = new;

	return true;
}

void DynEnsureSize(dyn_t list, size_t size)
{
	if (size <= list->cap) return;
	DynRecap(list, list->cap * 2);
}

void DynPush(dyn_t list, void* elem)
{
	DynEnsureSize(list, list->size + 1);
	list->ptr[list->size++] = elem;
}

void DynMerge(dyn_t list, dyn_t other)
{
	size_t list_size  = DynSize(list );
	size_t other_size = DynSize(other);
	size_t new_size   = list_size + other_size;
	DynEnsureSize(list, new_size);

	memcpy(
		list->ptr + list->size,
		other->ptr,
		other->size
	);

	list->size = new_size;
}



