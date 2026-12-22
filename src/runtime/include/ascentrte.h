#ifndef ASCENTRTE_H
#define ASCENTRTE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the RTE version embedded in the linked library as a static string. */
const char *ascentrte_version(void);

/* Backend-owned execution state and parallel field storage. */
typedef struct ascentrte_context ascentrte_context;
typedef struct ascentrte_field ascentrte_field;

/* Create one execution context with all logical PEs responding.
 * Return NULL if num_pes is nonpositive or allocation fails.
 */
ascentrte_context *ascentrte_init(int64_t num_pes);

/* Create an empty association with capacity for num_pes rows. */
ascentrte_context *ascentrte_init_empty(int64_t num_pes);

/* Zero-initialize a row and return its association index without changing responders.
 * Capacity exhaustion prints a diagnostic and exits.
 */
int64_t ascentrte_allocate_row(ascentrte_context *ctx);
uint64_t ascentrte_new_association(ascentrte_context *ctx);
void ascentrte_drop_association(ascentrte_context *ctx, uint64_t association);
void ascentrte_remove_responder(ascentrte_context *ctx, int64_t row);
int64_t ascentrte_allocate_association_row(ascentrte_context *ctx, uint64_t association);

/* Release the context, its saved responder sets, and any remaining fields. */
void ascentrte_finalize(ascentrte_context *ctx);

/* Allocate one zero-initialized int64_t value per logical PE.
 * Return NULL on failure.
 * Pass fields only to operations on the context that created them.
 */
ascentrte_field *ascentrte_alloc_i64(ascentrte_context *ctx);
void ascentrte_free_field(ascentrte_context *ctx, ascentrte_field *field);

/* Replace the current responder set with all occupied rows. */
void ascentrte_activate_all(ascentrte_context *ctx);

/* Copy row occupancy as logical values into dst without changing responders. */
void ascentrte_read_occupancy(const ascentrte_context *ctx, ascentrte_field *dst);
void ascentrte_read_association_occupancy(const ascentrte_context *ctx, ascentrte_field *dst, uint64_t association);
void ascentrte_mask_association(ascentrte_context *ctx, uint64_t association);

/* Save and restore responder sets in last-in, first-out order.
 * Restore leaves field values intact. A save allocation failure or
 * restore without a matching save prints a diagnostic and exits.
 */
void ascentrte_save_responders(ascentrte_context *ctx);
void ascentrte_restore_responders(ascentrte_context *ctx);
/* Push the saved incoming set minus the current responder set. */
void ascentrte_save_nonresponders(ascentrte_context *ctx);
/* Mask operations consume or replace the top saved set.
 * The current mask must be a subset of the saved mask for complement
 * and for preparing the right operand of a logical OR.
 */
void ascentrte_complement_responders(ascentrte_context *ctx);
void ascentrte_prepare_or_rhs(ascentrte_context *ctx);
void ascentrte_union_responders(ascentrte_context *ctx);
void ascentrte_swap_responders(ascentrte_context *ctx);
void ascentrte_xor_responders(ascentrte_context *ctx);
int64_t ascentrte_count_responders(const ascentrte_context *ctx);
int32_t ascentrte_any_responders(const ascentrte_context *ctx); /* 0 or 1 */

/* Write only to current responders. An empty set leaves dst intact.
 * Addition wraps modulo 2^64. The destination may also be an input.
 */
void ascentrte_broadcast_i64(ascentrte_context *ctx, ascentrte_field *dst, int64_t value);
/* Initialize one row by its zero-based PE index, independent of the mask.
 * The caller must supply a valid index.
 */
void ascentrte_store_i64(ascentrte_context *ctx, ascentrte_field *dst, int64_t pe, int64_t value);
/* Store through an association index. A stale or invalid index is fatal. */
void ascentrte_store_index_i64(ascentrte_context *ctx, ascentrte_field *dst, int64_t index, int64_t value);
/* Return the address of a CPU field element for a scalar var parameter.
 * The kind uses ASCENTRTE_IO_* below. A stale or invalid index is fatal.
 */
