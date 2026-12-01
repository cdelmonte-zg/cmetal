/*
 * cmetal_exercise.h: brings an exercise into its test file
 *
 * Every test file starts with
 *
 *     #include "cmetal_exercise.h"
 *
 * cmetal compiles the test file with
 *
 *     -DCMETAL_TESTING
 *     -DCMETAL_EXERCISE="<path of the exercise>"
 *
 * so the exercise and its tests form one translation unit.
 * The tests can call every function of the exercise, static
 * ones included.
 *
 * The main function of the exercise is renamed for this build,
 * because the test file has its own main.
 *
 * C11 lets main end without a return statement. The renamed
 * function is an ordinary function, and the compiler would
 * report a missing return in it. The warning is therefore off
 * while the exercise is included. Nothing is lost: cmetal
 * compiles the exercise on its own first, with the warning
 * on, and reaches the tests only if that build succeeds.
 */
#ifndef CMETAL_EXERCISE_H
#define CMETAL_EXERCISE_H

#ifndef CMETAL_EXERCISE
#error "CMETAL_EXERCISE is not defined"
#endif

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
#define main cmetal_demo_main
#include CMETAL_EXERCISE
#undef main
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#include "cmetal_test.h"

#endif /* CMETAL_EXERCISE_H */
