/* ========================================
 * Ring Buffer Unit Tests - Main Test Runner
 *
 * This file runs all the ringbuffer unit tests using
 * the Unity testing framework.
 *
 * Students: You don't need to modify this file.
 * Just run: make test
 * ========================================
*/

#include "unity.h"
#include "test_ringbuffer.h"

/* Unity setUp and tearDown functions */
/* These run before and after each test */

void setUp(void)
{
    /* This function runs before each test */
    /* Add any setup code here if needed */
}

void tearDown(void)
{
    /* This function runs after each test */
    /* Add any cleanup code here if needed */
}

/* Main test runner */
int main(void)
{
    UNITY_BEGIN();

    /* Initialization Tests */
    RUN_TEST(test_RINGBUFFER_Init_ShouldSetupBufferCorrectly);

    /* Push/Pop Single Element - Normal Cases */
    RUN_TEST(test_RINGBUFFER_Push_ShouldAddSingleElement);
    RUN_TEST(test_RINGBUFFER_Pop_ShouldRemoveSingleElement);
    RUN_TEST(test_RINGBUFFER_Push_Pop_ShouldHandleMultipleElements);

    /* Push/Pop Single Element - Edge Cases */
    RUN_TEST(test_RINGBUFFER_Push_ShouldReturnFalseWhenFull);
    RUN_TEST(test_RINGBUFFER_Pop_ShouldReturnFalseWhenEmpty);
    RUN_TEST(test_RINGBUFFER_Pop_WithNullPointer_ShouldDiscardElement);

    /* Block Operations - Normal Cases */
    RUN_TEST(test_RINGBUFFER_PushBlock_ShouldAddMultipleElements);
    RUN_TEST(test_RINGBUFFER_PeekBlock_ShouldPreviewWithoutRemoving);

    /* Block Operations - Edge Cases */
    RUN_TEST(test_RINGBUFFER_PushBlock_ShouldReturnFalseWhenInsufficientSpace);
    RUN_TEST(test_RINGBUFFER_PeekBlock_ShouldReturnFalseWhenInsufficientData);

    /* Status Query Tests */
    RUN_TEST(test_RINGBUFFER_IsEmpty_ShouldReturnTrueAfterInit);
    RUN_TEST(test_RINGBUFFER_IsFull_ShouldReturnTrueWhenFull);
    RUN_TEST(test_RINGBUFFER_GetCount_ShouldReturnCorrectCount);

    /* Wraparound Tests */
    RUN_TEST(test_RINGBUFFER_Wraparound_ShouldHandleHeadWrap);
    RUN_TEST(test_RINGBUFFER_FillEmptyFill_ShouldHandleMultipleCycles);

    /* Flush Test */
    RUN_TEST(test_RINGBUFFER_Flush_ShouldResetBuffer);

    return UNITY_END();
}
