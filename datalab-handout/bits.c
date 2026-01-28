/* 
 * CS:APP Data Lab 
 * 
 * <Please put your name and userid here>
 * 
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 *
 * WARNING: Do not include the <stdio.h> header; it confuses the dlc
 * compiler. You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.  
 */

#if 0
/*
 * Instructions to Students:
 *
 * STEP 1: Read the following instructions carefully.
 */

You will provide your solution to the Data Lab by
editing the collection of functions in this source file.

INTEGER CODING RULES:
 
  Replace the "return" statement in each function with one
  or more lines of C code that implements the function. Your code 
  must conform to the following style:
 
  int Funct(arg1, arg2, ...) {
      /* brief description of how your implementation works */
      int var1 = Expr1;
      ...
      int varM = ExprM;

      varJ = ExprJ;
      ...
      varN = ExprN;
      return ExprR;
  }

  Each "Expr" is an expression using ONLY the following:
  1. Integer constants 0 through 255 (0xFF), inclusive. You are
      not allowed to use big constants such as 0xffffffff.
  2. Function arguments and local variables (no global variables).
  3. Unary integer operations ! ~
  4. Binary integer operations & ^ | + << >>
    
  Some of the problems restrict the set of allowed operators even further.
  Each "Expr" may consist of multiple operators. You are not restricted to
  one operator per line.

  You are expressly forbidden to:
  1. Use any control constructs such as if, do, while, for, switch, etc.
  2. Define or use any macros.
  3. Define any additional functions in this file.
  4. Call any functions.
  5. Use any other operations, such as &&, ||, -, or ?:
  6. Use any form of casting.
  7. Use any data type other than int.  This implies that you
     cannot use arrays, structs, or unions.

 
  You may assume that your machine:
  1. Uses 2s complement, 32-bit representations of integers.
  2. Performs right shifts arithmetically.
  3. Has unpredictable behavior when shifting an integer by more
     than the word size.

EXAMPLES OF ACCEPTABLE CODING STYLE:
  /*
   * pow2plus1 - returns 2^x + 1, where 0 <= x <= 31
   */
  int pow2plus1(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     return (1 << x) + 1;
  }

  /*
   * pow2plus4 - returns 2^x + 4, where 0 <= x <= 31
   */
  int pow2plus4(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     int result = (1 << x);
     result += 4;
     return result;
  }

FLOATING POINT CODING RULES

For the problems that require you to implent floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants.

You are expressly forbidden to:
  1. Define or use any macros.
  2. Define any additional functions in this file.
  3. Call any functions.
  4. Use any form of casting.
  5. Use any data type other than int or unsigned.  This means that you
     cannot use arrays, structs, or unions.
  6. Use any floating point data types, operations, or constants.


NOTES:
  1. Use the dlc (data lab checker) compiler (described in the handout) to 
     check the legality of your solutions.
  2. Each function has a maximum number of operators (! ~ & ^ | + << >>)
     that you are allowed to use for your implementation of the function. 
     The max operator count is checked by dlc. Note that '=' is not 
     counted; you may use as many of these as you want without penalty.
  3. Use the btest test harness to check your functions for correctness.
  4. Use the BDD checker to formally verify your functions
  5. The maximum number of ops for each function is given in the
     header comment for each function. If there are any inconsistencies 
     between the maximum ops in the writeup and in this file, consider
     this file the authoritative source.

/*
 * STEP 2: Modify the following functions according the coding rules.
 * 
 *   IMPORTANT. TO AVOID GRADING SURPRISES:
 *   1. Use the dlc compiler to check that your solutions conform
 *      to the coding rules.
 *   2. Use the BDD checker to formally verify that your solutions produce 
 *      the correct answers.
 */


#endif
//1
/* 
 * bitXor - x^y using only ~ and & 
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 14
 *   Rating: 1
 */
int bitXor(int x, int y) {
  /*
    Compute XOR using only ~ &

    - ~(x & y): clear bits where x and y both are 1 (11 -> 0)
    - ~(~x & ~y): clear bits where x and y both are 0 (00 -> 0);

    ANDing them keep only bits where x and y are differ (10, 01 -> 1), 
    which is exactly x ^ y
  */
  int a = ~(x & y) & ~(~x & ~y);
  return a;
}

/* 
 * tmin - return minimum two's complement integer 
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
  /* tmin = 0x80000000 */
  return 1 << 31;
}
//2
/*
 * isTmax - returns 1 if x is the maximum, two's complement number,
 *     and 0 otherwise 
 *   Legal ops: ! ~ & ^ | +
 *   Max ops: 10
 *   Rating: 2
 */
