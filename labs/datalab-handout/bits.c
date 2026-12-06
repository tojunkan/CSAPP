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
  3. Has unpredictable behavior when shifting if the shift amount
     is less than 0 or greater than 31.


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

For the problems that require you to implement floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants. You can use any arithmetic,
logical, or comparison operations on int or unsigned data.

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
  2. Each function has a maximum number of operations (integer, logical,
     or comparison) that you are allowed to use for your implementation
     of the function.  The max operator count is checked by dlc.
     Note that assignment ('=') is not counted; you may use as many of
     these as you want without penalty.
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
	int full_mask = ~0x0;
	int ones_mask = x & y;
	int zero_mask = ~x & ~y;
	full_mask &= ~ones_mask;
	full_mask &= ~zero_mask;
	return full_mask;
}
/* 
 * tmin - return minimum two's complement integer 
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
	return 1<<31;
}
//2
/*
 * isTmax - returns 1 if x is the maximum, two's complement number,
 *     and 0 otherwise 
 *   Legal ops: ! ~ & ^ | +
 *   Max ops: 10
 *   Rating: 1
 */
int isTmax(int x) {
	int t = x + 1;
	int neg_t = (~t + 1);
	//in 32-bit integer, the additive inverse of 0x80000000 is itself.
	//but the additive inverse of 0x0 is also itself.
	int self_inv = !(t ^ neg_t);
	int nz = !!t;

	return self_inv & nz;
}
/* 
 * allOddBits - return 1 if all odd-numbered bits in word set to 1
 *   where bits are numbered from 0 (least significant) to 31 (most significant)
 *   Examples allOddBits(0xFFFFFFFD) = 0, allOddBits(0xAAAAAAAA) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int allOddBits(int x) {
	int mask = 0xAA;
	mask += mask << 8;
	mask += mask << 16;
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
  return ~x + 1;
}
//3
/* 
 * isAsciiDigit - return 1 if 0x30 <= x <= 0x39 (ASCII codes for characters '0' to '9')
 *   Example: isAsciiaDigit(0x35) = 1.
 *            isAsciiDigit(0x3a) = 0.
 *            isAsciiDigit(0x05) = 0.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 3
 */
int isAsciiDigit(int x) {
	int u7 = !(((x>>3)<<3) ^ 0x30);
	int u8 = !(x ^ 0x38);
	int u9 = !(x ^ 0x39);
	return u7 | u8 | u9;
}
/* 
 * conditional - same as x ? y : z 
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int conditional(int x, int y, int z) {
	int cond = !x;
	int mask = ~0 + cond;
	//if x is not zero, then mask will remain 0xffffffff;
	//else then mask will goto 0x00000000;
	int result = (y & mask) | (z & ~mask);
	return result;
}
/* 
 * isLessOrEqual - if x <= y  then return 1, else return 0 
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 */
int isLessOrEqual(int x, int y) {
        int neg_x = ~x + 1;
        int diff = y + neg_x;
        int less = diff>>31;
	int x_sgn = x >> 31;
	int y_sgn = y >> 31;
        int overflow = (x_sgn ^ y_sgn) & (less ^ y_sgn);
        //overflow is 0xffffffff if overflow has happened;
        //otherwise is 0x0.
        //
        int ans = ~(overflow ^ less) & 1;
        return  ans;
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
	int top = x | (~x + 1);
	//the most significant bit will remain 0 if x is zero.
	//otherwise the most significante will be 1.
	return (top >> 31) + 1;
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
	int mask1, mask2, mask4, mask8, mask16, highbit, ppcnt, ans; 

	x = x ^ (x>>31);
	
	highbit = x | (x>>1);
	highbit |= (highbit>> 2);
	highbit |= (highbit>> 4);
	highbit |= (highbit>> 8);
	highbit |= (highbit>>16);
	//the number of "1"s in highbit is the floor of log(|x|).

	mask1 = 0x55;
	mask1 += mask1<<8;
	mask1 += mask1<<16;

	mask2 = 0x33;
	mask2 += mask2<<8;
	mask2 += mask2<<16;

	mask4 = 0x0f;
	mask4 += mask4<<8;
	mask4 += mask4<<16;

	mask8 = 0xff;
	mask8 += mask8<<16;
	
	mask16 = 0xff;
	mask16 += mask16<<8;

	ppcnt = (highbit & mask1 ) + ((highbit>> 1) & mask1 );
	ppcnt = (ppcnt & mask2 ) + ((ppcnt>> 2) & mask2 );
	ppcnt = (ppcnt & mask4 ) + ((ppcnt>> 4) & mask4 );
	ppcnt = (ppcnt & mask8 ) + ((ppcnt>> 8) & mask8 );
	ppcnt = (ppcnt & mask16) + ((ppcnt>>16) & mask16);


	ans = ppcnt + 1;
	return ans;
}
//float
/* 
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatScale2(unsigned uf) {
	int shift = 0xff << 23;			/*0x7f800000*/
	int fmask = ~shift;

	int exp = (uf >> 23) & 0xff;
	int frac = uf & fmask;			/*sign will override.*/
	int sign = uf & (0x1 << 31);

	/*predications:*/
	int is_zero = !exp;
	int is_nonzero = !is_zero;
	int carry = (frac >> 22) & 1;
	int is_special = !(exp ^ 0xff);

	int addend = (is_nonzero | carry) & ~is_special;
	int new_exp = exp + addend;

	int frac_mul = (frac << is_zero) & fmask;

	int is_overflow = !(exp ^ 0xfe);
	int mask_ov = ~is_overflow + 1;
	int ov_clear = mask_ov & frac;
	int new_frac = frac_mul & ~ov_clear;

	return sign | (new_exp << 23) | new_frac;
}
/* 
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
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
int floatFloat2Int(unsigned uf) {
        int exp = (uf >> 23) & 0xff;                    //exp \in [0, 255]

        int under = (exp + ~126)>>31;
        int over = ~((exp + ~158)>>31);         //should do ~over then becomes the real over flag value
        int valid = ~(under | over);

        unsigned frac = uf << 8;                        //sign will override.
        int sign_mask = 1u<<31;
        unsigned sign = uf >> 31;
        int num_mask = ~sign + 1;
        int ans;
        exp += ~(0x7e);
        frac |= sign_mask;
        frac >>= (32 + ~exp);
        ans = (frac ^ num_mask) + sign;
        return (ans & valid) | (0x80000000 & over);
}
/* 
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 * 
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while 
 *   Max ops: 30 
 *   Rating: 4
 */
unsigned floatPower2(int x) {
	int sign, a, b, clamp_a, clamp_b;
	sign = x >> 31;
       	a = x + 0x7f;
	b = x + (~0x80 + 1);

	clamp_a = a & ~(a >> 31);
	clamp_b = (b & (b >> 31)) + 0xff;
	x = (sign & clamp_a) | (~sign & clamp_b);

	return x << 23;
}
