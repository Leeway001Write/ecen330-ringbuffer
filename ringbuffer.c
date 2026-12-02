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


#include <stdint.h>
#include <stdbool.h>

#ifdef TEST /* this is a flag only set in the unit test make file */
#include <assert.h>
#include <string.h>
#define CYASSERT(x) assert(x)
#else
#include <CyLib.h>
#endif

#include "ringbuffer.h"

/**
 * @brief Initialize the ring buffer.
 *
 * The user must allocate a buffer of at least (capacity * elem_size) bytes.
 *
 * @param rb Pointer to ringbuffer_t struct to initialize
 * @param buffer Pointer to user-allocated array (must be at least capacity * elem_size bytes)
 * @param capacity Number of elements in the buffer
 * @param elem_size Size of each element in bytes
 */
void RINGBUFFER_Init(ringbuffer_t *rb, void *buffer, uint16_t capacity, uint16_t elem_size) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != buffer);
    CYASSERT(capacity > 0U);
    CYASSERT(elem_size > 0U);

    /* buffer must point to a memory region of at least (capacity * elem_size) bytes */
    /* capacity is the number of elements, not bytes */
    rb->buffer = buffer;
    rb->capacity = capacity;
    rb->elem_size = elem_size;
    rb->head = 0U;
    rb->tail = 0U;
    rb->empty = true;
}

/**
 * @brief Helper: advance index with wraparound.
 *
 * @param idx Current index
 * @param cap Capacity (number of elements)
 * @return Next index, wrapped around if needed
 */
static uint16_t advance_index(uint16_t idx, uint16_t cap) {
    // Increment and wrap around using modulo
    return (uint16_t)((idx + 1U) % (cap + 1U));
}

/**
 * @brief Push a single element to the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to element to enqueue
 * @return true on success, false if full
 */
bool RINGBUFFER_Push(ringbuffer_t *rb, const void *data) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);
    CYASSERT(NULL != data);

    bool result = false;

    if (!RINGBUFFER_IsFull(rb))
    {
        memcpy((uint8_t *)rb->buffer + (rb->head * rb->elem_size), data, rb->elem_size);
        rb->head = advance_index(rb->head, rb->capacity);
        rb->empty = false;
        result = true;
    }

    return result;
}

/**
 * @brief Push block of elements to the buffer (all-or-none).
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to source block (must be at least count * elem_size bytes)
 * @param count Number of elements to push
 * @return true on success, false if insufficient space
 */
bool RINGBUFFER_PushBlock(ringbuffer_t *rb, const void *data, uint16_t count) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);
    CYASSERT(NULL != data);

    bool result = false;

    if ((rb->capacity - RINGBUFFER_GetCount(rb)) >= count)
    {
        for (size_t i = 0U; i < count; ++i)
        {
            memcpy((uint8_t *)rb->buffer + (rb->head * rb->elem_size),
                   (uint8_t *)data + (i * rb->elem_size),
                   rb->elem_size);
            rb->head = advance_index(rb->head, rb->capacity);
        }
        rb->empty = false;
        result = true;
    }

    return result;
}

/**
 * @brief Get current number of elements in the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @return Number of elements currently stored in the buffer
 */
uint16_t RINGBUFFER_GetCount(ringbuffer_t *rb) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);

    uint16_t count = 0U;

    if (rb->empty)
    {
        count = 0U;
    }
    else if (rb->head == rb->tail)
    {
        count = rb->capacity;
    }
    else if (rb->head > rb->tail)
    {
        count = (uint16_t)(rb->head - rb->tail);
    }
    else
    {
        count = (uint16_t)(rb->capacity - (rb->tail - rb->head));
    }

    return count;
}

/**
 * @brief Pop a single element from the buffer.
 *
 * @param rb Pointer to ringbuffer_t
 * @param data Pointer to memory for result. If this is NULL, the element is discarded.
 * @return true on success, false if empty
 */
bool RINGBUFFER_Pop(ringbuffer_t *rb, void *data) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);

    bool result = false;

    if (!RINGBUFFER_IsEmpty(rb))
    {
        if (data != NULL)
        {
            memcpy(data, (uint8_t *)rb->buffer + (rb->tail * rb->elem_size), rb->elem_size);
        }
        rb->tail = advance_index(rb->tail, rb->capacity);
        if (rb->tail == rb->head)
        {
            rb->empty = true;
        }
        result = true;
    }

    return result;
}

/**
 * @brief Check if buffer is empty.
 *
 * @param rb Pointer to ringbuffer_t
 * @return true if empty, false otherwise
 */
bool RINGBUFFER_IsEmpty(ringbuffer_t *rb) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);

    bool result = (rb->empty != 0);

    return result;
}

/**
 * @brief Check if buffer is full.
 *
 * @param rb Pointer to ringbuffer_t
 * @return true if full, false otherwise
 */
bool RINGBUFFER_IsFull(ringbuffer_t *rb) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);

    bool result = ((!rb->empty) && (rb->head == rb->tail));

    return result;
}

/**
 * @brief Reset the buffer to empty state.
 *
 * @param rb Pointer to ringbuffer_t
 */
void RINGBUFFER_Flush(ringbuffer_t *rb) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);

    rb->head = 0U;
    rb->tail = 0U;
    rb->empty = true;
}

/**
 * @brief Peek (preview) a block of elements from the buffer without removal.
 *
 * @param rb Pointer to ringbuffer_t
 * @param out Pointer to output memory for block (must be at least count * elem_size bytes)
 * @param count Number of elements to preview
 * @return true if all previewed, false if not enough data
 */
bool RINGBUFFER_PeekBlock(ringbuffer_t *rb, void *out, uint16_t count) {
    CYASSERT(NULL != rb);
    CYASSERT(NULL != rb->buffer);
    CYASSERT(NULL != out);

    bool result = false;
    uint16_t bufferCount = RINGBUFFER_GetCount(rb);

    if (bufferCount >= count)
    {
        uint16_t idx = rb->tail;
        for (uint16_t i = 0U; i < count; ++i)
        {
            memcpy((uint8_t *)out + (i * rb->elem_size),
                   (uint8_t *)rb->buffer + (idx * rb->elem_size),
                   rb->elem_size);
            idx = advance_index(idx, rb->capacity);
        }
        result = true;
    }

    return result;
}



/* [] END OF FILE */
