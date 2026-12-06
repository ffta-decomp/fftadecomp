/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: b787571731c1d91846a29da77a5dae50e217db45
 * Original file: src/0814383C.c
 * Original SHA-256: a31ba45661132c5af47aa02942cffdab02f5e4b59856da2ddbbdae2c1393f843
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
typedef unsigned long long u64;

typedef struct Number14383C {
    int kind;
    unsigned int sign;
    int exponent;
    u64 fraction;
} Number14383C;

extern double func_08142BE8(const Number14383C *);

double func_0814383C(int value)
{
    Number14383C number;

    number.kind = 3;
    number.sign = value < 0;
    if (value == 0) {
        number.kind = 2;
    } else {
        number.exponent = 60;
        if (number.sign) {
            if (value == (-2147483647 - 1))
                return -2147483648.0;
            number.fraction = -value;
        } else {
            number.fraction = value;
        }
        while (number.fraction < ((u64)1 << 60)) {
            number.fraction <<= 1;
            number.exponent--;
        }
    }
    return func_08142BE8(&number);
}
