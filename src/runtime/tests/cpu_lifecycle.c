#include "ascentrte.h"
#include "check.h"

int main(void)
{
    ascentrte_context *ctx = ascentrte_init_empty(1024);
    CHECK("Create an empty 1,024-row association", ctx != NULL);
    CHECK("An empty association has no responders", ascentrte_count_responders(ctx) == 0);
    ascentrte_field *id = ascentrte_alloc_i64(ctx);
    ascentrte_field *value = ascentrte_alloc_f64(ctx);
    CHECK("Allocate integer and real fields", id != NULL && value != NULL);

    int64_t first = ascentrte_allocate_row(ctx);
    CHECK("New integer and real cells start at zero",
          ascentrte_load_index_i64(ctx, id, first) == 0 && ascentrte_load_index_f64(ctx, value, first) == 0.0);
    ascentrte_store_index_i64(ctx, id, first, 42);
    ascentrte_store_index_f64(ctx, value, first, 3.5);
    for (int64_t i = 1; i < 1024; ++i) {
        ascentrte_allocate_row(ctx);
    }
    CHECK("Allocating rows leaves the responder set unchanged", ascentrte_count_responders(ctx) == 0);
    ascentrte_activate_all(ctx);
    CHECK("Activate all 1,024 occupied rows", ascentrte_count_responders(ctx) == 1024);

    ascentrte_save_responders(ctx);
    ascentrte_search_gt_i64(ctx, id, 0);
    CHECK("Find the one row with a positive ID", ascentrte_count_responders(ctx) == 1);
    ascentrte_release_responders(ctx);
    ascentrte_restore_responders(ctx);
    CHECK("Restoring responders does not revive the released row", ascentrte_count_responders(ctx) == 1023);

    int64_t replacement = ascentrte_allocate_row(ctx);
    CHECK("A replacement row receives a different index", replacement != first);
    CHECK("Reused storage is cleared in both fields",
          ascentrte_load_index_i64(ctx, id, replacement) == 0 &&
          ascentrte_load_index_f64(ctx, value, replacement) == 0.0);
    ascentrte_activate_all(ctx);
    CHECK("The replacement restores full occupancy", ascentrte_count_responders(ctx) == 1024);
    ascentrte_finalize(ctx);
    return 0;
}