void *ascentrte_cpu_element_address(const ascentrte_context *ctx, ascentrte_field *field,
                              int64_t index, int32_t kind);
void ascentrte_add_i64(ascentrte_context *ctx, ascentrte_field *dst,
                 const ascentrte_field *lhs, const ascentrte_field *rhs);

/* Retain only current responders whose signed field value exceeds threshold. */
void ascentrte_search_gt_i64(ascentrte_context *ctx, const ascentrte_field *field,
                       int64_t threshold);
/* Retain current responders whose signed lhs value exceeds their rhs value. */
void ascentrte_search_fields_gt_i64(ascentrte_context *ctx, const ascentrte_field *lhs,
                              const ascentrte_field *rhs);
/* Release current responders whose signed field value exceeds threshold. */
void ascentrte_release_gt_i64(ascentrte_context *ctx, const ascentrte_field *field, int64_t threshold);

/* Release every current responder. Saved masks also forget released rows. */
void ascentrte_release_responders(ascentrte_context *ctx);

/* Return an association index or -1 for an empty set. Taking a responder
 * removes it from the current set without releasing its row.
 */
int64_t ascentrte_get_responder(const ascentrte_context *ctx);
int64_t ascentrte_take_responder(ascentrte_context *ctx);
/* Take a current responder whose logical field is true, or return -1. */
int64_t ascentrte_take_logical_responder(ascentrte_context *ctx, const ascentrte_field *field);
int64_t ascentrte_load_index_i64(const ascentrte_context *ctx, const ascentrte_field *field, int64_t index);

typedef enum {
    ASCENTRTE_EQ, ASCENTRTE_NE, ASCENTRTE_LT, ASCENTRTE_LE, ASCENTRTE_GT, ASCENTRTE_GE
} ascentrte_relation;

typedef enum {
    ASCENTRTE_ADD, ASCENTRTE_SUB, ASCENTRTE_MUL, ASCENTRTE_DIV, ASCENTRTE_REM, ASCENTRTE_BIT_AND, ASCENTRTE_BIT_XOR, ASCENTRTE_BIT_OR
} ascentrte_integer_op;

/* Scalar signed division and remainder with ASCent overflow and zero handling. */
int64_t ascentrte_scalar_div_i64(int64_t lhs, int64_t rhs);
int64_t ascentrte_scalar_rem_i64(int64_t lhs, int64_t rhs);
double ascentrte_scalar_div_f64(double lhs, double rhs);
int64_t ascentrte_checked_subscript(int64_t index, int64_t length);
int64_t ascentrte_real_to_i64(double value);
const void *ascentrte_scalar_chr(int64_t code);
int64_t ascentrte_scalar_ord(const void *string);

enum { ASCENTRTE_IO_INT, ASCENTRTE_IO_REAL, ASCENTRTE_IO_LOGICAL, ASCENTRTE_IO_STRING };
typedef struct {
    int32_t kind;
    void *address;
} ascentrte_io_item;

int ascentrte_stream_open(int64_t *handle, const void *path, const void *mode);
int ascentrte_stream_close(int64_t handle);
int ascentrte_stream_inquiry(int line);
int ascentrte_stream_write(int64_t handle, int line, size_t count, const ascentrte_io_item *items);
int ascentrte_stream_read(int64_t handle, int line, size_t count, const ascentrte_io_item *items);
int ascentrte_collective_read(ascentrte_context *ctx, int64_t handle, size_t count, const ascentrte_io_item *items);
int ascentrte_collective_write(const ascentrte_context *ctx, int64_t handle, size_t count, const ascentrte_io_item *items);
int ascentrte_collective_read_association(ascentrte_context *ctx, int64_t handle, size_t count,
                                    const ascentrte_io_item *items, uint64_t association);
