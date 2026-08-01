# SimpleMath

A C++17 header-only library for safe integer arithmetic operations with explicit overflow and error handling.

---

## Features

* **Header-Only:** No compilation required—simply include `simplemath.h` in your project.
* **Safe Operations:** Protects against `int` overflows, division by zero, and invalid domain inputs.

---

## Installation

Copy `simplemath.h` into your project's include directory and include it:

```cpp
#include "simplemath.h"

```

---

## API Reference

All functions reside in the `SimpleMath` namespace and return their error state via a reference parameter (`SimpleMathError& outError`):

* `add(a, b, outError)` - Safe addition
* `subtract(a, b, outError)` - Safe subtraction
* `multiply(a, b, outError)` / `multiply_v2(a, b, outError)` - Safe multiplication
* `divide(a, b, outError)` - Safe division
* `pow_iterative(a, n, outError)` - Iterative exponentiation ($a^n$)
* `factorial(n)` / `factorial_v2(n)` - Factorial computation ($n!$)

---

## Error Codes (`SimpleMathError`)

* `EC_NONE` - Operation completed successfully.
* `EC_OVERFLOW` - Result exceeded the limits of `int`.
* `EC_DIVIDEBYZERO` - Attempted division by zero.
* `EC_NEGATIVEEXPONENT` - Exponent $n$ cannot be negative.
* `EC_NEGATIVEFACTORIALARGUMENT` - Factorial $n!$ is undefined for negative integers.

---

## Usage Example

```cpp
#include <iostream>
#include "simplemath.h"

int main()
{
    SimpleMath::SimpleMathError err = SimpleMath::SimpleMathError::EC_NONE;

    // Successful calculation
    int sum = SimpleMath::add(10, 20, err);
    if (err == SimpleMath::SimpleMathError::EC_NONE)
    {
        std::cout << "10 + 20 = " << sum << "\n"; // Outputs 30
    }

    // Overflow detection
    int overflowResult = SimpleMath::add(INT_MAX, 1, err);
    if (err == SimpleMath::SimpleMathError::EC_OVERFLOW)
    {
        std::cout << "Error: Overflow detected!\n";
    }

    return 0;
}

```