void test_create_empty(void);
void test_push_peek(void);
void test_lifo(void);
void test_realloc(void);
void test_interleaved(void);
void test_destroy(void);
void test_destroy_empty(void);

int main(void) {
    test_create_empty();
    test_push_peek();
    test_lifo();
    test_realloc();
    test_interleaved();
    test_destroy();
    test_destroy_empty();
    return 0;
}