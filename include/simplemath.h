#pragma once

#include <climits>

namespace SimpleMath
{
    enum class SimpleMathError : int
    {
        EC_NONE,
        EC_OVERFLOW,
        EC_DIVIDEBYZERO,
        EC_NEGATIVEEXPONENT,
        EC_NEGATIVEFACTORIALARGUMENT
    };

    /**
    * Adds two integers (a+b).
    *
    * @param a First operand.
    * @param b Second operand.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    * 
    * @return Sum of a and b, or -1 if an overflow occurs.
    */
    [[nodiscard]]
    constexpr int add(int a, int b, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if ((a > 0 && b > INT_MAX - a) || (a < 0 && b < INT_MIN - a))
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        return a + b;
    }

    /**
    * Subtracts two integers (a-b).
    *
    * @param a First operand.
    * @param b Second operand.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    * 
    * @return Difference between a and b, or -1 if an overflow occurs.
    */
    [[nodiscard]]
    constexpr int subtract(int a, int b, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if ((b < 0 && a > INT_MAX + b) || (b > 0 && a < INT_MIN + b))
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        return a - b;
    }

    /**
    * Multiplies two integers (a*b).
    * Overflow detection is performed without using a wider integer type.
    *
    * @param a First operand.
    * @param b Second operand.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    * 
    * @return Product of a and b, or -1 if an overflow occurs.
    */
    [[nodiscard]]
    constexpr int multiply(int a, int b, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;

        if ((a == INT_MIN && b == -1) || (b == INT_MIN && a == -1))
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        if (a > 0)
        {
            if ((b > 0 && a > INT_MAX / b) || (b < 0 && b < INT_MIN / a))
            {
                outError = SimpleMathError::EC_OVERFLOW;
                return -1;
            }
        }
        else if (a < 0)
        {
            if ((b > 0 && a < INT_MIN / b) || (b < 0 && a < INT_MAX / b))
            {
                outError = SimpleMathError::EC_OVERFLOW;
                return -1;
            }
        }

        return a * b;
    }

    /**
    * Multiplies two integers (a*b).
    * Overflow detection is performed using a wider integer type (long long).
    *
    * @param a First operand.
    * @param b Second operand.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    * 
    * @return Product of a and b, or -1 if an overflow occurs.
    */
    [[nodiscard]]
    constexpr int multiply_v2(int a, int b, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        long long result = static_cast<long long>(a) * b;

        if (result > INT_MAX || result < INT_MIN)
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        return static_cast<int>(result);
    }

    /**
    * Divides two integers (a/b).
    *
    * @param a First operand.
    * @param b Second operand.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows and 
    * SimpleMath::SimpleMathError::EC_DIVIDEBYZERO if b equals 0.
    * 
    * @return Result of division, or -1 if an error occurs.
    */
    [[nodiscard]]
    constexpr int divide(int a, int b, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if (b == 0)
        {
            outError = SimpleMathError::EC_DIVIDEBYZERO;
            return -1;
        }

        if (a == INT_MIN && b == -1)
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        return a / b;
    }

    /**
    * Calculates the power of an integer using an iterative approach (a^n).
    *
    * @param a Base value.
    * @param n Exponent value.
    * @param outError Receives SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows and
    * SimpleMath::SimpleMathError::EC_NEGATIVEEXPONENT if n less then 0.
    *
    * @return Result of a raised to the power of n, or -1 if an overflow occurs.
    */
    [[nodiscard]]
    constexpr int pow_iterative(int a, int n, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if (n < 0)
        {
            outError = SimpleMathError::EC_NEGATIVEEXPONENT;
            return -1;
        }

        int result = 1;
        for (int i = 0; i < n; i++)
        {
            result = multiply_v2(result, a, outError);
            if (outError != SimpleMathError::EC_NONE)
                return -1;
        }

        return result;
    }

    namespace detail
    {
        [[nodiscard]]
        constexpr int factorial_impl(int n, SimpleMathError& outError)
        {
            if (n <= 1)
                return 1;

            int f = factorial_impl(n - 1, outError);
            if (outError != SimpleMathError::EC_NONE)
                return -1;

            return multiply_v2(n, f, outError);
        }
    }

    /**
    * Calculates the factorial of a non-negative integer (n!).
    *
    * @param n Non-negative integer value.
    * @param outError Receives SimpleMath::SimpleMathError::EC_NEGATIVEFACTORIALARGUMENT if n is negative,
    * or SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    *
    * @return Factorial of n, or -1 if an error occurs.
    */
    [[nodiscard]]
    constexpr int factorial(int n, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if (n < 0)
        {
            outError = SimpleMathError::EC_NEGATIVEFACTORIALARGUMENT;
            return -1;
        }

        if (n <= 1)
            return 1;

        return detail::factorial_impl(n, outError);
    }

    /**
    * Calculates the factorial of a non-negative integer (n!).
    * Performs an early return if n is greater than 12 to avoid unnecessary recursive calls.
    *
    * @param n Non-negative integer value.
    * @param outError Receives SimpleMath::SimpleMathError::EC_NEGATIVEFACTORIALARGUMENT if n is negative,
    * or SimpleMath::SimpleMathError::EC_OVERFLOW if the operation overflows.
    *
    * @return Factorial of n, or -1 if an error occurs.
    */
    [[nodiscard]]
    constexpr int factorial_v2(int n, SimpleMathError& outError)
    {
        outError = SimpleMathError::EC_NONE;
        if (n < 0)
        {
            outError = SimpleMathError::EC_NEGATIVEFACTORIALARGUMENT;
            return -1;
        }

        if (n > 12)
        {
            outError = SimpleMathError::EC_OVERFLOW;
            return -1;
        }

        if (n <= 1)
            return 1;

        return detail::factorial_impl(n, outError);
    }
}