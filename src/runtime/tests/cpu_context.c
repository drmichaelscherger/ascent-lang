#include "ascentrte.h"

#include "check.h"
#include <stddef.h>
#include <string.h>

int main(void)
{
    CHECK("embedded ASCentRTE version matches VERSION",
          strcmp(ascentrte_version(), ASCENTRTE_VERSION) == 0);
    CHECK("ascentrte_init(0) == NULL", ascentrte_init(0) == NULL);
    CHECK("ascentrte_init(-1) == NULL", ascentrte_init(-1) == NULL);

    ascentrte_context *ctx = ascentrte_init(4);
    CHECK("ctx != NULL", ctx != NULL);
    CHECK("ascentrte_count_responders(ctx) == 4", ascentrte_count_responders(ctx) == 4);
    CHECK("ascentrte_any_responders(ctx) == 1", ascentrte_any_responders(ctx) == 1);

    ascentrte_activate_all(ctx);
    CHECK("ascentrte_count_responders(ctx) == 4", ascentrte_count_responders(ctx) == 4);

    ascentrte_field *field = ascentrte_alloc_i64(ctx);
    ascentrte_field *other = ascentrte_alloc_i64(ctx);
    CHECK("field != NULL", field != NULL);
    CHECK("other != NULL", other != NULL);
    ascentrte_free_field(ctx, field);

    ascentrte_search_gt_i64(ctx, other, -1);
    CHECK("ascentrte_count_responders(ctx) == 4", ascentrte_count_responders(ctx) == 4);
    ascentrte_broadcast_i64(ctx, other, 10);
    ascentrte_search_gt_i64(ctx, other, 9);
    CHECK("ascentrte_count_responders(ctx) == 4", ascentrte_count_responders(ctx) == 4);

    ascentrte_search_gt_i64(ctx, other, 10);
    CHECK("ascentrte_count_responders(ctx) == 0", ascentrte_count_responders(ctx) == 0);
    CHECK("ascentrte_any_responders(ctx) == 0", ascentrte_any_responders(ctx) == 0);
    ascentrte_broadcast_i64(ctx, other, 0);
    ascentrte_search_gt_i64(ctx, other, -1);
    CHECK("ascentrte_count_responders(ctx) == 0", ascentrte_count_responders(ctx) == 0);

    ascentrte_activate_all(ctx);
    ascentrte_search_gt_i64(ctx, other, 9);
    CHECK("ascentrte_count_responders(ctx) == 4", ascentrte_count_responders(ctx) == 4);

    ascentrte_finalize(ctx);
    return 0;
}
