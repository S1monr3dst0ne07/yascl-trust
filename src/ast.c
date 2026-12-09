
enum leaf_kind
{
	LK_NUMBER,
	LK_CALL,
	LK_META,
	LK_STRING,
	LK_ARRAY,
	LK_CHAR,
	LK_SUBEXPR,
};


typedef struct
{
	void* value;
	word_t ptr;
	bool armor;
	enum leaf_kind kind;
} ast_leaf_t;


enum expr_op
{
	EO_NONE,
    EO_ADD,
    EO_SUB,
    EO_DOT,
    EO_DOUBLE_DOT,
    EO_EQUAL,
    EO_NOT_EQUAL,
    EO_LESSER,
    EO_GREATER,
    EO_MUL,
    EO_DIV,
    EO_AND,
    EO_OR,
    EO_XOR,
    EO_SHIFT_RIGHT,
    EO_SHIFT_LEFT,
    EO_MODULO,

    EO_FLOAT,
};
typedef struct ast_expr_s
{
	enum expr_op op;

	       ast_leaf_t* left;
	struct ast_expr_s* right;
} ast_expr_t;


typedef struct
{
	da_anon_struct(ast_expr_t*) elems;
	word_t ptr;
} ast_array_t;

struct ast_fndef_s;
typedef struct
{
	char* target;
	da_anon_struct(ast_expr_t*) params;

	struct ast_fndef_s* ptr;
	bool armor;
	bool syscall;
} ast_call_t;


typedef struct
{
	word_t ptr;
	ast_expr_t* words;
	ast_expr_t* expr;
} ast_static_t;

typedef struct
{
	char* target;
	ast_expr_t* cond;

	bool   target_acquired;
	size_t target_counter;
} ast_jump_t;

typedef struct
{
	char* name;
} ast_lab_t;

typedef struct
{
	ast_expr_t* value;
} ast_return_t;

typedef struct
{
	ast_expr_t* dst;
	ast_expr_t* src;
} ast_put_t;

enum stmt_kind
{
	SK_PUT,
	SK_RETURN,
	SK_LAB,
	SK_JUMP,
	SK_STATIC,
	SK_INPLACE
};
typedef struct
{
	enum stmt_kind kind;
	void* mesa;
} ast_stmt_t;

typedef struct
{
	da_anon_struct(ast_stmt_t*) stmts;
} ast_block_t;

typedef struct ast_fndef_s
{
	char* name;
	da_anon_struct(char*) params;
	ast_block_t* body;
} ast_fndef_t;

typedef struct
{
	da_anon_struct(ast_fndef_t*) fns;
} ast_prog_t;


// because the ast nodes can contain
// dynamic arrays they have to zero
// initialized. always.
#define mknode(type)                   \
	type* node = malloc(sizeof(type)); \
	memset(node, 0, sizeof(type));

ast_prog_t* root;

