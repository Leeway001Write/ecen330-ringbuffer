/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/

#ifndef RINGBUFFER_H
#define RINGBUFFER_H

/**
 * @brief Generic circular buffer for fixed-size elements.
 *
 * The user must allocate a buffer of at least (capacity * elem_size) bytes.
 *
 * @var buffer Pointer to user-allocated array (must be at least capacity * elem_size bytes)
 * @var elem_size Size of each element, in bytes
 * @var capacity Number of elements in buffer (not bytes)
 * @var head Index for next write
 * @var tail Index for next read
 * @var empty 1 if buffer is empty, 0 otherwise
 */
typedef struct {
    void   *buffer;      /**< Pointer to user-allocated array (capacity * elem_size bytes) */
    uint16_t  elem_size; /**< Size of each element, in bytes */
    uint16_t  capacity;  /**< Number of elements in buffer */
    uint16_t  head;      /**< Index for next write */
    uint16_t  tail;      /**< Index for next read */
    bool empty;          /**< 1 if buffer is empty, 0 otherwise */
} ringbuffer_t;

/**
 * @brief Initialize ring buffer with given array and parameters.
 *
 * @param rb Pointer to ringbuffer_t struct to initialize
 * @param buffer Pointer to user-allocated array (must be at least capacity * elem_size bytes)
 * @param capacity Number of elements in the buffer
 * @param elem_size Size of each element in bytes
 */
void RINGBUFFER_Init(ringbuffer_t *rb, void *buffer, uint16_t capacity, uint16_t elem_size);

/**
 * @brief Push one element to the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to element to enqueue
 * @return true on success, false if full
 */
bool RINGBUFFER_Push(ringbuffer_t *rb, const void *data);

/**
 * @brief Push block of elements to the buffer (all-or-none).
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to source block (must be at least count * elem_size bytes)
 * @param count Number of elements to push
 * @return true on success, false if insufficient space
 */
bool RINGBUFFER_PushBlock(ringbuffer_t *rb, const void *data, uint16_t count);

/**
 * @brief Get current number of elements in the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @return Number of elements currently stored in the buffer
 */
uint16_t RINGBUFFER_GetCount(ringbuffer_t *rb);

/**
 * @brief Pop one element from the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to memory for result
 * @return true on success, false if empty
 */
bool RINGBUFFER_Pop(ringbuffer_t *rb, void *data);

/**
 * @brief Check if buffer is empty.
 *
 * @param rb Pointer to ringbuffer_t
 * @return true if empty, false otherwise
 */
bool RINGBUFFER_IsEmpty(ringbuffer_t *rb);

/**
 * @brief Check if buffer is full.
 *
 * @param rb Pointer to ringbuffer_t
 * @return true if full, false otherwise
 */
bool RINGBUFFER_IsFull(ringbuffer_t *rb);

/**
 * @brief Reset buffer to empty state.
 *
 * @param rb Pointer to ringbuffer_t
 */
void RINGBUFFER_Flush(ringbuffer_t *rb);

/**
 * @brief Peek a block of elements from the buffer without removal.
 *
 * @param rb Pointer to ringbuffer_t
 * @param out Pointer to output memory for block (must be at least count * elem_size bytes)
 * @param count Number of elements to preview
 * @return true if all previewed, false if not enough data
 */
bool RINGBUFFER_PeekBlock(ringbuffer_t *rb, void *out, uint16_t count);

#endif // RINGBUFFER_H


/* [] END OF FILE */