int ascentrte_collective_write_association(const ascentrte_context *ctx, int64_t handle, size_t count,
                                     const ascentrte_io_item *items, uint64_t association);

/* All field operations below affect only current responders. */
void ascentrte_compare_i64(ascentrte_context *ctx, const ascentrte_field *lhs, const ascentrte_field *rhs,
                     ascentrte_relation relation);
void ascentrte_compare_scalar_i64(ascentrte_context *ctx, const ascentrte_field *lhs, int64_t rhs,
                            ascentrte_relation relation);
void ascentrte_assign_i64(ascentrte_context *ctx, ascentrte_field *dst, const ascentrte_field *src);
void ascentrte_binary_i64(ascentrte_context *ctx, ascentrte_field *dst, const ascentrte_field *lhs,
                    const ascentrte_field *rhs, ascentrte_integer_op op);

typedef enum {
    ASCENTRTE_MINIMUM, ASCENTRTE_MAXIMUM, ASCENTRTE_NTH
} ascentrte_reduction;

/* Nth positions are one-based. Empty sets and invalid positions are fatal. */
int64_t ascentrte_reduce_i64(const ascentrte_context *ctx, const ascentrte_field *field,
                       ascentrte_reduction reduction, int64_t position);
int64_t ascentrte_reduce_index_i64(const ascentrte_context *ctx, const ascentrte_field *field,
                             ascentrte_reduction reduction, int64_t position);

/* Real fields use the same opaque slots and lifecycle as integer fields. */
ascentrte_field *ascentrte_alloc_f64(ascentrte_context *ctx);
void ascentrte_store_index_f64(ascentrte_context *ctx, ascentrte_field *field, int64_t index, double value);
double ascentrte_load_index_f64(const ascentrte_context *ctx, const ascentrte_field *field, int64_t index);
void ascentrte_broadcast_f64(ascentrte_context *ctx, ascentrte_field *dst, double value);
void ascentrte_convert_i64_f64(ascentrte_context *ctx, ascentrte_field *dst, const ascentrte_field *src);
void ascentrte_binary_f64(ascentrte_context *ctx, ascentrte_field *dst, const ascentrte_field *lhs,
                    const ascentrte_field *rhs, ascentrte_integer_op op);
void ascentrte_compare_f64(ascentrte_context *ctx, const ascentrte_field *lhs, const ascentrte_field *rhs,
                     ascentrte_relation relation);
double ascentrte_reduce_f64(const ascentrte_context *ctx, const ascentrte_field *field,
                      ascentrte_reduction reduction, int64_t position);
int64_t ascentrte_reduce_index_f64(const ascentrte_context *ctx, const ascentrte_field *field,
                             ascentrte_reduction reduction, int64_t position);

/* String input views are copied. Returned views borrow field storage. */
typedef struct {
    const char *data;
    size_t length;
} ascentrte_string_view;

ascentrte_field *ascentrte_alloc_string(ascentrte_context *ctx);
void ascentrte_store_index_string(ascentrte_context *ctx, ascentrte_field *field, int64_t index,
                             ascentrte_string_view value);
ascentrte_string_view ascentrte_load_index_string(const ascentrte_context *ctx, const ascentrte_field *field,
                                       int64_t index);
void ascentrte_assign_string(ascentrte_context *ctx, ascentrte_field *dst, const ascentrte_field *src);
void ascentrte_broadcast_string(ascentrte_context *ctx, ascentrte_field *dst, ascentrte_string_view value);
void ascentrte_compare_string(ascentrte_context *ctx, const ascentrte_field *lhs, const ascentrte_field *rhs,
                        ascentrte_relation relation);
ascentrte_string_view ascentrte_reduce_string(const ascentrte_context *ctx, const ascentrte_field *field,
                                   ascentrte_reduction reduction, int64_t position);
int64_t ascentrte_reduce_index_string(const ascentrte_context *ctx, const ascentrte_field *field,
                                ascentrte_reduction reduction, int64_t position);

#ifdef __cplusplus
}
#endif

#endif
