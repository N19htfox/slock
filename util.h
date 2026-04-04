#undef explicit_bzero
void explicit_bzero(void *, size_t);
#define MAX(A, B)               ((A) > (B) ? (A) : (B))
#define MIN(A, B)               ((A) < (B) ? (A) : (B))
#define LENGTH(X)               (sizeof (X) / sizeof (X)[0])
