/* ========================================
 * Ring Buffer Unit Tests - Header File
 * Educational unit testing exercise
 * ========================================
*/

#ifndef TEST_RINGBUFFER_H
#define TEST_RINGBUFFER_H

/* Test function declarations */

/* Initialization Tests */
void test_RINGBUFFER_Init_ShouldSetupBufferCorrectly(void);

/* Push/Pop Single Element Tests - Normal Cases */
void test_RINGBUFFER_Push_ShouldAddSingleElement(void);
void test_RINGBUFFER_Pop_ShouldRemoveSingleElement(void);
void test_RINGBUFFER_Push_Pop_ShouldHandleMultipleElements(void);

/* Push/Pop Single Element Tests - Edge Cases */
void test_RINGBUFFER_Push_ShouldReturnFalseWhenFull(void);
void test_RINGBUFFER_Pop_ShouldReturnFalseWhenEmpty(void);
void test_RINGBUFFER_Pop_WithNullPointer_ShouldDiscardElement(void);

/* Block Operations - Normal Cases */
void test_RINGBUFFER_PushBlock_ShouldAddMultipleElements(void);
void test_RINGBUFFER_PeekBlock_ShouldPreviewWithoutRemoving(void);

/* Block Operations - Edge Cases */
void test_RINGBUFFER_PushBlock_ShouldReturnFalseWhenInsufficientSpace(void);
void test_RINGBUFFER_PeekBlock_ShouldReturnFalseWhenInsufficientData(void);

/* Status Query Tests */
void test_RINGBUFFER_IsEmpty_ShouldReturnTrueAfterInit(void);
void test_RINGBUFFER_IsFull_ShouldReturnTrueWhenFull(void);
void test_RINGBUFFER_GetCount_ShouldReturnCorrectCount(void);

/* Wraparound Tests */
void test_RINGBUFFER_Wraparound_ShouldHandleHeadWrap(void);
void test_RINGBUFFER_FillEmptyFill_ShouldHandleMultipleCycles(void);

/* Flush Test */
void test_RINGBUFFER_Flush_ShouldResetBuffer(void);

#endif /* TEST_RINGBUFFER_H */
