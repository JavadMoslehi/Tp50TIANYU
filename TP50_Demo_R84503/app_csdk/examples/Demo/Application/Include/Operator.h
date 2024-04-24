#ifndef _OPERATOR_H
#define _OPERATOR_H

#define OPERATOR_TERNARY_CONDITIONAL(condition, trueResult, falseResult) ((condition) ? (trueResult) : (falseResult))


#define OPERATOR_EQUALITY_2_ARGUMENTS(a, b) ((a) == (b))
#define OPERATOR_EQUALITY_3_ARGUMENTS(a, b, c) (OPERATOR_EQUALITY_2_ARGUMENTS(a, b) && OPERATOR_EQUALITY_2_ARGUMENTS(b, c))
#define OPERATOR_EQUALITY_4_ARGUMENTS(a, b, c, d) (OPERATOR_EQUALITY_2_ARGUMENTS(a, b) && OPERATOR_EQUALITY_2_ARGUMENTS(b, c) && OPERATOR_EQUALITY_2_ARGUMENTS(c, d))


#endif