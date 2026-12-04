/* ========================================
 * Ring Buffer Unit Tests
 * Educational unit testing exercise using Unity framework
 *
 * Instructions for Students:
 * - Each test follows the AAA pattern (Arrange, Act, Assert)
 * - Fill in the TODO sections in each test
 * - Use Unity assertion macros (see README.md for list)
 * - See README.md for how to build and run the tests
 * ========================================
 * THIS IS TYLER RANDALL AND DALLIN WRIGHT'S CODE 
*/

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "ringbuffer.h"
#include "test_ringbuffer.h"
#include "../../Unity/src/unity.h"


/* ==========================================
 * INITIALIZATION TESTS
 * ========================================== */

/**
 * Test: RINGBUFFER_Init should properly initialize the buffer structure
 *
 * Learning objective: Understand how initialization sets up the buffer state
 */
void test_RINGBUFFER_Init_ShouldSetupBufferCorrectly(void)
{
    /* === ARRANGE === */
    /* Declare a ringbuffer_t variable */
    ringbuffer_t rb;

    /* Declare a uint8_t array to hold 10 elements */
    uint8_t buffer[10];

    const uint16_t CAPACITY = 10;
    const uint16_t ELEM_SIZE = sizeof(uint8_t);

    /* === ACT === */
    /* Call RINGBUFFER_Init with the ringbuffer, array, capacity, and element size */
    RINGBUFFER_Init(&rb, buffer, CAPACITY, ELEM_SIZE);

    /* === ASSERT === */
    /* Verify that the buffer is empty after initialization */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

    /* Verify that GetCount returns 0 */
    TEST_ASSERT_EQUAL_UINT16(0, RINGBUFFER_GetCount(&rb));
}


/* ==========================================
 * PUSH/POP SINGLE ELEMENT - NORMAL CASES
 * ========================================== */

/**
 * Test: RINGBUFFER_Push should successfully add a single element
 *
 * Learning objective: Understand basic push operation and state changes
 */
void test_RINGBUFFER_Push_ShouldAddSingleElement(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t test_value = 42;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));

    /* === ACT === */
    /* TODO: Push the test_value into the ringbuffer and store the result */
    bool result = RINGBUFFER_Push(&rb, &test_value);

    /* === ASSERT === */
    /* TODO: Verify that Push returned true (success) */
    TEST_ASSERT_TRUE(result);
    
    /* TODO: Verify that the buffer is no longer empty */
    TEST_ASSERT_FALSE(RINGBUFFER_IsEmpty(&rb));

    /* TODO: Verify that GetCount returns 1 */
    TEST_ASSERT_EQUAL_UINT16(1, RINGBUFFER_GetCount(&rb));

}


/**
 * Test: RINGBUFFER_Pop should successfully remove a single element
 *
 * Learning objective: Understand basic pop operation and data retrieval
 */
void test_RINGBUFFER_Pop_ShouldRemoveSingleElement(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t push_value = 99;
    uint8_t pop_value = 0;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));
    RINGBUFFER_Push(&rb, &push_value);

    /* === ACT === */
    /* TODO: Pop an element from the ringbuffer into pop_value */
    bool result = RINGBUFFER_Pop(&rb, &pop_value);

    /* === ASSERT === */
    /* TODO: Verify that Pop returned true (success) */
    TEST_ASSERT_TRUE(result);

    /* TODO: Verify that the popped value matches the pushed value */
    /* Hint: Use TEST_ASSERT_EQUAL_UINT8 */
    TEST_ASSERT_EQUAL_UINT8(pop_value, push_value);

    /* TODO: Verify that the buffer is now empty */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

}


/**
 * Test: RINGBUFFER should handle multiple push/pop operations
 *
 * Learning objective: Understand FIFO behavior with multiple elements
 */