int isTmax(int x) {
  /*
    For Tmax = 0x7FFFFFFF, Tmax + 1 = Tmin = 0x80000000,
    Tmax ^ Tmin = 0xFFFFFFFF, we can use ~(Tmax ^ Tmin) clear all bits.
    Finally use !~(Tmax ^ Tmin) to make 0 becomes 1.
    Therefore, !(~((x + 1) ^ x)), x + 1 is Tmin, x is Tmax

    However, x = -1 = 0xFFFFFFFF, x + 1 = 0 = 0x00000000,
    this case would also return 1, because -1 ^ 0 = 0xFFFFFFFF,
    Therefore, use !!~x to check this case.

    Combine both condition with '&'
  */
  return !(~((x + 1) ^ x)) & !!~x;
}
/* 
 * allOddBits - return 1 if all odd-numbered bits in word set to 1
 *   Examples allOddBits(0xFFFFFFFD) = 0, allOddBits(0xAAAAAAAA) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int allOddBits(int x) {
  /*
    Build a mask with all odd-numbered bit positions set to 1
    (i.e., bits 1,3,5,...,31). The mask is 0xAAAAAAAA.


    If x has 1s in all odd positions, then (x & mask) will equal mask.
    We check equality by XORing with mask: (x & mask) ^ mask == 0,
    and use '!' to convert 0 to 1 (true) and nonzero to 0 (false).
  */
  int mask = (0xAA << 24) | (0xAA << 16) | (0xAA << 8) | 0xAA;
  return !((x & mask) ^ mask);
}
/* 
 * negate - return -x 
 *   Example: negate(1) = -1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 5
 *   Rating: 2
 */
int negate(int x) {
  /*
    Two's-complement negation:
    - In two's complement, -x is obtained by flipping all bits of x (~x)
      and then adding 1.
  */
  return ~x + 1;
}
//3
/* 
 * isAsciiDigit - return 1 if 0x30 <= x <= 0x39 (ASCII codes for characters '0' to '9')
 *   Example: isAsciiDigit(0x35) = 1.
 *            isAsciiDigit(0x3a) = 0.
 *            isAsciiDigit(0x05) = 0.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 3
 */
int isAsciiDigit(int x) {
  /*
    Return 1 iff x is the ASCII code of a digit '0'..'9' (0x30..0x39).

    Observations:
    - All ASCII digits share the same high nibble: 0x3 (0011xxxx).
    So (x >> 4) must equal 0x3.

    - To ensure the low nibble is within 0..9:
    For values 0x30..0x39, adding 6 stays within 0x3? (no carry into bit 4).
    But for 0x3A..0x3F, adding 6 causes a carry, changing the high nibble to 0x4.
    So ((x + 6) >> 4) should still equal 0x3 only for '0'..'9'.

    We implement equality checks using XOR and '!':
    a == b <=> !(a ^ b)
  */
  int first_hex = !((x >> 4) ^ 0x3);
  int second_hex = !(((x + 6) >> 4) ^ 0x3);
  return first_hex & second_hex;
}
/* 
 * conditional - same as x ? y : z 
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int conditional(int x, int y, int z) {
  /*
    First step: define 'set'

    goal:
      - positive number --> all bits of 'set' set to 1
      - 0 --> all bits of 'set' set to 0
    !!x makes positive number becomes 1, 0 still is 0.
    flip all bits by ~(!!x):
      - 1 --> 0xFFFFFFFE = -2
      - 0 --> 0xFFFFFFFF = -1
    Then add 1 by ~(!!x) + 1:
      - positive number --> -2 + 1 = -1 (all bits is 1)
      - 0 --> -1 + 1 = 0 (all bits is 0)

    Second step: use 'set' to define 'y' or 'z'

    (set & y) || (~set & z)
    one of 'set' or '~set' is 0,
    so only one of 'y' or 'z' would be set.
  */
  int set = ~(!!x) + 1;
  return (set & y) | (~set & z);
}
/* 
 * isLessOrEqual - if x <= y  then return 1, else return 0 
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 */
int isLessOrEqual(int x, int y) {
  /*
    Check MSB of y - x.
    If MSB is 0, then x is less or equal to y.
    So, use '!' to make 0 to 1.

    problem: when adding it may overflow.
    >> is arithmetic shift, so sign bit would be extended.
    So, we have to check both sign of x and y in advance.
  */
  int neg_x = ~x + 1;
  int if_same_sign = !((x >> 31) ^ (y >> 31)) & !((y + neg_x) >> 31);
  int if_diff_sign = !(~(x >> 31)) & !((y >> 31) ^ 0);
  return if_same_sign | if_diff_sign;
}
//4
/* 
 * logicalNeg - implement the ! operator, using all of 
 *              the legal operators except !
 *   Examples: logicalNeg(3) = 0, logicalNeg(0) = 1
 *   Legal ops: ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 4 
 */
