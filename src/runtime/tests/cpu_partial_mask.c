#include "ascentrte.h"
#include "check.h"

#include <inttypes.h>

static void check_values(ascentrte_context *ctx, ascentrte_field *field, const int64_t expected[4])
{
    for (int64_t row = 0; row < 4; ++row) {
        char label[80];
        snprintf(label, sizeof(label), "Row %" PRId64 " contains %" PRId64, row, expected[row]);
        CHECK(label, ascentrte_load_index_i64(ctx, field, row) == expected[row]);
    }
}

int main(void)
{
    ascentrte_context *ctx = ascentrte_init(4);
    CHECK("Create a context with four rows", ctx != NULL);
    ascentrte_field *field = ascentrte_alloc_i64(ctx);
    CHECK("Allocate an integer field", field != NULL);

    const int64_t initial[] = {5, 20, 10, 30};
    for (int64_t row = 0; row < 4; ++row) {
        ascentrte_store_i64(ctx, field, row, initial[row]);
    }
    ascentrte_save_responders(ctx);
    ascentrte_search_gt_i64(ctx, field, 10);
    CHECK("Select only the two rows greater than 10", ascentrte_count_responders(ctx) == 2);

    puts("  Masked broadcast");
    ascentrte_broadcast_i64(ctx, field, 42);
    const int64_t expected[] = {5, 42, 10, 42};
    check_values(ctx, field, expected);

    ascentrte_field *increment = ascentrte_alloc_i64(ctx);
    CHECK("Allocate an increment field", increment != NULL);
    ascentrte_broadcast_i64(ctx, increment, INT64_MAX);

    ascentrte_save_responders(ctx);
    ascentrte_search_gt_i64(ctx, field, 42);
    CHECK("Narrow a nested mask to zero responders", ascentrte_count_responders(ctx) == 0);
    puts("  Addition under an empty mask");
    ascentrte_add_i64(ctx, field, field, increment);
    check_values(ctx, field, expected);
    ascentrte_restore_responders(ctx);
    CHECK("Restore the two outer responders", ascentrte_count_responders(ctx) == 2);

    puts("  Masked addition with integer wraparound");
    ascentrte_add_i64(ctx, field, field, increment);
    ascentrte_restore_responders(ctx);
    CHECK("Restore all four original responders", ascentrte_count_responders(ctx) == 4);
    const int64_t expected_sum[] = {5, INT64_MIN + 41, 10, INT64_MIN + 41};
    check_values(ctx, field, expected_sum);

    ascentrte_save_responders(ctx);
    ascentrte_finalize(ctx);
    return 0;
}