void test_RINGBUFFER_Push_Pop_ShouldHandleMultipleElements(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t values[] = {10, 20, 30};
    uint8_t result = 0;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));

    /* Push three values */
    for (int i = 0; i < 3; i++) {
        RINGBUFFER_Push(&rb, &values[i]);
    }

    /* === ACT & ASSERT === */
    /* TODO: Pop the first value and verify it equals 10 */
    RINGBUFFER_Pop(&rb, &result);
    TEST_ASSERT_EQUAL_UINT8(10, result);


    /* TODO: Pop the second value and verify it equals 20 */
    RINGBUFFER_Pop(&rb, &result);
    TEST_ASSERT_EQUAL_UINT8(20, result);


    /* TODO: Pop the third value and verify it equals 30 */
    RINGBUFFER_Pop(&rb, &result);
    TEST_ASSERT_EQUAL_UINT8(30, result);

    /* TODO: Verify buffer is now empty */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));
}


/* ==========================================
 * PUSH/POP SINGLE ELEMENT - EDGE CASES
 * ========================================== */

/**
 * Test: RINGBUFFER_Push should fail when buffer is full
 *
 * Learning objective: Understand overflow protection
 */
void test_RINGBUFFER_Push_ShouldReturnFalseWhenFull(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[3];  /* Small buffer for easy testing */
    uint8_t value = 1;
    uint8_t values[] = {5, 2, 3};

    RINGBUFFER_Init(&rb, buffer, 3, sizeof(uint8_t));

    /* Fill the buffer completely */
    /* TODO: Push 3 elements to fill the buffer */
    for (int i = 0; i < 3; i++) {
        RINGBUFFER_Push(&rb, &values[i]);
    }


    bool full = RINGBUFFER_IsFull(&rb);
    
    /* === ACT === */
    /* TODO: Try to push one more element (should fail) */
    bool success = RINGBUFFER_Push(&rb, &value);
   
    /* === ASSERT === */
    /* TODO: Verify that the push returned false */
    TEST_ASSERT_FALSE(success);

    /* TODO: Verify that IsFull returns true */
    TEST_ASSERT_TRUE(full);

    /* TODO: Verify that GetCount still returns 3 (capacity) */
    TEST_ASSERT_EQUAL_UINT16(3, RINGBUFFER_GetCount(&rb));

}


/**
 * Test: RINGBUFFER_Pop should fail when buffer is empty
 *
 * Learning objective: Understand underflow protection
 */
void test_RINGBUFFER_Pop_ShouldReturnFalseWhenEmpty(void)
{
    /* === ARRANGE === */
    /* TODO: Initialize an empty ringbuffer */
    ringbuffer_t rb;
    uint8_t buffer[3]; 
    uint8_t value = 0;
    RINGBUFFER_Init(&rb, buffer, 3, sizeof(uint8_t));


    /* === ACT === */
    /* TODO: Try to pop from the empty buffer */
    bool successpop = RINGBUFFER_Pop(&rb, &value);


    /* === ASSERT === */
    /* TODO: Verify that pop returned false */
    TEST_ASSERT_FALSE(successpop);

    /* TODO: Verify that IsEmpty returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

}


/**
 * Test: RINGBUFFER_Pop with NULL pointer should discard element
 *
 * Learning objective: Understand the discard functionality
 */
void test_RINGBUFFER_Pop_WithNullPointer_ShouldDiscardElement(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t value = 77;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));
    RINGBUFFER_Push(&rb, &value);

    /* === ACT === */
    /* TODO: Pop with NULL pointer to discard the element */
    bool successpop = RINGBUFFER_Pop(&rb, NULL);

    /* === ASSERT === */
    /* TODO: Verify that pop returned true (success) */
    TEST_ASSERT_TRUE(successpop);

    /* TODO: Verify that the buffer is now empty */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

}


/* ==========================================
 * BLOCK OPERATIONS - NORMAL CASES
 * ========================================== */

/**
 * Test: RINGBUFFER_PushBlock should add multiple elements at once
 *
 * Learning objective: Understand block operations for efficiency
 */
