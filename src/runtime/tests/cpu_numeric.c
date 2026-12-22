#include "ascentrte.h"

#include "check.h"
#include <math.h>
#include <string.h>

int main(int argc, char **argv)
{
    ascentrte_context *ctx = ascentrte_init(4);
    CHECK("ctx != NULL", ctx != NULL);
    ascentrte_field *lhs = ascentrte_alloc_i64(ctx);
    ascentrte_field *rhs = ascentrte_alloc_i64(ctx);
    ascentrte_field *out = ascentrte_alloc_i64(ctx);
    ascentrte_field *real = ascentrte_alloc_f64(ctx);
    ascentrte_field *real_rhs = ascentrte_alloc_f64(ctx);
    ascentrte_field *text = ascentrte_alloc_string(ctx);
    CHECK("lhs && rhs && out && real && real_rhs && text", lhs && rhs && out && real && real_rhs && text);

    if (argc == 2) {
        if (strcmp(argv[1], "divide") == 0) {
            ascentrte_binary_i64(ctx, out, lhs, rhs, ASCENTRTE_DIV);
        } else if (strcmp(argv[1], "remainder") == 0) {
            ascentrte_binary_i64(ctx, out, lhs, rhs, ASCENTRTE_REM);
        } else if (strcmp(argv[1], "real-divide") == 0) {
            ascentrte_broadcast_f64(ctx, real_rhs, -0.0);
            ascentrte_binary_f64(ctx, real, real, real_rhs, ASCENTRTE_DIV);
        } else if (strcmp(argv[1], "empty") == 0) {
            ascentrte_compare_scalar_i64(ctx, lhs, 1, ASCENTRTE_EQ);
            (void)ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_MINIMUM, 0);
        } else if (strcmp(argv[1], "nth") == 0) {
            (void)ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_NTH, 5);
        } else if (strcmp(argv[1], "nth-real") == 0) {
            ascentrte_broadcast_f64(ctx, real, NAN);
            ascentrte_store_index_f64(ctx, real, 0, 1.0);
            (void)ascentrte_reduce_f64(ctx, real, ASCENTRTE_NTH, 2);
        } else if (strcmp(argv[1], "non-ascii") == 0) {
            ascentrte_store_index_string(ctx, text, 0, (ascentrte_string_view){"\xc3\xa9", 2});
            (void)ascentrte_reduce_string(ctx, text, ASCENTRTE_MINIMUM, 0);
        } else if (strcmp(argv[1], "stale") == 0) {
            ascentrte_context *one = ascentrte_init(1);
            CHECK("one != NULL", one != NULL);
            ascentrte_field *field = ascentrte_alloc_i64(one);
            CHECK("field != NULL", field != NULL);
            ascentrte_release_responders(one);
            int64_t replacement = ascentrte_allocate_row(one);
            CHECK("replacement != 0", replacement != 0);
            (void)ascentrte_load_index_i64(one, field, 0);
        }
        ascentrte_finalize(ctx);
        return 2;
    }

    ascentrte_store_index_i64(ctx, lhs, 0, INT64_MIN);
    ascentrte_store_index_i64(ctx, lhs, 1, -4);
    ascentrte_store_index_i64(ctx, lhs, 2, 8);
    ascentrte_store_index_i64(ctx, lhs, 3, 8);
    ascentrte_store_index_i64(ctx, rhs, 0, -1);
    ascentrte_store_index_i64(ctx, rhs, 1, 3);
    ascentrte_broadcast_i64(ctx, out, 91);

    ascentrte_save_responders(ctx);
    ascentrte_compare_scalar_i64(ctx, rhs, 0, ASCENTRTE_NE);
    ascentrte_binary_i64(ctx, out, lhs, rhs, ASCENTRTE_DIV);
    CHECK("ascentrte_load_index_i64(ctx, out, 0) == INT64_MIN", ascentrte_load_index_i64(ctx, out, 0) == INT64_MIN);
    CHECK("ascentrte_load_index_i64(ctx, out, 1) == -1", ascentrte_load_index_i64(ctx, out, 1) == -1);
    CHECK("ascentrte_load_index_i64(ctx, out, 2) == 91", ascentrte_load_index_i64(ctx, out, 2) == 91);
    ascentrte_binary_i64(ctx, out, lhs, rhs, ASCENTRTE_REM);
    CHECK("ascentrte_load_index_i64(ctx, out, 0) == 0", ascentrte_load_index_i64(ctx, out, 0) == 0);
    CHECK("ascentrte_load_index_i64(ctx, out, 1) == -1", ascentrte_load_index_i64(ctx, out, 1) == -1);
    ascentrte_restore_responders(ctx);
    const struct {
        const char *description;
        ascentrte_integer_op op;
        int64_t expected;
    } ops[] = {
        {"Integer addition", ASCENTRTE_ADD, -1}, {"Integer subtraction", ASCENTRTE_SUB, -7}, {"Integer multiplication", ASCENTRTE_MUL, -12},
        {"Bitwise AND", ASCENTRTE_BIT_AND, 0}, {"Bitwise XOR", ASCENTRTE_BIT_XOR, -1}, {"Bitwise OR", ASCENTRTE_BIT_OR, -1},
    };
    for (size_t i = 0; i < sizeof(ops) / sizeof(ops[0]); ++i) {
        ascentrte_binary_i64(ctx, out, lhs, rhs, ops[i].op);
        CHECK(ops[i].description, ascentrte_load_index_i64(ctx, out, 1) == ops[i].expected);
    }
    CHECK("ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_MINIMUM, 0) == INT64_MIN", ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_MINIMUM, 0) == INT64_MIN);
    CHECK("ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_NTH, 2) == -4", ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_NTH, 2) == -4);
    CHECK("ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_MAXIMUM, 0) == 8", ascentrte_reduce_i64(ctx, lhs, ASCENTRTE_MAXIMUM, 0) == 8);
    int64_t max_index = ascentrte_reduce_index_i64(ctx, lhs, ASCENTRTE_MAXIMUM, 0);
    CHECK("ascentrte_load_index_i64(ctx, lhs, max_index) == 8", ascentrte_load_index_i64(ctx, lhs, max_index) == 8);
    int64_t first = ascentrte_get_responder(ctx);
    CHECK("first == ascentrte_get_responder(ctx)", first == ascentrte_get_responder(ctx));
    CHECK("first == ascentrte_take_responder(ctx)", first == ascentrte_take_responder(ctx));
    CHECK("first != ascentrte_get_responder(ctx)", first != ascentrte_get_responder(ctx));
    CHECK("ascentrte_count_responders(ctx) == 3", ascentrte_count_responders(ctx) == 3);
    ascentrte_activate_all(ctx);

    ascentrte_convert_i64_f64(ctx, real, lhs);
    CHECK("ascentrte_load_index_f64(ctx, real, 1) == -4.0", ascentrte_load_index_f64(ctx, real, 1) == -4.0);
    ascentrte_broadcast_f64(ctx, real_rhs, 2.0);
    ascentrte_binary_f64(ctx, real, real, real_rhs, ASCENTRTE_DIV);
    CHECK("ascentrte_load_index_f64(ctx, real, 1) == -2.0", ascentrte_load_index_f64(ctx, real, 1) == -2.0);
    ascentrte_store_index_f64(ctx, real, 0, NAN);
    ascentrte_store_index_f64(ctx, real, 1, 0.0);
    ascentrte_store_index_f64(ctx, real, 2, -0.0);
    ascentrte_store_index_f64(ctx, real, 3, NAN);
    CHECK("signbit(ascentrte_reduce_f64(ctx, real, ASCENTRTE_MINIMUM, 0))", signbit(ascentrte_reduce_f64(ctx, real, ASCENTRTE_MINIMUM, 0)));
    CHECK("!signbit(ascentrte_reduce_f64(ctx, real, ASCENTRTE_MAXIMUM, 0))", !signbit(ascentrte_reduce_f64(ctx, real, ASCENTRTE_MAXIMUM, 0)));
    CHECK("ascentrte_reduce_index_f64(ctx, real, ASCENTRTE_NTH, 1) == 2", ascentrte_reduce_index_f64(ctx, real, ASCENTRTE_NTH, 1) == 2);
    ascentrte_compare_f64(ctx, real, real, ASCENTRTE_NE);
    CHECK("ascentrte_count_responders(ctx) == 2", ascentrte_count_responders(ctx) == 2);
    double nan = ascentrte_reduce_f64(ctx, real, ASCENTRTE_NTH, 2);
    uint64_t bits;
    memcpy(&bits, &nan, sizeof(bits));
    CHECK("bits == UINT64_C(0x7ff8000000000000)", bits == UINT64_C(0x7ff8000000000000));
    ascentrte_activate_all(ctx);
    ascentrte_store_index_string(ctx, text, 0, (ascentrte_string_view){"a\0z", 3});
    ascentrte_store_index_string(ctx, text, 1, (ascentrte_string_view){"ab", 2});
    ascentrte_string_view nth = ascentrte_reduce_string(ctx, text, ASCENTRTE_NTH, 3);
    CHECK("nth.length == 3 && memcmp(nth.data, \"a\\0z\", 3) == 0", nth.length == 3 && memcmp(nth.data, "a\0z", 3) == 0);
    CHECK("ascentrte_reduce_index_string(ctx, text, ASCENTRTE_MAXIMUM, 0) == 1", ascentrte_reduce_index_string(ctx, text, ASCENTRTE_MAXIMUM, 0) == 1);
    ascentrte_broadcast_string(ctx, text, nth);
    ascentrte_string_view copied = ascentrte_load_index_string(ctx, text, 3);
    CHECK("copied.length == 3 && memcmp(copied.data, \"a\\0z\", 3) == 0", copied.length == 3 && memcmp(copied.data, "a\0z", 3) == 0);
    ascentrte_release_responders(ctx);
    int64_t replacement = ascentrte_allocate_row(ctx);
    CHECK("ascentrte_load_index_string(ctx, text, replacement).length == 0", ascentrte_load_index_string(ctx, text, replacement).length == 0);
    ascentrte_finalize(ctx);
    return 0;
}
