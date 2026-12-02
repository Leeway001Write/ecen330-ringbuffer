# Ring Buffer Unit Testing Exercise

## Overview
In this exercise you will write unit tests for a circular ring buffer using the [Unity](https://github.com/ThrowTheSwitch/Unity) test framework, then use those tests to find and fix the bugs in the ring buffer. You will build and run everything on your own computer.

## What to Edit
| File | Edit it? |
|---|---|
| `tests/test_ringbuffer.c` | **Yes**: complete the tests |
| `ringbuffer.c` | **Yes**: fix the bugs your tests find |
| Everything else | No |

## 1. Install the Tools
You need Git, CMake (3.10 or newer), and a C compiler.

- **macOS:** `brew install gcc cmake`
- **Linux (Debian/Ubuntu):** `sudo apt-get install git build-essential cmake`
- **Windows:** [Git](https://git-scm.com/), [CMake](https://cmake.org/download/), and either MinGW-w64 GCC (with `mingw32-make`) or Visual Studio with C++ tools. For Visual Studio, use the *Developer Command Prompt*. Make sure the tools are on your `PATH`.

## 2. Get the Code and Unity
1. On this repository's GitHub page, click **Use this template > Create a new repository** and choose **Private**. Do not fork it.
2. Clone your new repository and Unity **into the same parent folder**:

```bash
git clone https://github.com/YOUR-USERNAME/YOUR-REPO.git
git clone --branch v2.6.1 https://github.com/ThrowTheSwitch/Unity.git
```

The folders should be side by side:
```
parent-folder/
├── Unity/
└── YOUR-REPO/
    ├── ringbuffer.c
    ├── ringbuffer.h
    ├── CMakeLists.txt
    ├── build.sh / build.bat
    └── tests/
```

If Unity is somewhere else, set `UNITY_ROOT` to its full path before building, for example `export UNITY_ROOT=$HOME/tools/Unity` (macOS/Linux) or `set UNITY_ROOT=C:/tools/Unity` (Windows).

## 3. Build and Run
Run these from your repository's folder.

**macOS/Linux:**
```bash
./build.sh
./build/test_runner
```

**Windows (MinGW):**
```cmd
build.bat
build\test_runner.exe
```

**Windows (Visual Studio):**
```cmd
build.bat
build\Debug\test_runner.exe
```

Your first run should end with `17 Tests 16 Failures 0 Ignored`. The one passing test is a completed example.

## 4. Your Task
1. **Complete the tests.** Fill in the TODOs in `tests/test_ringbuffer.c`, one test at a time, following Arrange-Act-Assert. Delete that test's `TEST_FAIL_MESSAGE` line when you finish it.
2. **Investigate failures.** If a finished test still fails, decide whether the test or `ringbuffer.c` is wrong. The comments in `ringbuffer.c` and `ringbuffer.h` describe the intended behavior.
3. **Fix `ringbuffer.c`.** Don't weaken a correct test to make it pass.
4. **Rebuild and rerun** after each change, then commit and push:

```bash
git add ringbuffer.c tests/test_ringbuffer.c
git commit -m "Describe what you changed"
git push
```

You are done when every TODO is complete and the run ends with `17 Tests 0 Failures 0 Ignored`.

## Unity Assertion Macros

Here are the most commonly used Unity assertions you'll need:

### Boolean Assertions
```c
TEST_ASSERT_TRUE(condition)        // Verify condition is true
TEST_ASSERT_FALSE(condition)       // Verify condition is false
```

### Equality Assertions
```c
TEST_ASSERT_EQUAL_UINT8(expected, actual)     // Compare 8-bit unsigned integers
TEST_ASSERT_EQUAL_UINT16(expected, actual)    // Compare 16-bit unsigned integers
TEST_ASSERT_EQUAL_INT(expected, actual)       // Compare signed integers
```

### Array Assertions
```c
TEST_ASSERT_EQUAL_UINT8_ARRAY(expected, actual, num_elements)
```

### Pointer Assertions
```c
TEST_ASSERT_NULL(pointer)          // Verify pointer is NULL
TEST_ASSERT_NOT_NULL(pointer)      // Verify pointer is not NULL
```

## Ring Buffer API Reference

### Initialization
```c
void RINGBUFFER_Init(ringbuffer_t *rb, void *buffer, uint16_t capacity, uint16_t elem_size);
```

### Single Element Operations
```c
bool RINGBUFFER_Push(ringbuffer_t *rb, const void *data);
bool RINGBUFFER_Pop(ringbuffer_t *rb, void *data);
```

### Block Operations
```c
bool RINGBUFFER_PushBlock(ringbuffer_t *rb, const void *data, uint16_t count);
bool RINGBUFFER_PeekBlock(ringbuffer_t *rb, void *out, uint16_t count);
```

### Status Queries
```c
bool RINGBUFFER_IsEmpty(ringbuffer_t *rb);
bool RINGBUFFER_IsFull(ringbuffer_t *rb);
uint16_t RINGBUFFER_GetCount(ringbuffer_t *rb);
void RINGBUFFER_Flush(ringbuffer_t *rb);
```

## Example: Completing a Test

Here's an example showing the progression from incomplete to complete:

### Before (Incomplete):
```c
void test_RINGBUFFER_Push_ShouldAddSingleElement(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t test_value = 42;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));

    /* === ACT === */
    /* TODO: Push the test_value into the ringbuffer and store the result */


    /* === ASSERT === */
    /* TODO: Verify that Push returned true (success) */


    /* TODO: Verify that the buffer is no longer empty */


    /* TODO: Verify that GetCount returns 1 */


    /* Remove this line once you've completed the test above */
    TEST_FAIL_MESSAGE("Test not implemented - remove this line after completing TODOs");
}
```

### After (Complete):
```c
void test_RINGBUFFER_Push_ShouldAddSingleElement(void)
{
    /* === ARRANGE === */
    ringbuffer_t rb;
    uint8_t buffer[5];
    uint8_t test_value = 42;

    RINGBUFFER_Init(&rb, buffer, 5, sizeof(uint8_t));

    /* === ACT === */
    bool result = RINGBUFFER_Push(&rb, &test_value);

    /* === ASSERT === */
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_FALSE(RINGBUFFER_IsEmpty(&rb));
    TEST_ASSERT_EQUAL_UINT16(1, RINGBUFFER_GetCount(&rb));
}
```

**Key changes:**
1. ✅ Filled in the ACT section with the actual function call
2. ✅ Added proper assertions in the ASSERT section
3. ✅ **Removed the TEST_FAIL_MESSAGE line** - Don't forget this step!

## Troubleshooting
- **CMake cannot find `unity.c`:** check that `Unity` is beside your repository, or set `UNITY_ROOT`. After changing it, delete the `build` folder and rebuild.
- **A finished test says "Test not implemented":** delete its `TEST_FAIL_MESSAGE` line.
- **Push or Pop misbehaves:** pass addresses, as in `RINGBUFFER_Push(&rb, &value)`. Capacity is a number of elements, not bytes.