void test_RINGBUFFER_PushBlock_ShouldAddMultipleElements(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[10];
    uint8_t data[] = {11, 22, 33, 44, 55};
    const uint16_t COUNT = 5;
    uint8_t popvalue = 0;

    RINGBUFFER_Init(&rb, buffer, 10, sizeof(uint8_t));

    /* === ACT === */
    /* TODO: Push the block of 5 elements */
    bool successpush = RINGBUFFER_PushBlock(&rb, &data, COUNT);

    /* === ASSERT === */
    /* TODO: Verify that PushBlock returned true */
    TEST_ASSERT_TRUE(successpush);

    /* TODO: Verify that GetCount returns 5 */
    TEST_ASSERT_EQUAL_UINT16(5, RINGBUFFER_GetCount(&rb));

    /* TODO: Pop and verify the first element is 11 */
    RINGBUFFER_Pop(&rb, &popvalue);
    TEST_ASSERT_EQUAL_UINT8(11, popvalue);

}


/**
 * Test: RINGBUFFER_PeekBlock should preview without removing
 *
 * Learning objective: Understand non-destructive read operations
 */
void test_RINGBUFFER_PeekBlock_ShouldPreviewWithoutRemoving(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[10];
    uint8_t input[] = {5, 6, 7, 8};
    uint8_t output[4] = {0};

    RINGBUFFER_Init(&rb, buffer, 10, sizeof(uint8_t));
    RINGBUFFER_PushBlock(&rb, input, 4);

    /* === ACT === */
    /* TODO: Peek at 4 elements */
    bool success = RINGBUFFER_PeekBlock(&rb, &output, 4);

    /* === ASSERT === */
    /* TODO: Verify that PeekBlock returned true */
    TEST_ASSERT_TRUE(success);

    /* TODO: Verify the peeked data matches input */
    /* Hint: Use TEST_ASSERT_EQUAL_UINT8_ARRAY */
    TEST_ASSERT_EQUAL_UINT8_ARRAY(input, output, 4);

    /* TODO: Verify that GetCount is still 4 (data not removed) */
    TEST_ASSERT_EQUAL_UINT16(4, RINGBUFFER_GetCount(&rb));

}


/* ==========================================
 * BLOCK OPERATIONS - EDGE CASES
 * ========================================== */

/**
 * Test: RINGBUFFER_PushBlock should fail when insufficient space
 *
 * Learning objective: Understand all-or-nothing behavior
 */
void test_RINGBUFFER_PushBlock_ShouldReturnFalseWhenInsufficientSpace(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t data1[] = {1, 2, 3};
    uint8_t data2[] = {4, 5, 6, 7};  /* 4 elements - too many for remaining space */

    bool push_succeeded = false;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));
    RINGBUFFER_PushBlock(&rb, data1, 3);  /* Now 3/5 full, 2 spaces left */

    /* === ACT === */
    /* TODO: Try to push 4 elements when only 2 spaces remain */
    push_succeeded = RINGBUFFER_PushBlock(&rb, data2, 4);

    /* === ASSERT === */
    /* TODO: Verify that PushBlock returned false */
    TEST_ASSERT_FALSE(push_succeeded);

    /* TODO: Verify that GetCount is still 3 (no partial push) */
    TEST_ASSERT_EQUAL_UINT16(3, RINGBUFFER_GetCount(&rb));
}


/**
 * Test: RINGBUFFER_PeekBlock should fail when insufficient data
 *
 * Learning objective: Understand peek limitations
 */
void test_RINGBUFFER_PeekBlock_ShouldReturnFalseWhenInsufficientData(void)
{
    /* === ARRANGE === */
    /* TODO: Create a ringbuffer with only 2 elements in it */
    ringbuffer_t rb;
    uint8_t buffer[2];
    
    uint8_t peek_buffer[5];
    bool peek_succeeded = false;

    RINGBUFFER_Init(&rb, buffer, 2, sizeof(uint8_t));

    /* === ACT === */
    /* TODO: Try to peek 5 elements when only 2 are available */
    peek_succeeded = RINGBUFFER_PeekBlock(&rb, peek_buffer, 5);

    /* === ASSERT === */
    /* TODO: Verify that PeekBlock returned false */
    TEST_ASSERT_FALSE(peek_succeeded);
}