int logicalNeg(int x) {
  /*
    0 has property that neg(0) = 0
    so, we can check sign bit of x and -x.
    Make sure both sign bits are 0.
    (problem: tmin = 0x80000000)
  */
  int neg_x = ~x + 1;
  return (((x ^ neg_x) | (x & neg_x)) >> 31) + 1;
}

/* howManyBits - return the minimum number of bits required to represent x in
 *             two's complement
 *  Examples: howManyBits(12) = 5
 *            howManyBits(298) = 10
 *            howManyBits(-5) = 4
 *            howManyBits(0)  = 1
 *            howManyBits(-1) = 1
 *            howManyBits(0x80000000) = 32
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 90
 *  Rating: 4
 */
int howManyBits(int x) {
  /*
    use binary search 16 8 4 2 1
    after that must add 2
    (shift means how many shift we have to get 1)
    (the first bit must be 0)

    Before return we must check if x = 0.
    If so, we have to return 1 not 0.

    t = 16
    (!!(x >> t)) << 4
    t = t >> !!(x >> t);
    define variable must in advance
  */
  // let negative also use 0 to determine
  int shift = 16;
  x = x ^ (x >> 31);
  shift = (!!(x >> shift)) << 4; // shift = 16
  shift = shift + ((!!(x >> (shift + 8))) << 3); // shift = 24
  shift = shift + ((!!(x >> (shift + 4))) << 2); // shift = 26;
  shift = shift + ((!!(x >> (shift + 2))) << 1);
  shift = shift + !!(x >> (shift + 1)); 
  shift = shift + 2;
  return (shift & (~!!x + 1)) | !x;
}
//float
/* 
 * float_twice - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned float_twice(unsigned uf) {
  /*
    ./fshow 2134900736
    Bit Representation 0x7f400000, sign = 0, exponent = 0xfe, fraction = 0x400000
    problem: if overflow it should return infinity, not NaN --> case 0xFE
  */
  unsigned sign = uf & (1 << 31);
  unsigned exp = (uf ^ sign) >> 23;
  unsigned fraction = uf & ~sign & ~(exp << 23);
  if (!(exp ^ 0xFF)) return uf;
  if (!exp) return sign | (fraction << 1);
  if (!(exp ^ 0xFE)) fraction = 0;
  exp = exp + 1;
  return sign | (exp << 23) | fraction;
}
/* 
 * float_i2f - Return bit-level equivalent of expression (float) x
 *   Result is returned as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point values.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned float_i2f(int x) {
  /*
    edge case: mantissa add 1 then overflow.
    In this case, we have to shift again.
    [todo] think of tmin and 0
    [todo] tmp > (1 << 31) || (tmp == (1 << 31) && (mantissa & 1))
  */
  unsigned ux, sign = 0, exp = 0, mantissa;
  unsigned tmp;
  if (!x) return 0;
  if (x < 0) {
    sign = 1;
    ux = -x;
  } else {
    ux = x;
  }

  tmp = ux;
  while (tmp) {
    exp = exp + 1;
    tmp = tmp >> 1;
  }
  exp = exp - 1;

  if (exp > 23) {
    mantissa = ux >> (exp - 23);
    tmp = ux << (55 - exp);
    if ((tmp >> 31) & ((tmp << 1) != 0 | (mantissa & 1))) {
      mantissa = mantissa + 1;
      if (mantissa >> 24) {
        exp = exp + 1;
        mantissa = 0;
      }
    }
  } else {
    mantissa = ux << (23 - exp);
  }
  mantissa = mantissa & 0xFF7FFFFF;
  return (sign << 31) | ((exp + 127) << 23) | mantissa;
}
/* 
 * float_f2i - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int float_f2i(unsigned uf) {
  /*
    It would check if it can be represent, then transform.
    So, for tmin, we have to check the number is negative and fraction part is 0.
  */
  unsigned sign, exp, mantissa;
  sign = uf >> 31;
  exp = (uf << 1) >> 24;
  mantissa = uf & ~(sign << 31) & ~(exp << 23) | (1 << 23);

  if (exp == 158 && sign == 1 && mantissa == (1 << 23)) return (1 << 31);
  if (exp >= 158) return 0x80000000u;
  if (exp < 127) return 0;
  exp = exp - 127;

  if (exp > 23) {
    mantissa = mantissa << (exp - 23);
  } else {
    mantissa = mantissa >> (23 - exp);
  }
  if (sign) return -mantissa;
  return mantissa;
}
