
enum leaf_kind
{
	NUMBER,
	CALL,
	META,
	STRING,
	ARRAY,
	CHAR,
	SUBEXPR,
};


typedef struct
{
	void* value;
	enum leaf_kind kind;
} ast_leaf_t;


enum expr_kind
{
	EK_NONE,
    EK_ADD,
    EK_SUB,
    EK_DOT,
    EK_DOUBLE_DOT,
    EK_EQUAL,
    EK_NOT_EQUAL,
    EK_LESSER,
    EK_GREATER,
    EK_MUL,
    EK_DIV,
    EK_AND,
    EK_OR,
    EK_XOR,
    EK_SHIFT_RIGHT,
    EK_SHIFT_LEFT,
    EK_MODULO,

    EK_FADD,
    EK_FSUB,
    EK_FMUL,
    EK_FDIV,
    EK_FMOD,
    EK_FLESSER,
    EK_FGREATER,
};
typedef struct ast_expr_s
{
	enum expr_kind kind;
	       ast_leaf_t* left;
	struct ast_expr_s* right;
} ast_expr_t;


typedef struct
{
	size_t words;
	ast_expr_t expr;
} ast_static_t;

typedef struct
{
	char* target;
	ast_expr_t* cond;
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
	STK_PUT,
	STK_RETURN,
	STK_LAB,
	STK_JUMP,
	STK_STATIC,
	STK_INPLACE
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

typedef struct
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
#define mknode(type, name)             \
	type* name = malloc(sizeof(type)); \
	memset(name, 0, sizeof(type));