/* ==========================================
 * STATUS QUERY TESTS
 * ========================================== */

/**
 * Test: RINGBUFFER_IsEmpty should return true after initialization
 *
 * Learning objective: Understand initial state
 */
void test_RINGBUFFER_IsEmpty_ShouldReturnTrueAfterInit(void)
{
    /* === ARRANGE === */
    /* TODO: Initialize a new ringbuffer */
    ringbuffer_t rb;
    uint8_t buffer[3];

    RINGBUFFER_Init(&rb, buffer, 3, sizeof(uint8_t));

    /* === ACT & ASSERT === */
    /* TODO: Verify IsEmpty returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

    /* TODO: Verify GetCount returns 0 */
    TEST_ASSERT_EQUAL_UINT16(0, RINGBUFFER_GetCount(&rb));
}


/**
 * Test: RINGBUFFER_IsFull should return true when at capacity
 *
 * Learning objective: Understand full state detection
 */
void test_RINGBUFFER_IsFull_ShouldReturnTrueWhenFull(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[4];
    uint8_t value = 1;

    RINGBUFFER_Init(&rb, buffer, 4, sizeof(uint8_t));

    /* Fill buffer to capacity */
    for (int i = 0; i < 4; i++) {
        RINGBUFFER_Push(&rb, &value);
    }

    /* === ACT & ASSERT === */
    /* TODO: Verify IsFull returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsFull(&rb));

    /* TODO: Verify GetCount returns capacity (4) */
    TEST_ASSERT_EQUAL_UINT16(rb.capacity, RINGBUFFER_GetCount(&rb));

    /* TODO: Verify IsEmpty returns false */
    TEST_ASSERT_FALSE(RINGBUFFER_IsEmpty(&rb));
}


/**
 * Test: RINGBUFFER_GetCount should return accurate count
 *
 * Learning objective: Understand count tracking through operations
 */
void test_RINGBUFFER_GetCount_ShouldReturnCorrectCount(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[10];
    uint8_t value = 1;

    uint8_t *data;

    RINGBUFFER_Init(&rb, buffer, 10, sizeof(uint8_t));

    /* === ACT & ASSERT === */
    /* TODO: Verify count is 0 initially */
    TEST_ASSERT_EQUAL_UINT16(0, RINGBUFFER_GetCount(&rb));

    /* Push 3 elements */
    /* TODO: Push 3 elements and verify count is 3 */
    for (uint8_t i = 0; i < 3; i++) {
        RINGBUFFER_Push(&rb, &value);
    }
    TEST_ASSERT_EQUAL_UINT16(3, RINGBUFFER_GetCount(&rb));

    /* Pop 1 element */
    /* TODO: Pop 1 element and verify count is 2 */
    RINGBUFFER_Pop(&rb, data);
    TEST_ASSERT_EQUAL_UINT16(2, RINGBUFFER_GetCount(&rb));


    /* Push 2 more */
    /* TODO: Push 2 more and verify count is 4 */
    for (uint8_t i = 0; i < 2; i++) {
            RINGBUFFER_Push(&rb, &value);
    }
    TEST_ASSERT_EQUAL_UINT16(4, RINGBUFFER_GetCount(&rb));
}


/* ==========================================
 * WRAPAROUND TESTS
 * ========================================== */

/**
 * Test: RINGBUFFER should handle head wraparound correctly
 *
 * Learning objective: Understand circular buffer behavior
 */
void test_RINGBUFFER_Wraparound_ShouldHandleHeadWrap(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[4];  /* Small buffer to force wraparound */
    uint8_t value;
    uint8_t result;

    RINGBUFFER_Init(&rb, buffer, 4, sizeof(uint8_t));

    /* Fill buffer */
    for (uint8_t i = 0; i < 4; i++) {
        value = i + 1;  /* Values: 1, 2, 3, 4 */
        RINGBUFFER_Push(&rb, &value);
    }

    /* Remove 2 elements to make space */
    RINGBUFFER_Pop(&rb, &result);  /* Remove 1 */
    RINGBUFFER_Pop(&rb, &result);  /* Remove 2 */
    /* Buffer now contains: [_, _, 3, 4] with tail at index 2 */

    /* === ACT === */
    /* TODO: Push two new values (5 and 6) - this will wrap head around */
    for (uint8_t i = 0; i < 2; i++) {
        value = i + 5;  /* Values: 5, 6 */
        RINGBUFFER_Push(&rb, &value);
    }

    /* === ASSERT === */
    /* TODO: Verify buffer has 4 elements */
    TEST_ASSERT_EQUAL_UINT16(4, RINGBUFFER_GetCount(&rb));

    /* TODO: Pop all 4 elements and verify they are 3, 4, 5, 6 (FIFO order) */
    for (uint8_t i = 3; i <= 6; i++) {
        RINGBUFFER_Pop(&rb, &result);
        TEST_ASSERT_EQUAL_UINT8(i, result);
    }
}


/**
 * Test: RINGBUFFER should handle multiple fill/empty cycles
 *
 * Learning objective: Understand buffer reusability
 */
void test_RINGBUFFER_FillEmptyFill_ShouldHandleMultipleCycles(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[3];
    uint8_t value, result;

    uint8_t test_values_1[3] = {10, 20, 30};
    uint8_t test_values_2[3] = {40, 50, 60};

    RINGBUFFER_Init(&rb, buffer, 3, sizeof(uint8_t));

    /* === ACT & ASSERT - Cycle 1 === */
    /* Fill buffer with values 10, 20, 30 */
    for (uint8_t i = 0; i < 3; i++) {
        TEST_ASSERT_TRUE(RINGBUFFER_Push(&rb, &test_values_1[i]));
    }


    /* Verify IsFull returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsFull(&rb));

    /* Empty the buffer completely */
    RINGBUFFER_Flush(&rb);

    /* TODO: Verify IsEmpty returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

    /* === ACT & ASSERT - Cycle 2 === */
    /* TODO: Fill buffer again with values 40, 50, 60 */
    for (uint8_t i = 0; i < 3; i++) {
            TEST_ASSERT_TRUE(RINGBUFFER_Push(&rb, &test_values_2[i]));
    }

    /* TODO: Pop first value and verify it's 40 */
    uint8_t data;
    RINGBUFFER_Pop(&rb, &data);
    TEST_ASSERT_EQUAL_UINT16(test_values_2[0], data);

    /* Remove this line once you've completed the test above */
    // TEST_FAIL_MESSAGE("Test not implemented - remove this line after completing TODOs");
}


/* ==========================================
 * FLUSH TEST
 * ========================================== */

/**
 * Test: RINGBUFFER_Flush should reset buffer to empty state
 *
 * Learning objective: Understand buffer reset functionality
 */
void test_RINGBUFFER_Flush_ShouldResetBuffer(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t values[] = {1, 2, 3};

    uint8_t empty_array[5] = {0};
    uint8_t peek_result[5] = {0};

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));
    RINGBUFFER_PushBlock(&rb, values, 3);

    /* Verify buffer has data before flush */
    TEST_ASSERT_EQUAL_UINT16(3, RINGBUFFER_GetCount(&rb));

    /* === ACT === */
    /* Flush the buffer */
    RINGBUFFER_Flush(&rb);

    /* === ASSERT === */
    /* Verify buffer is empty */
    RINGBUFFER_PeekBlock(&rb, peek_result, 5);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(empty_array, peek_result, 5);

    /* Verify GetCount returns 0 */
    TEST_ASSERT_EQUAL_UINT16(0, RINGBUFFER_GetCount(&rb));

    /* Verify IsEmpty returns true */
    TEST_ASSERT_TRUE(RINGBUFFER_IsEmpty(&rb));

    /* Remove this line once you've completed the test above */
    // TEST_FAIL_MESSAGE("Test not implemented - remove this line after completing TODOs");
}
